#pragma once
#include <QObject>
#include <QVariantList>
#include <QJsonObject>
#include <QSettings>

class ProjectController final : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString title READ title NOTIFY projectChanged)
    Q_PROPERTY(QString projectPath READ projectPath NOTIFY projectChanged)
    Q_PROPERTY(QVariantList clips READ clips NOTIFY projectChanged)
    Q_PROPERTY(QStringList warnings READ warnings NOTIFY projectChanged)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)
    Q_PROPERTY(bool darkTheme READ darkTheme WRITE setDarkTheme NOTIFY themeChanged)
public:
    explicit ProjectController(QObject *parent = nullptr);
    QString title() const { return m_title; }
    QString projectPath() const { return m_projectPath; }
    QVariantList clips() const { return m_clips; }
    QStringList warnings() const { return m_warnings; }
    QString error() const { return m_error; }
    bool darkTheme() const { return m_darkTheme; }
    void setDarkTheme(bool dark);
    Q_INVOKABLE bool importScript(const QString &scriptPath, const QString &mediaFolder, const QString &projectFolder);
    Q_INVOKABLE bool openProject(const QString &filePath);
    Q_INVOKABLE QStringList recentProjects() const;
signals:
    void projectChanged();
    void errorChanged();
    void themeChanged();
private:
    void setError(const QString &error);
    bool loadProject(const QString &filePath);
    QString m_title;
    QString m_projectPath;
    QVariantList m_clips;
    QStringList m_warnings;
    QString m_error;
    bool m_darkTheme = true;
    QSettings m_settings;
};
