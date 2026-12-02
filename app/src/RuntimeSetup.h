#pragma once
#include <QObject>
#include <QProcess>
#include <QString>
#include <memory>
class QTemporaryDir;

class RuntimeSetup final : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool busy READ busy NOTIFY changed)
    Q_PROPERTY(QString status READ status NOTIFY changed)
    Q_PROPERTY(QString releaseUrl READ releaseUrl CONSTANT)
    Q_PROPERTY(QString referenceVersion READ referenceVersion CONSTANT)
public:
    explicit RuntimeSetup(QObject *parent = nullptr, const QString &root = {});
    ~RuntimeSetup() override;
    bool busy() const { return m_busy; }
    QString status() const { return m_status; }
    QString releaseUrl() const;
    QString referenceVersion() const;
    Q_INVOKABLE bool installArchive(const QString &archive);
    Q_INVOKABLE void cancel();
signals:
    void changed();
    void installed(const QString &meltPath);
    void failed(const QString &error);
private:
    bool fail(const QString &error);
    void finish(int code, QProcess::ExitStatus status);
    QProcess m_process;
    QString m_root;
    QString m_status;
    QString m_unpack;
    std::unique_ptr<QTemporaryDir> m_stage;
    bool m_busy = false;
    bool m_cancelled = false;
};
