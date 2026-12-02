#pragma once
#include <QObject>
#include <QProcess>
#include <QString>
#include <QFile>
#include <QTimer>
#include <QCryptographicHash>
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
    void copyChunk();
    void closeCopy();
    QProcess m_process;
    QTimer m_copyTimer;
    QFile m_source;
    QFile m_privateZip;
    QCryptographicHash m_hash{QCryptographicHash::Sha256};
    QString m_tar;
    qint64 m_total = 0;
    qint64 m_expectedBytes = 0;
    int m_lastPercent = -1;
    QString m_root;
    QString m_status;
    QString m_unpack;
    std::unique_ptr<QTemporaryDir> m_stage;
    bool m_busy = false;
    bool m_cancelled = false;
};
