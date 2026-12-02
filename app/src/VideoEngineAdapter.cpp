#include "VideoEngineAdapter.h"
#include "MltProjectWriter.h"
#include "MltRuntimePath.h"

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
    m_meltPath = validatedMltRuntimePath(m_settings.value("meltPath").toString());
    m_status = m_meltPath.isEmpty() ? "Escolha melt.exe de uma instalação confiável." : "Motor configurado. Abra um projeto para exportar.";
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
        if (m_cancelled) {
            m_cancelled = false;
            m_stagingDir.reset();
            m_tempDir.reset();
            m_error.clear();
            m_status = "Exportação cancelada. Nenhum MP4 incompleto foi publicado.";
            emit stateChanged();
            emit renderCancelled();
            return;
        }
        const bool produced = QFileInfo(m_stagedOutput).isFile()
                           && QFileInfo(m_stagedOutput).size() > 1000;
        if (code == 0 && exitStatus == QProcess::NormalExit && produced) {
            // QFile::rename refuses an existing destination. Both paths share a filesystem.
            if (!QFile::rename(m_stagedOutput, m_output)) {
                failure("Não foi possível publicar o MP4. O destino já existe ou está inacessível.");
                return;
            }
            m_stagingDir.reset();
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
VideoEngineAdapter::~VideoEngineAdapter() {
    m_process.disconnect(this);
    if (m_process.state() != QProcess::NotRunning) {
        m_process.kill();
        m_process.waitForFinished(3000);
    }
}

QString VideoEngineAdapter::outputFolderUrl() const {
    return m_lastOutput.isEmpty() ? QString() : QUrl::fromLocalFile(QFileInfo(m_lastOutput).absolutePath()).toString();
}
void VideoEngineAdapter::beginStatus(const QString &status) {
    m_status = status;
    emit stateChanged();
}
void VideoEngineAdapter::failure(const QString &message) {
    m_busy = false;
    m_error = message;
    m_status = "Falha na exportação.";
    emit stateChanged();
    m_stagingDir.reset();
    m_tempDir.reset();
    emit renderFailed(message);
}
bool VideoEngineAdapter::setMeltPath(const QString &path) {
    if (m_busy) {
        m_error = "Aguarde a exportação terminar antes de trocar o motor.";
        emit stateChanged();
        return false;
    }
    const auto valid = validatedMltRuntimePath(path);
    if (valid.isEmpty()) {
        m_error = "Escolha um melt.exe local, existente e legível de uma instalação confiável.";
        emit stateChanged();
        return false;
    }
    m_meltPath = valid;
    m_settings.setValue("meltPath", m_meltPath);
    m_error.clear();
    m_status = "Motor MLT configurado.";
    emit stateChanged();
    return true;
}
bool VideoEngineAdapter::renderProject(const QString &projectFile,
                                       const QString &outputFile) {
    if (m_busy || m_process.state() != QProcess::NotRunning) return false;
    m_error.clear();
    m_cancelled = false;
    m_logTail.clear();
    const QString source = localPath(projectFile);
    const QString output = localPath(outputFile);
    const auto validMelt = validatedMltRuntimePath(m_meltPath);
    const QFileInfo melt(validMelt);
    if (validMelt.isEmpty()) {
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
    const QFileInfo target(output);
    if (target.exists() || target.isSymLink()) {
        failure("O arquivo de destino já existe. Escolha um novo nome; AutoMake não sobrescreve mídias ou exportações.");
        return false;
    }
    const QString directory = target.absolutePath();
    if (!QFileInfo(directory).isDir() || !QFileInfo(directory).isWritable()) {
        failure("A pasta de exportação não existe ou não permite gravação.");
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
    m_stagingDir = std::make_unique<QTemporaryDir>(QDir(directory).filePath(".automake-render-XXXXXX"));
    if (!m_stagingDir->isValid()) {
        failure("Não foi possível criar uma pasta temporária junto ao destino."); return false;
    }
    m_output = target.absoluteFilePath();
    m_stagedOutput = m_stagingDir->filePath("render.mp4");
    m_busy = true;
    beginStatus("Exportando MP4 com MLT (processo externo)...");
    m_process.setWorkingDirectory(melt.absolutePath());
    m_process.setProgram(melt.absoluteFilePath());
    m_process.setArguments({
        QDir::toNativeSeparators(xmlPath),
        "-consumer", "avformat:" + QDir::fromNativeSeparators(m_stagedOutput),
        "vcodec=libx264", "acodec=aac", "ab=128k", "real_time=-1"
    });
    // QProcess lança diretamente o EXE, sem cmd.exe, PowerShell ou shell.
    m_process.start();
    return true;
}
void VideoEngineAdapter::cancelRender() {
    if (!m_busy) return;
    m_cancelled = true;
    m_process.kill();
    // Finished callback cleans staging, without publishing or reporting an error.
}
