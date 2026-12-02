#pragma once
#include <QObject>
#include <QVariantList>
#include <QJsonObject>
#include <QSettings>
#include <QVector>

class ProjectController final : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString title READ title NOTIFY projectChanged)
    Q_PROPERTY(QStringList recentProjectPaths READ recentProjects NOTIFY recentProjectsChanged)
    Q_PROPERTY(bool demoAvailable READ demoAvailable CONSTANT)
    Q_PROPERTY(QString projectFolderUrl READ projectFolderUrl NOTIFY projectChanged)
    Q_PROPERTY(int missingCount READ missingCount NOTIFY projectChanged)
    Q_PROPERTY(QString projectPath READ projectPath NOTIFY projectChanged)
    Q_PROPERTY(bool canUndo READ canUndo NOTIFY projectChanged)
    Q_PROPERTY(bool canRedo READ canRedo NOTIFY projectChanged)
    Q_PROPERTY(int frameStep READ frameStep NOTIFY projectChanged)
    Q_PROPERTY(int totalFrames READ totalFrames NOTIFY projectChanged)
    Q_PROPERTY(int laneCount READ laneCount NOTIFY projectChanged)
    Q_PROPERTY(QVariantList clips READ clips NOTIFY projectChanged)
    Q_PROPERTY(QStringList warnings READ warnings NOTIFY projectChanged)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)
    Q_PROPERTY(bool darkTheme READ darkTheme WRITE setDarkTheme NOTIFY themeChanged)
public:
    explicit ProjectController(QObject *parent = nullptr);
    QString title() const { return m_title; }
    QString projectPath() const { return m_projectPath; }
    bool canUndo() const { return !m_undo.isEmpty(); }
    bool canRedo() const { return !m_redo.isEmpty(); }
    int frameStep() const;
    int totalFrames() const;
    int laneCount() const;
    QVariantList clips() const { return m_clips; }
    QStringList warnings() const { return m_warnings; }
    QString error() const { return m_error; }
    bool darkTheme() const { return m_darkTheme; }
    void setDarkTheme(bool dark);
    Q_INVOKABLE bool importScript(const QString &scriptPath, const QString &mediaFolder, const QString &projectFolder);
    Q_INVOKABLE bool recoverProject(const QString &backupPath, const QString &destinationPath);
    Q_INVOKABLE bool openProject(const QString &filePath);
    Q_INVOKABLE QStringList recentProjects() const;
    bool demoAvailable() const;
    QString projectFolderUrl() const;
    int missingCount() const;
    Q_INVOKABLE bool importDemo(const QString &folder);
    Q_INVOKABLE void forgetRecent(const QString &path);
    Q_INVOKABLE bool editTitle(const QString &id, const QString &text, int fontSize,
                               const QString &color, int fadeFrames);
    Q_INVOKABLE bool relinkClip(const QString &id, const QString &filePath);
    Q_INVOKABLE bool moveClip(const QString &id, int startFrame, int track);
    Q_INVOKABLE bool shiftClip(const QString &id, int deltaFrames);
    Q_INVOKABLE bool splitClip(const QString &id, int absoluteFrame);
    Q_INVOKABLE bool trimClip(const QString &id, int deltaFrames);
    Q_INVOKABLE bool trimClipStart(const QString &id, int deltaFrames);
    Q_INVOKABLE bool deleteClip(const QString &id);
    Q_INVOKABLE bool undoEdit();
    Q_INVOKABLE bool redoEdit();
signals:
    void projectChanged();
    void recentProjectsChanged();
    void errorChanged();
    void themeChanged();
private:
    void setError(const QString &error);
    bool loadProject(const QString &filePath);
    bool saveState(const QJsonObject &next);
    void showState(const QJsonObject &state);
    bool commitEdit(const QJsonObject &next);
    QString m_title;
    QString m_projectPath;
    QJsonObject m_projectData;
    QVector<QJsonObject> m_undo;
    QVector<QJsonObject> m_redo;
    QVariantList m_clips;
    QStringList m_warnings;
    QString m_error;
    bool m_darkTheme = true;
    QSettings m_settings;
};
