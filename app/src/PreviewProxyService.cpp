#include "PreviewProxyService.h"
#include "MltRuntimePath.h"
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
    connect(&m_renderer, &VideoEngineAdapter::renderCompleted, this, [this](const QString &path) {
        if (!m_busy) return;
        m_watchdog.stop();
        m_busy = false;
        if (!m_abort.isEmpty()) { finishAbort(); return; }
        const QFileInfo info(path);
        if (!info.isFile() || info.size() < 1000 || info.size() > MaxProxyBytes) {
            fail("A prévia não foi produzida ou excede o limite de cache.");
            return;
        }
        m_ready = true;
        m_status = "Prévia pronta. Reproduza ou navegue pela montagem.";
        m_player.setSource(QUrl::fromLocalFile(path));
        emit changed();
        emit prepared(path);
    });
    connect(&m_renderer, &VideoEngineAdapter::renderFailed, this, [this](const QString &reason) {
        if (!m_busy) return;
        if (!m_abort.isEmpty()) { finishAbort(); return; }
        fail("Falha ao renderizar a prévia: " + reason);
    });
    connect(&m_renderer, &VideoEngineAdapter::renderCancelled, this, [this]() {
        if (!m_busy) return;
        if (!m_abort.isEmpty()) finishAbort();
        else fail("Prévia cancelada.");
    });
    m_watchdog.setInterval(1000);
    connect(&m_watchdog, &QTimer::timeout, this, [this]() {
        if (!m_busy || !m_abort.isEmpty()) return;
        const qint64 freeBytes = QStorageInfo(QFileInfo(m_path).absolutePath()).bytesAvailable();
        if (m_renderElapsed.elapsed() > 1200000 ||
            QFileInfo(m_path).size() > MaxProxyBytes ||
            (freeBytes >= 0 && freeBytes < 128LL * 1024 * 1024))
            abort("Prévia cancelada: tempo, cache ou espaço livre excedido.");
    });
}
PreviewProxyService::~PreviewProxyService() {
    m_watchdog.stop();
    m_player.stop();
    m_player.setSource(QUrl());
    m_renderer.disconnect(this);
    if (m_renderer.busy()) m_renderer.cancelRender();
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
        if (m_renderer.busy()) m_renderer.cancelRender();
        else finishAbort();
    } else {
        m_temp.reset();
    }
    emit changed();
}
void PreviewProxyService::finishAbort() {
    m_watchdog.stop();
    m_busy = false;
    m_ready = false;
    m_status = m_abort;
    m_abort.clear();
    m_temp.reset();
    emit changed();
}
void PreviewProxyService::invalidate() {
    abort("Montagem alterada. Prepare uma nova prévia.");
}
bool PreviewProxyService::prepare(const QString &projectFile, const QString &meltExe) {
    if (m_busy || m_renderer.busy()) return false;
    invalidate();
    const auto validMelt = validatedMltRuntimePath(meltExe);
    const QFileInfo melt(validMelt);
    if (validMelt.isEmpty()) { fail("Configure um melt.exe local e confiável."); return false; }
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
    m_path = m_temp->filePath("preview.mp4");
    // Use exactly the proven composition/export implementation. The first
    // stable preview uses project resolution; reduced resolution is deferred.
    m_abort.clear();
    if (!m_renderer.setMeltPath(melt.absoluteFilePath())) { fail(m_renderer.error()); return false; }
    m_busy = true;
    m_status = "Preparando prévia da montagem completa...";
    m_renderElapsed.start();
    m_watchdog.start();
    emit changed();
    const bool started = m_renderer.renderProject(localPath(projectFile), m_path);
    if (!started && m_busy) fail("Não foi possível iniciar a renderização da prévia.");
    return started;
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
