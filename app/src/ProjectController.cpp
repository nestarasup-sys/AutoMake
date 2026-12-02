#include "ProjectController.h"
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QJsonDocument>
#include <QJsonArray>
#include <QSaveFile>
#include <QUrl>
#include <QSet>
#include <algorithm>

static QString nativePath(const QString &value) {
    const QUrl url(value);
    return url.isLocalFile() ? url.toLocalFile() : value;
}
static bool wholeNumber(const QJsonValue &v, int minimum = 0, int maximum = 10000000) {
    if (!v.isDouble()) return false;
    const double n = v.toDouble();
    return n >= minimum && n <= maximum && n == static_cast<int>(n);
}
ProjectController::ProjectController(QObject *parent)
    : QObject(parent), m_settings("AutoMake", "AutoMake") {
    m_darkTheme = m_settings.value("darkTheme", true).toBool();
}
void ProjectController::setError(const QString &error) {
    if (m_error == error) return;
    m_error = error;
    emit errorChanged();
}
void ProjectController::setDarkTheme(bool dark) {
    if (m_darkTheme == dark) return;
    m_darkTheme = dark;
    m_settings.setValue("darkTheme", dark);
    emit themeChanged();
}
QStringList ProjectController::recentProjects() const {
    return m_settings.value("recentProjects").toStringList();
}
bool ProjectController::loadProject(const QString &input) {
    QFile file(nativePath(input));
    if (!file.open(QIODevice::ReadOnly)) {
        setError("Não foi possível abrir o projeto.");
        return false;
    }
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    const QJsonObject root = doc.object();
    if (root.value("projectVersion").toString() != "0.1.0" || !root.value("clips").isArray()) {
        setError("Formato de projeto incompatível.");
        return false;
    }
    m_title = root.value("title").toString();
    m_projectPath = QFileInfo(file).absoluteFilePath();
    m_clips.clear();
    for (const auto &clip : root.value("clips").toArray())
        m_clips.append(clip.toObject().toVariantMap());
    m_warnings.clear();
    for (const auto &warning : root.value("warnings").toArray())
        m_warnings.append(warning.toString());
    auto recents = recentProjects();
    recents.removeAll(QFileInfo(file).absoluteFilePath());
    recents.prepend(QFileInfo(file).absoluteFilePath());
    while (recents.size() > 20) recents.removeLast();
    m_settings.setValue("recentProjects", recents);
    setError({});
    emit projectChanged();
    return true;
}
bool ProjectController::openProject(const QString &path) { return loadProject(path); }
bool ProjectController::importScript(const QString &scriptPath, const QString &mediaFolder, const QString &projectFolder) {
    setError({});
    const QString sourcePath = nativePath(scriptPath);
    const QString destinationPath = nativePath(projectFolder);
    const QString mediaPath = nativePath(mediaFolder);
    QFile source(sourcePath);
    if (!source.open(QIODevice::ReadOnly) || source.size() > 8 * 1024 * 1024) {
        setError("JSON indisponível ou maior que 8 MiB.");
        return false;
    }
    QJsonParseError parseError;
    const auto doc = QJsonDocument::fromJson(source.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        setError("JSON inválido.");
        return false;
    }
    const QJsonObject script = doc.object();
    const auto settings = script.value("project").toObject();
    const auto fps = settings.value("fps").toObject();
    const auto assets = script.value("assets").toArray();
    const auto scenes = script.value("scenes").toArray();
    if (script.value("schemaVersion").toString() != "1.0.0"
        || settings.value("title").toString().trimmed().isEmpty()
        || !wholeNumber(settings.value("width"), 64, 16384)
        || !wholeNumber(settings.value("height"), 64, 16384)
        || !wholeNumber(fps.value("num"), 1, 240000)
        || !wholeNumber(fps.value("den"), 1, 1001)
        || scenes.isEmpty() || scenes.size() > 10000 || assets.size() > 10000) {
        setError("Estrutura de projeto inválida ou versão não suportada.");
        return false;
    }
    QJsonObject indexed;
    QSet<QString> assetIds;
    const QDir base(mediaPath);
    const QString baseCanonical = QFileInfo(mediaPath).canonicalFilePath();
    for (const auto &value : assets) {
        const auto a = value.toObject();
        const QString id = a.value("id").toString();
        const QString name = a.value("fileName").toString();
        const QString kind = a.value("kind").toString();
        const QStringList parts = name.split('/', Qt::KeepEmptyParts);
        if (id.isEmpty() || assetIds.contains(id) || name.isEmpty()
            || name.contains('\\') || name.contains(':')
            || name.startsWith('/') || parts.contains("..") || parts.contains(".") || parts.contains("")
            || !QStringList{"image", "video", "audio", "model3d"}.contains(kind)) {
            setError("Referência de mídia inválida ou insegura.");
            return false;
        }
        assetIds.insert(id);
        QJsonObject resolved = a;
        const QString candidate = QFileInfo(base.filePath(name)).canonicalFilePath();
        const bool inside = !baseCanonical.isEmpty() && !candidate.isEmpty()
            && candidate.startsWith(baseCanonical + QDir::separator(), Qt::CaseInsensitive);
        const bool found = inside && QFileInfo(candidate).isFile();
        resolved.insert("status", found ? "found" : "missing");
        resolved.insert("resolvedPath", found ? QJsonValue(candidate) : QJsonValue(QJsonValue::Null));
        indexed.insert(id, resolved);
    }
    QJsonArray clips, warnings;
    for (const auto &sceneValue : scenes) {
        const auto scene = sceneValue.toObject();
        const auto elements = scene.value("elements").toArray();
        if (!wholeNumber(scene.value("startFrame"))
            || !wholeNumber(scene.value("durationFrames"), 1)
            || elements.size() > 10000) {
            setError("Duração de cena inválida.");
            return false;
        }
        QSet<QString> elementIds;
        for (const auto &value : elements) {
            QJsonObject element = value.toObject();
            const QString id = element.value("id").toString();
            const QString type = element.value("type").toString();
            const QString assetId = element.value("assetId").toString();
            if (id.isEmpty() || elementIds.contains(id)
                || !QStringList{"video", "image", "audio", "text", "shape", "scene3d"}.contains(type)
                || !wholeNumber(element.value("track"), 0, 1000)
                || !wholeNumber(element.value("startFrame"))
                || !wholeNumber(element.value("durationFrames"), 1)
                || element.value("startFrame").toInt() + element.value("durationFrames").toInt() > scene.value("durationFrames").toInt()
                || (!assetId.isEmpty() && !assetIds.contains(assetId))
                || (QStringList{"video", "image", "audio", "scene3d"}.contains(type) && assetId.isEmpty())) {
                setError("Elemento de timeline inválido.");
                return false;
            }
            elementIds.insert(id);
            const auto media = indexed.value(assetId).toObject();
            const bool missing = !assetId.isEmpty() && media.value("status").toString() == "missing";
            element.insert("sceneId", scene.value("id"));
            element.insert("timelineStartFrame", scene.value("startFrame").toInt() + element.value("startFrame").toInt());
            element.insert("status", missing ? "missing" : "ready");
            element.insert("resolvedPath", missing || assetId.isEmpty()
                ? QJsonValue(QJsonValue::Null) : media.value("resolvedPath"));
            clips.append(element);
            if (missing) warnings.append(QString("Mídia ausente: %1 (clip %2)")
                .arg(media.value("fileName").toString(), id));
        }
    }
    QJsonObject project;
    project.insert("projectVersion", "0.1.0");
    project.insert("sourceSchemaVersion", "1.0.0");
    project.insert("title", settings.value("title"));
    project.insert("video", QJsonObject{{"width", settings.value("width")},
                                        {"height", settings.value("height")},
                                        {"fps", settings.value("fps")}});
    QJsonArray allAssets;
    for (auto it = indexed.begin(); it != indexed.end(); ++it) allAssets.append(it.value());
    project.insert("assets", allAssets);
    project.insert("clips", clips);
    project.insert("warnings", warnings);
    project.insert("editable", true);
    QDir dir;
    if (!dir.mkpath(destinationPath + "/input")
        || !dir.mkpath(destinationPath + "/cache")
        || !dir.mkpath(destinationPath + "/renders")
        || !dir.mkpath(destinationPath + "/proxies")) {
        setError("Não foi possível criar a pasta do projeto.");
        return false;
    }
    QFile::remove(destinationPath + "/input/automake-script.json");
    if (!QFile::copy(sourcePath, destinationPath + "/input/automake-script.json")) {
        setError("Não foi possível copiar o JSON de origem.");
        return false;
    }
    QSaveFile save(destinationPath + "/project.automake.json");
    if (!save.open(QIODevice::WriteOnly)
        || save.write(QJsonDocument(project).toJson(QJsonDocument::Indented)) < 0
        || !save.commit()) {
        setError("Não foi possível salvar o projeto.");
        return false;
    }
    return loadProject(destinationPath + "/project.automake.json");
}
