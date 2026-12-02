#include "VideoEngineAdapter.h"
#include "MltProjectWriter.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QTemporaryDir>
#include <QUrl>

namespace {
QString localPath(const QString &input) {
    const QUrl url(input);
    return url.isLocalFile() ? url.toLocalFile() : input;
}
}

VideoEngineAdapter::VideoEngineAdapter(QObject *parent)
    : QObject(parent), m_settings("AutoMake", "AutoMake") {
    m_meltPath = m_settings.value("meltPath").toString();
    m_status = "Escolha melt.exe e um projeto para exportar.";
    m_process.setProcessChannelMode(QProcess::MergedChannels);
    connect(&m_process, &QProcess::readyRead, this, [this]() {
        m_logTail += QString::fromLocal8Bit(m_process.readAll());
        if (m_logTail.size() > 8000) m_logTail = m_logTail.right(8000);
    });
    connect(&m_process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart && m_busy)
            failure("Não foi possível iniciar melt.exe. Verifique se selecionou o runtime MLT correto.");
    });
    connect(&m_process,
            QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this](int code, QProcess::ExitStatus exitStatus) {
        if (!m_busy) return;
        m_busy = false;
        const bool produced = QFileInfo(m_output).isFile()
                           && QFileInfo(m_output).size() > 1000;
        if (code == 0 && exitStatus == QProcess::NormalExit && produced) {
            m_lastOutput = m_output;
            m_error.clear();
            m_status = "Exportação concluída: " + m_output;
            emit stateChanged();
            emit renderCompleted(m_output);
        } else {
            QString detail = m_logTail.right(1400).trimmed();
            if (detail.isEmpty()) detail = "Código de saída: " + QString::number(code);
            failure("MLT não conseguiu exportar. " + detail);
        }
        m_tempDir.reset();
    });
}
VideoEngineAdapter::~VideoEngineAdapter() = default;

void VideoEngineAdapter::beginStatus(const QString &status) {
    m_status = status;
    emit stateChanged();
}
void VideoEngineAdapter::failure(const QString &message) {
    m_busy = false;
    m_error = message;
    m_status = "Falha na exportação.";
    emit stateChanged();
    emit renderFailed(message);
    m_tempDir.reset();
}
void VideoEngineAdapter::setMeltPath(const QString &path) {
    if (m_busy) return;
    m_meltPath = localPath(path);
    m_settings.setValue("meltPath", m_meltPath);
    emit stateChanged();
}
bool VideoEngineAdapter::renderProject(const QString &projectFile,
                                       const QString &outputFile) {
    if (m_busy) return false;
    m_error.clear();
    m_logTail.clear();
    const QString source = localPath(projectFile);
    const QString output = localPath(outputFile);
    const QFileInfo melt(m_meltPath);
    if (!melt.exists() || !melt.isFile()) {
        failure("Selecione o executável melt.exe de uma instalação MLT/Shotcut confiável.");
        return false;
    }
    if (source.isEmpty() || !QFileInfo(source).isFile()) {
        failure("Abra primeiro um projeto AutoMake válido.");
        return false;
    }
    if (QFileInfo(output).suffix().compare("mp4", Qt::CaseInsensitive) != 0) {
        failure("A saída deve ser um arquivo .mp4.");
        return false;
    }
    if (QFileInfo(output).absoluteFilePath() == QFileInfo(source).absoluteFilePath()) {
        failure("A saída não pode sobrescrever o arquivo do projeto.");
        return false;
    }
    QFile projectFileHandle(source);
    if (!projectFileHandle.open(QIODevice::ReadOnly)
        || projectFileHandle.size() > 8 * 1024 * 1024) {
        failure("Projeto inacessível ou grande demais.");
        return false;
    }
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(projectFileHandle.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        failure("JSON do projeto inválido.");
        return false;
    }
    m_tempDir = std::make_unique<QTemporaryDir>();
    if (!m_tempDir->isValid()) {
        failure("Não foi possível preparar arquivos temporários da exportação.");
        return false;
    }
    const QString xmlPath = m_tempDir->filePath("timeline.mlt");
    QString xmlError;
    if (!MltProjectWriter::write(doc.object(), xmlPath, &xmlError)) {
        failure(xmlError);
        return false;
    }
    m_output = QFileInfo(output).absoluteFilePath();
    m_busy = true;
    beginStatus("Exportando MP4 com MLT (processo externo)...");
    m_process.setWorkingDirectory(melt.absolutePath());
    m_process.setProgram(melt.absoluteFilePath());
    m_process.setArguments({
        QDir::toNativeSeparators(xmlPath),
        "-consumer", "avformat:" + QDir::fromNativeSeparators(m_output),
        "vcodec=libx264", "acodec=aac", "ab=128k", "real_time=-1"
    });
    // QProcess lança diretamente o EXE, sem cmd.exe, PowerShell ou shell.
    m_process.start();
    return true;
}
void VideoEngineAdapter::cancelRender() {
    if (!m_busy) return;
    m_process.kill();
    // Finished callback registra a interrupção; não apaga o projeto.
}
