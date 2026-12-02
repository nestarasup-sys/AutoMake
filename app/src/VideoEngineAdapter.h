#pragma once
#include <QObject>
#include <QProcess>
#include <QSettings>
#include <QString>
#include <memory>

class QTemporaryDir;

/**
 * Backend MLT v0: exportação assíncrona via melt.exe externo, sem linkagem
 * direta com Shotcut nem execução de comandos a partir do JSON.
 */
class VideoEngineAdapter final : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool busy READ busy NOTIFY stateChanged)
    Q_PROPERTY(QString status READ status NOTIFY stateChanged)
    Q_PROPERTY(QString error READ error NOTIFY stateChanged)
    Q_PROPERTY(QString lastOutput READ lastOutput NOTIFY stateChanged)
    Q_PROPERTY(QString outputFolderUrl READ outputFolderUrl NOTIFY stateChanged)
    Q_PROPERTY(QString meltPath READ meltPath NOTIFY stateChanged)
public:
    explicit VideoEngineAdapter(QObject *parent = nullptr);
    ~VideoEngineAdapter() override;
    bool busy() const { return m_busy; }
    QString status() const { return m_status; }
    QString error() const { return m_error; }
    QString lastOutput() const { return m_lastOutput; }
    QString outputFolderUrl() const;
    QString meltPath() const { return m_meltPath; }

    Q_INVOKABLE bool setMeltPath(const QString &path);
    Q_INVOKABLE bool renderProject(const QString &projectFile, const QString &outputFile);
    Q_INVOKABLE void cancelRender();

signals:
    void stateChanged();
    void renderCompleted(const QString &outputPath);
    void renderFailed(const QString &message);
    void renderCancelled();

private:
    void failure(const QString &message);
    void beginStatus(const QString &status);
    QProcess m_process;
    QSettings m_settings;
    std::unique_ptr<QTemporaryDir> m_tempDir;
    std::unique_ptr<QTemporaryDir> m_stagingDir;
    QString m_meltPath;
    QString m_output;
    QString m_stagedOutput;
    QString m_lastOutput;
    QString m_error;
    QString m_status;
    QString m_logTail;
    bool m_busy = false;
    bool m_cancelled = false;
};
