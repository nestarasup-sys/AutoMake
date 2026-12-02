#include "FramePreviewAdapter.h"
#include "MltProjectWriter.h"
#include "MltRuntimePath.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonParseError>
#include <QTemporaryDir>
#include <QUrl>
#include <algorithm>

namespace {
QString fromUrl(const QString &input) {
    const QUrl url(input);
    return url.isLocalFile() ? url.toLocalFile() : input;
}
}

FramePreviewAdapter::FramePreviewAdapter(QObject *parent) : QObject(parent) {
    m_process.setProcessChannelMode(QProcess::MergedChannels);
    connect(&m_process, &QProcess::readyRead, this, [this]() {
        m_log += QString::fromLocal8Bit(m_process.readAll());
        if (m_log.size() > 6000) m_log = m_log.right(6000);
    });
    connect(&m_process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError e) {
        if (m_busy && e == QProcess::FailedToStart)
            fail("Não foi possível iniciar melt.exe para o preview.");
    });
    connect(&m_process,
            QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this,
            [this](int code, QProcess::ExitStatus status) {
        if (!m_busy) return;
        m_busy = false;
        if (m_invalidated) { m_temp.reset(); emit changed(); return; }
        const QFileInfo info(m_outputPath);
        if (status == QProcess::NormalExit && code == 0
            && info.isFile() && info.size() > 500) {
            m_currentFrame = m_requestedFrame;
            m_frameUrl = QUrl::fromLocalFile(info.absoluteFilePath()).toString();
            m_error.clear();
            emit changed();
            emit frameReady(m_currentFrame, info.absoluteFilePath());
        } else {
            fail("MLT não produziu o quadro solicitado. " + m_log.right(900));
        }
    });
}
FramePreviewAdapter::~FramePreviewAdapter() {
    if (m_process.state() != QProcess::NotRunning) {
        m_process.kill();
        m_process.waitForFinished(3000);
    }
}

void FramePreviewAdapter::fail(const QString &message) {
    m_busy = false;
    m_error = message;
    emit changed();
    emit frameFailed(message);
}
bool FramePreviewAdapter::requestFrame(const QString &projectInput,
                                      const QString &meltInput, int frame,
                                      const QString &outputInput) {
    if (m_busy || m_process.state() != QProcess::NotRunning) return false;
    m_invalidated = false;
    m_frameUrl.clear();
    m_currentFrame = -1;
    m_error.clear();
    emit changed();
    const QString projectFile = fromUrl(projectInput);
    const QString meltExe = validatedMltRuntimePath(meltInput);
    const QFileInfo melt(meltExe);
    if (meltExe.isEmpty()) {
        fail("Selecione melt.exe de uma instalação confiável.");
        return false;
    }
    if (frame < 0 || frame > 5000000) {
        fail("Quadro de preview fora do intervalo permitido.");
        return false;
    }
    QFile source(projectFile);
    if (!source.open(QIODevice::ReadOnly) || source.size() > 8 * 1024 * 1024) {
        fail("Não foi possível abrir o projeto AutoMake.");
        return false;
    }
    QJsonParseError parseError;
    const auto doc = QJsonDocument::fromJson(source.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        fail("JSON do projeto inválido.");
        return false;
    }
    const auto clips = doc.object().value("clips").toArray();
    int last = 0;
    for (const auto &item : clips) {
        const auto o = item.toObject();
        last = std::max(last, o.value("timelineStartFrame").toInt() +
                              o.value("durationFrames").toInt());
    }
    if (frame >= last) {
        fail("O quadro solicitado está além do fim do projeto.");
        return false;
    }

    m_temp = std::make_unique<QTemporaryDir>();
    if (!m_temp->isValid()) {
        fail("Não foi possível preparar o cache temporário do preview.");
        return false;
    }
    const QString xml = m_temp->filePath("preview.mlt");
    QString writeError;
    if (!MltProjectWriter::write(doc.object(), xml, &writeError)) {
        fail(writeError);
        return false;
    }
    m_requestedFrame = frame;
    m_outputPath = outputInput.isEmpty()
        ? m_temp->filePath("frame.png")
        : QFileInfo(fromUrl(outputInput)).absoluteFilePath();
    if (QFileInfo(m_outputPath).suffix().compare("png", Qt::CaseInsensitive) != 0) {
        fail("O preview deve ser salvo em .png.");
        return false;
    }
    QFile::remove(m_outputPath);
    m_log.clear();
    m_busy = true;
    emit changed();
    m_process.setWorkingDirectory(melt.absolutePath());
    m_process.setProgram(melt.absoluteFilePath());
    m_process.setArguments({
        QDir::toNativeSeparators(xml),
        "in=" + QString::number(frame),
        "out=" + QString::number(frame),
        "-consumer", "avformat:" + QDir::fromNativeSeparators(m_outputPath),
        "vcodec=png", "f=image2", "update=1", "an=1", "real_time=-1"
    });
    m_process.start();
    return true;
}
void FramePreviewAdapter::cancel() {
    if (m_busy) m_process.kill();
}

void FramePreviewAdapter::invalidate() {
    m_invalidated = true;
    m_frameUrl.clear();
    m_currentFrame = -1;
    m_error.clear();
    if (m_busy) m_process.kill();
    else m_temp.reset();
    emit changed();
}
