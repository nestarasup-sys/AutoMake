#include "PreviewProxyService.h"
#include "MltProjectWriter.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QStorageInfo>
#include <QElapsedTimer>
#include <QtGlobal>
#include <algorithm>

namespace {
QString localPath(const QString &input) {
    const QUrl url(input);
    return url.isLocalFile() ? url.toLocalFile() : input;
}
constexpr qint64 MaxProxyBytes = 512LL * 1024 * 1024;
}
PreviewProxyService::PreviewProxyService(QObject *parent) : QObject(parent) {
    m_player.setAudioOutput(&m_audio);
    m_audio.setVolume(0.8f);
    connect(&m_player, &QMediaPlayer::positionChanged, this, &PreviewProxyService::positionChanged);
    connect(&m_player, &QMediaPlayer::errorOccurred, this,
        [this](QMediaPlayer::Error, const QString &message) {
            if (m_ready) { m_status = "Erro de reprodução: " + message; emit changed(); }
        });
    m_process.setProcessChannelMode(QProcess::MergedChannels);
    connect(&m_process, &QProcess::readyRead, this, [this]() {
        m_log = (m_log + QString::fromLocal8Bit(m_process.readAll())).right(6000);
    });
    connect(&m_process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError e) {
        if (e == QProcess::FailedToStart && m_busy) fail("Não foi possível iniciar o MLT.");
    });
    connect(&m_process, QOverload<int,QProcess::ExitStatus>::of(&QProcess::finished), this,
        [this](int code, QProcess::ExitStatus result) {
            if (!m_busy) return;
            m_watchdog.stop();
            m_busy = false;
            if (!m_abort.isEmpty()) {
                const QString reason = m_abort;
                m_abort.clear();
                m_temp.reset();
                m_status = reason;
                emit changed();
                return;
            }
            const QFileInfo info(m_path);
            if (code || result != QProcess::NormalExit || info.size() < 1000 || info.size() > MaxProxyBytes) {
                fail("Não foi possível preparar a prévia. " + m_log.right(900));
                return;
            }
            m_ready = true;
            m_status = "Prévia pronta. Reproduza ou navegue pela montagem.";
            m_player.setSource(QUrl::fromLocalFile(m_path));
            emit changed();
            emit prepared(m_path);
        });
    m_watchdog.setInterval(1000);
    connect(&m_watchdog, &QTimer::timeout, this, [this]() {
        if (QFileInfo(m_path).size() > MaxProxyBytes ||
            QStorageInfo(QFileInfo(m_path).absolutePath()).bytesAvailable() < 128LL * 1024 * 1024)
            abort("Prévia cancelada: limite de cache ou espaço livre atingido.");
    });
}
PreviewProxyService::~PreviewProxyService() {
    m_watchdog.stop();
    m_player.stop();
    m_player.setSource(QUrl());
    m_process.disconnect(this);
    if (m_process.state() != QProcess::NotRunning) {
        m_process.kill();
        m_process.waitForFinished(3000);
    }
}
void PreviewProxyService::fail(const QString &reason) {
    m_watchdog.stop();
    m_busy = false;
    m_ready = false;
    m_player.stop();
    m_player.setSource(QUrl());
    m_temp.reset();
    m_status = reason;
    emit changed();
    emit failed(reason);
}
void PreviewProxyService::abort(const QString &reason) {
    m_ready = false;
    m_player.stop();
    m_player.setSource(QUrl());
    m_status = reason;
    if (m_busy) {
        m_abort = reason;
        m_process.kill();
    } else {
        m_temp.reset();
    }
    emit changed();
}
void PreviewProxyService::invalidate() {
    abort("Montagem alterada. Prepare uma nova prévia.");
}
bool PreviewProxyService::prepare(const QString &projectFile, const QString &meltExe) {
    if (m_busy || m_process.state() != QProcess::NotRunning) return false;
    invalidate();
    const QFileInfo melt(localPath(meltExe));
    if (!melt.isFile()) { fail("Configure um melt.exe confiável."); return false; }
    QFile file(localPath(projectFile));
    if (!file.open(QIODevice::ReadOnly) || file.size() > 8*1024*1024) {
        fail("Projeto inacessível."); return false;
    }
    const auto doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isObject()) { fail("Projeto JSON inválido."); return false; }
    const auto project = doc.object();
    const auto video = project.value("video").toObject();
    const auto fps = video.value("fps").toObject();
    m_num = fps.value("num").toInt();
    m_den = fps.value("den").toInt();
    const int width = video.value("width").toInt();
    const int height = video.value("height").toInt();
    if (m_num < 1 || m_den < 1 || width < 64 || height < 64 ||
        width > 7680 || height > 4320) {
        fail("Perfil inválido."); return false;
    }
    m_frames = 0;
    for (const auto &value : project.value("clips").toArray()) {
        const auto c = value.toObject();
        const qint64 end = qint64(c.value("timelineStartFrame").toInt()) + c.value("durationFrames").toInt();
        if (end > 5000000 || end < 0) { fail("Duração inválida."); return false; }
        m_frames = std::max(m_frames, int(end));
    }
    if (!m_frames || qint64(m_frames)*m_den > 1800LL*m_num) {
        fail("A prévia experimental aceita montagens de até 30 minutos."); return false;
    }
    m_temp = std::make_unique<QTemporaryDir>(QDir::tempPath() + "/automake-preview-XXXXXX");
    if (!m_temp->isValid() || QStorageInfo(m_temp->path()).bytesAvailable() < 256LL*1024*1024) {
        fail("Cache temporário indisponível ou sem espaço."); return false;
    }
    QString error;
    const QString xml = m_temp->filePath("timeline.mlt");
    if (!MltProjectWriter::write(project, xml, &error)) { fail(error); return false; }
    m_path = m_temp->filePath("preview.mp4");
    // Keep the original composition/profile; bound output dimensions and encode quickly.
    const double scale = std::min({1.0, 960.0/width, 540.0/height});
    const int w = std::max(2, int(width*scale)/2*2);
    const int h = std::max(2, int(height*scale)/2*2);
    m_abort.clear();
    m_log.clear();
    m_busy = true;
    m_status = "Preparando prévia da montagem completa...";
    emit changed();
    m_process.setWorkingDirectory(melt.absolutePath());
    m_process.setProgram(melt.absoluteFilePath());
    m_process.setArguments({QDir::toNativeSeparators(xml), "-consumer",
        "avformat:" + QDir::fromNativeSeparators(m_path),
        "vcodec=libx264", "acodec=aac", "ab=96k", "preset=ultrafast",
        "crf=28", "pix_fmt=yuv420p", "real_time=-1",
        QString("s=%1x%2").arg(w).arg(h)});
    m_watchdog.start();
    m_process.start();
    return true;
}
int PreviewProxyService::currentFrame() const {
    if (!m_ready || !m_frames) return 0;
    return int(std::clamp<qint64>((m_player.position()*m_num + 500LL*m_den)/(1000LL*m_den), 0, m_frames-1));
}
void PreviewProxyService::attachVideoSink(QVideoSink *sink) { m_player.setVideoSink(sink); }
void PreviewProxyService::play() { if (m_ready) m_player.play(); }
void PreviewProxyService::pause() { m_player.pause(); }
void PreviewProxyService::seekFrame(int frame) {
    if (!m_ready || !m_player.isSeekable()) return;
    m_player.setPosition(qint64(std::clamp(frame, 0, m_frames-1))*1000*m_den/m_num);
}
void PreviewProxyService::setVolume(qreal volume) { m_audio.setVolume(float(std::clamp(volume, 0.0, 1.0))); }
