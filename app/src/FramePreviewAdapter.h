#pragma once
#include <QObject>
#include <QProcess>
#include <QString>
#include <memory>
class QTemporaryDir;

// Preview sob demanda de um quadro da montagem inteira via MLT externo.
// Não é reprodução contínua: cada seek produz um PNG real e o Qt mostra a imagem.
class FramePreviewAdapter final : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool busy READ busy NOTIFY changed)
    Q_PROPERTY(QString frameUrl READ frameUrl NOTIFY changed)
    Q_PROPERTY(QString error READ error NOTIFY changed)
    Q_PROPERTY(int currentFrame READ currentFrame NOTIFY changed)
public:
    explicit FramePreviewAdapter(QObject *parent = nullptr);
    ~FramePreviewAdapter() override;
    bool busy() const { return m_busy; }
    QString frameUrl() const { return m_frameUrl; }
    QString error() const { return m_error; }
    int currentFrame() const { return m_currentFrame; }
    Q_INVOKABLE bool requestFrame(const QString &projectFile,
                                 const QString &meltExe, int frame,
                                 const QString &outputPng = QString());
    Q_INVOKABLE void cancel();
    Q_INVOKABLE void invalidate();
signals:
    void changed();
    void frameReady(int frame, const QString &path);
    void frameFailed(const QString &message);
private:
    void fail(const QString &message);
    QProcess m_process;
    std::unique_ptr<QTemporaryDir> m_temp;
    QString m_frameUrl;
    QString m_error;
    QString m_outputPath;
    QString m_log;
    int m_requestedFrame = 0;
    int m_currentFrame = -1;
    bool m_busy = false;
    bool m_invalidated = false;
};
