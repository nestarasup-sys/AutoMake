#include "ProjectController.h"
#include <QFile>
#include <QCoreApplication>
#include <QFileInfo>
#include <QDir>
#include <QJsonDocument>
#include <QJsonArray>
#include <QSaveFile>
#include <QUrl>
#include <QSet>
#include <QImageReader>
#include <QRegularExpression>
#include <QUuid>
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
bool ProjectController::demoAvailable() const {
    const QDir root(QCoreApplication::applicationDirPath());
    return QFileInfo(root.filePath("demo/automake-script.json")).isFile()
        && QFileInfo(root.filePath("demo/media")).isDir();
}
bool ProjectController::importDemo(const QString &folder) {
    if (!demoAvailable()) { setError("Demonstração não encontrada neste pacote."); return false; }
    const QDir root(QCoreApplication::applicationDirPath());
    return importScript(root.filePath("demo/automake-script.json"), root.filePath("demo/media"), folder);
}
QString ProjectController::projectFolderUrl() const {
    return m_projectPath.isEmpty() ? QString() : QUrl::fromLocalFile(QFileInfo(m_projectPath).absolutePath()).toString();
}
int ProjectController::missingCount() const {
    int count = 0;
    for (const auto &value : m_clips)
        if (value.toMap().value("status").toString() == "missing") ++count;
    return count;
}
void ProjectController::forgetRecent(const QString &path) {
    auto list = recentProjects();
    if (!list.removeAll(path)) return;
    m_settings.setValue("recentProjects", list);
    emit recentProjectsChanged();
}
bool ProjectController::loadProject(const QString &input) {
    QFile file(nativePath(input));
    if (!file.open(QIODevice::ReadOnly)) {
        setError("Não foi possível abrir o projeto.");
        return false;
    }
    if (file.size() > 8 * 1024 * 1024) { setError("Projeto maior que 8 MiB."); return false; }
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    const QJsonObject root = doc.object();
    if (root.value("projectVersion").toString() != "0.1.0" || !root.value("clips").isArray()) {
        setError("Formato de projeto incompatível.");
        return false;
    }
    m_projectPath = QFileInfo(file).absoluteFilePath();
    m_undo.clear();
    m_redo.clear();
    showState(root);
    auto recents = recentProjects();
    recents.removeAll(QFileInfo(file).absoluteFilePath());
    recents.prepend(QFileInfo(file).absoluteFilePath());
    while (recents.size() > 20) recents.removeLast();
    m_settings.setValue("recentProjects", recents);
    emit recentProjectsChanged();
    setError({});
    return true;
}
bool ProjectController::openProject(const QString &path) { return loadProject(path); }
bool ProjectController::recoverProject(const QString &backupPath, const QString &destinationPath) {
    const QString source = nativePath(backupPath);
    const QString target = nativePath(destinationPath);
    QFile backup(source);
    const QFileInfo targetInfo(target);
    if (!source.endsWith(".previous.json", Qt::CaseInsensitive)
        || !backup.open(QIODevice::ReadOnly) || backup.size() > 8 * 1024 * 1024
        || targetInfo.exists() || targetInfo.isSymLink()
        || !target.endsWith(".json", Qt::CaseInsensitive)) {
        setError("Escolha um backup válido e um novo arquivo JSON para recuperação."); return false;
    }
    const auto bytes = backup.readAll();
    const auto root = QJsonDocument::fromJson(bytes).object();
    if (root.value("projectVersion").toString() != "0.1.0" || !root.value("clips").isArray()) {
        setError("Backup incompatível ou corrompido."); return false;
    }
    backup.close();
    // QFile::copy refuses existing destinations, preserving the backup and original.
    if (!QFile::copy(source, target)) {
        setError("Não foi possível criar a cópia recuperada."); return false;
    }
    return loadProject(target);
}
bool ProjectController::importScript(const QString &scriptPath, const QString &mediaFolder, const QString &projectFolder) {
    setError({});
    const QString sourcePath = nativePath(scriptPath);
    const QString destinationPath = nativePath(projectFolder);
    if (destinationPath.trimmed().isEmpty()) { setError("Escolha uma pasta nova."); return false; }
    const QFileInfo destinationInfo(destinationPath);
    const QDir destination(destinationPath);
    if (destinationInfo.isSymLink() || (destinationInfo.exists() &&
        (!destinationInfo.isDir() || !destination.entryList(QDir::AllEntries | QDir::Hidden | QDir::System | QDir::NoDotAndDotDot).isEmpty()))) {
        setError("A pasta do novo projeto deve estar vazia. Nenhum arquivo existente foi alterado."); return false;
    }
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
    const QString baseCanonical = QDir::fromNativeSeparators(QFileInfo(mediaPath).canonicalFilePath());
    const QString basePrefix = baseCanonical.endsWith('/') ? baseCanonical : baseCanonical + '/';
#ifdef Q_OS_WIN
    constexpr auto pathCase = Qt::CaseInsensitive;
#else
    constexpr auto pathCase = Qt::CaseSensitive;
#endif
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
        const QString candidate = QDir::fromNativeSeparators(QFileInfo(base.filePath(name)).canonicalFilePath());
        const bool inside = !baseCanonical.isEmpty() && !candidate.isEmpty()
            && candidate.startsWith(basePrefix, pathCase);
        const bool found = inside && QFileInfo(candidate).isFile();
        resolved.insert("status", found ? "found" : "missing");
        resolved.insert("resolvedPath", found ? QJsonValue(candidate) : QJsonValue(QJsonValue::Null));
        indexed.insert(id, resolved);
    }
    QJsonArray clips, warnings;
    QSet<QString> sceneIds;
    QSet<QString> elementIds;
    int finalFrame = 0;
    for (const auto &sceneValue : scenes) {
        const auto scene = sceneValue.toObject();
        const auto elements = scene.value("elements").toArray();
        if (!wholeNumber(scene.value("startFrame"))
            || !wholeNumber(scene.value("durationFrames"), 1)
            || elements.size() > 10000) {
            setError("Duração de cena inválida.");
            return false;
        }
        const QString sceneId = scene.value("id").toString();
        if (sceneId.isEmpty() || sceneIds.contains(sceneId)) {
            setError("ID de cena vazio ou duplicado.");
            return false;
        }
        sceneIds.insert(sceneId);
        finalFrame = std::max(finalFrame, scene.value("startFrame").toInt()
                                         + scene.value("durationFrames").toInt());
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
            if (element.contains("sourceInFrame") &&
                (!wholeNumber(element.value("sourceInFrame"), 0, 5000000) ||
                 !QStringList{"video","audio","image"}.contains(type) ||
                 qint64(element.value("sourceInFrame").toInt()) + element.value("durationFrames").toInt() > 5000000)) {
                setError("Ponto inicial da mídia inválido."); return false;
            }
            elementIds.insert(id);
            const auto media = indexed.value(assetId).toObject();
            if (!assetId.isEmpty()) {
                const QString expectedKind = type == "scene3d" ? "model3d" : type;
                if (media.value("kind").toString() != expectedKind) {
                    setError("Tipo de mídia incompatível com o elemento.");
                    return false;
                }
            }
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
    if (script.contains("narration") && !script.value("narration").isObject()) {
        setError("Narração inválida: esperado objeto.");
        return false;
    }
    const QJsonObject narration = script.value("narration").toObject();
    if (narration.value("mode").toString() == "import") {
        const QString assetId = narration.value("assetId").toString();
        const auto voiceAsset = indexed.value(assetId).toObject();
        if (assetId.isEmpty() || voiceAsset.value("kind").toString() != "audio") {
            setError("narration.assetId precisa apontar para mídia de áudio.");
            return false;
        }
        const QJsonValue offsetValue = narration.contains("offsetFrames")
            ? narration.value("offsetFrames") : QJsonValue(0);
        if (!wholeNumber(offsetValue, 0, 10000000)
            || offsetValue.toInt() >= finalFrame) {
            setError("A narração começa depois do fim do vídeo.");
            return false;
        }
        bool explicitAudio = false;
        QSet<int> usedTracks;
        for (const auto &clipValue : clips) {
            const auto clip = clipValue.toObject();
            usedTracks.insert(clip.value("track").toInt());
            if (clip.value("type").toString() == "audio"
                && clip.value("assetId").toString() == assetId)
                explicitAudio = true;
        }
        if (!explicitAudio) {
            int voiceTrack = 0;
            for (const int track : usedTracks)
                voiceTrack = std::max(voiceTrack, track + 1);
            if (voiceTrack > 1000) {
                voiceTrack = 0;
                while (voiceTrack <= 1000 && usedTracks.contains(voiceTrack))
                    ++voiceTrack;
            }
            if (voiceTrack > 1000) {
                setError("Nenhuma faixa livre para narração.");
                return false;
            }
            QString voiceId = "__narration__";
            while (elementIds.contains(voiceId))
                voiceId += "_";
            const int offset = offsetValue.toInt();
            const bool missing = voiceAsset.value("status").toString() == "missing";
            QJsonObject voice;
            voice.insert("id", voiceId);
            voice.insert("sceneId", "__narration__");
            voice.insert("type", "audio");
            voice.insert("assetId", assetId);
            voice.insert("track", voiceTrack);
            voice.insert("startFrame", offset);
            voice.insert("timelineStartFrame", offset);
            voice.insert("durationFrames", finalFrame - offset);
            voice.insert("status", missing ? "missing" : "ready");
            voice.insert("resolvedPath", missing ? QJsonValue(QJsonValue::Null)
                                                 : voiceAsset.value("resolvedPath"));
            clips.append(voice);
            if (missing)
                warnings.append(QString("Narração ausente: %1 (clip %2)")
                                .arg(voiceAsset.value("fileName").toString(), voiceId));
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
    project.insert("narration", script.value("narration"));
    project.insert("editable", true);
    QDir dir;
    if (!dir.mkpath(destinationPath + "/input")
        || !dir.mkpath(destinationPath + "/cache")
        || !dir.mkpath(destinationPath + "/renders")
        || !dir.mkpath(destinationPath + "/proxies")) {
        setError("Não foi possível criar a pasta do projeto.");
        return false;
    }
    if (!QFile::copy(sourcePath, destinationPath + "/input/automake-script.json")) {
        setError("Não foi possível copiar o JSON de origem.");
        return false;
    }
    QFile save(destinationPath + "/project.automake.json");
    const auto payload = QJsonDocument(project).toJson(QJsonDocument::Indented);
    if (!save.open(QIODevice::WriteOnly | QIODevice::NewOnly)
        || save.write(payload) != payload.size() || !save.flush()) {
        setError("Não foi possível salvar o projeto.");
        return false;
    }
    save.close();
    return loadProject(destinationPath + "/project.automake.json");
}


int ProjectController::totalFrames() const {
    int total = 0;
    for (const auto &item : m_clips) {
        const auto clip = item.toMap();
        const int start = clip.value("timelineStartFrame").toInt();
        const int duration = clip.value("durationFrames").toInt();
        if (start >= 0 && duration > 0 && start <= 5000000 - duration)
            total = std::max(total, start + duration);
    }
    return total;
}
int ProjectController::laneCount() const {
    int maxTrack = -1;
    for (const auto &item : m_clips)
        maxTrack = std::max(maxTrack, item.toMap().value("track").toInt());
    return std::max(3, std::min(257, maxTrack + 2));
}
int ProjectController::frameStep() const {
    const QJsonObject fps = m_projectData.value("video").toObject().value("fps").toObject();
    const int num = fps.value("num").toInt(30);
    const int den = fps.value("den").toInt(1);
    if (num < 1 || den < 1) return 30;
    return std::max(1, (num + den / 2) / den);
}
void ProjectController::showState(const QJsonObject &state) {
    m_projectData = state;
    m_title = state.value("title").toString();
    m_clips.clear();
    for (const auto &item : state.value("clips").toArray())
        m_clips.append(item.toObject().toVariantMap());
    m_warnings.clear();
    for (const auto &warning : state.value("warnings").toArray())
        m_warnings.append(warning.toString());
    emit projectChanged();
}
bool ProjectController::saveState(const QJsonObject &next) {
    if (m_projectPath.isEmpty()) {
        setError("Abra um projeto antes de editar.");
        return false;
    }
    // Keep the previous saved revision and refuse to clobber outside edits.
    QFile current(m_projectPath);
    if (!current.open(QIODevice::ReadOnly) || current.size() > 8 * 1024 * 1024) {
        setError("Projeto removido ou inacessível. Abra uma cópia de recuperação."); return false;
    }
    const QByteArray oldBytes = current.readAll();
    current.close();
    if (QJsonDocument::fromJson(oldBytes).object() != m_projectData) {
        setError("O projeto mudou fora do AutoMake. Reabra-o antes de editar."); return false;
    }
    const QString backupPath = m_projectPath + ".previous.json";
    const QFileInfo backupInfo(backupPath);
    if (backupInfo.isSymLink() || (backupInfo.exists() && !backupInfo.isFile())) {
        setError("Caminho de backup inseguro."); return false;
    }
    QSaveFile backup(backupPath);
    if (!backup.open(QIODevice::WriteOnly) || backup.write(oldBytes) != oldBytes.size() || !backup.commit()) {
        setError("Não foi possível salvar a revisão anterior. A edição foi cancelada."); return false;
    }
    const QByteArray payload = QJsonDocument(next).toJson(QJsonDocument::Indented);
    QSaveFile save(m_projectPath);
    if (!save.open(QIODevice::WriteOnly)
        || save.write(payload) != payload.size()
        || !save.commit()) {
        setError("Não foi possível salvar a edição.");
        return false;
    }
    return true;
}
bool ProjectController::commitEdit(const QJsonObject &next) {
    if (!saveState(next)) return false;
    m_undo.append(m_projectData);
    if (m_undo.size() > 50) m_undo.removeFirst();
    m_redo.clear();
    showState(next);
    setError({});
    return true;
}
namespace {
bool overlapsSameTrack(const QJsonArray &clips, int editedIndex, const QJsonObject &changed) {
    const int start = changed.value("timelineStartFrame").toInt();
    const int end = start + changed.value("durationFrames").toInt();
    const int track = changed.value("track").toInt();
    const bool audio = changed.value("type").toString() == "audio";
    for (int i = 0; i < clips.size(); ++i) {
        if (i == editedIndex) continue;
        const auto other = clips[i].toObject();
        if (other.value("track").toInt() != track
            || (other.value("type").toString() == "audio") != audio)
            continue;
        const int otherStart = other.value("timelineStartFrame").toInt();
        const int otherEnd = otherStart + other.value("durationFrames").toInt();
        if (start < otherEnd && otherStart < end) return true;
    }
    return false;
}
} // namespace
bool ProjectController::editTitle(const QString &id, const QString &text, int fontSize,
                                  const QString &color, int fadeFrames) {
    if (m_projectPath.isEmpty()) { setError("Abra um projeto primeiro."); return false; }
    if (text.trimmed().isEmpty() || text.size() > 4000 ||
        fontSize < 8 || fontSize > 240 ||
        !QRegularExpression("^#[0-9a-fA-F]{6}$").match(color).hasMatch()) {
        setError("Informe texto de até 4000 caracteres, tamanho 8–240 e cor #RRGGBB.");
        return false;
    }
    auto clips = m_projectData.value("clips").toArray();
    for (int i = 0; i < clips.size(); ++i) {
        auto clip = clips[i].toObject();
        if (clip.value("id").toString() != id) continue;
        if (clip.value("type").toString() != "text") {
            setError("O clipe escolhido não é um título."); return false;
        }
        const int duration = clip.value("durationFrames").toInt();
        if (fadeFrames < 0 || fadeFrames == 1 || fadeFrames > duration) {
            setError("Fade deve ser zero ou ter entre 2 quadros e a duração do título.");
            return false;
        }
        auto style = clip.value("style").toObject();
        style.insert("fontSize", fontSize);
        style.insert("color", color.toUpper());
        clip.insert("text", text);
        clip.insert("style", style);
        if (fadeFrames == 0) clip.remove("animation");
        else clip.insert("animation", QJsonObject{{"preset","fade-in"},{"durationFrames",fadeFrames}});
        if (clip == clips[i].toObject()) { setError({}); return true; }
        clips[i] = clip;
        auto next = m_projectData;
        next.insert("clips", clips);
        return commitEdit(next);
    }
    setError("Título não encontrado."); return false;
}
// Warnings are derived from surviving missing clips, not stale deleted IDs.
static QJsonArray missingClipWarnings(const QJsonArray &clips, const QJsonArray &assets) {
    QJsonArray warnings;
    for (const auto &value : clips) {
        const auto clip = value.toObject();
        if (clip.value("status").toString() != "missing") continue;
        QString name = clip.value("assetId").toString();
        for (const auto &av : assets) {
            const auto a = av.toObject();
            if (a.value("id") == clip.value("assetId")) { name = a.value("fileName").toString(); break; }
        }
        warnings.append(QString("Mídia ausente: %1 (clip %2)").arg(name, clip.value("id").toString()));
    }
    return warnings;
}
bool ProjectController::relinkClip(const QString &id, const QString &filePath) {
    if (m_projectPath.isEmpty()) { setError("Abra um projeto primeiro."); return false; }
    const QFileInfo chosen(nativePath(filePath));
    if (!chosen.isFile() || !chosen.isReadable() || chosen.canonicalFilePath().isEmpty()) {
        setError("Escolha um arquivo local existente e legível."); return false;
    }
    auto clips = m_projectData.value("clips").toArray();
    auto assets = m_projectData.value("assets").toArray();
    QString assetId;
    for (const auto &value : clips) {
        const auto clip = value.toObject();
        if (clip.value("id").toString() == id && clip.value("status").toString() == "missing")
            assetId = clip.value("assetId").toString();
    }
    if (assetId.isEmpty()) { setError("Selecione um clipe de mídia ausente."); return false; }
    int assetIndex = -1;
    QJsonObject asset;
    for (int i = 0; i < assets.size(); ++i) {
        if (assets[i].toObject().value("id").toString() != assetId) continue;
        if (assetIndex >= 0) { setError("ID de mídia duplicado."); return false; }
        assetIndex = i;
        asset = assets[i].toObject();
    }
    if (assetIndex < 0) { setError("Ativo não encontrado no projeto."); return false; }
    const QString expected = QFileInfo(asset.value("fileName").toString()).fileName();
    if (expected.isEmpty() || chosen.fileName() != expected) {
        setError("Selecione o arquivo original com o nome: " + expected); return false;
    }
    const QString kind = asset.value("kind").toString();
    const QString suffix = chosen.suffix().toLower();
    const bool valid = (kind == "image" && QImageReader(chosen.absoluteFilePath()).canRead())
        || (kind == "audio" && QStringList{"wav","mp3","flac","ogg","opus","m4a","aac"}.contains(suffix))
        || (kind == "video" && QStringList{"mp4","mov","mkv","webm","avi","m4v","mts"}.contains(suffix))
        || (kind == "model3d" && QStringList{"glb","gltf","obj","fbx","blend"}.contains(suffix));
    if (!valid) { setError("Formato incompatível com o tipo da mídia."); return false; }
    asset.insert("status", "found");
    asset.insert("resolvedPath", chosen.canonicalFilePath());
    assets[assetIndex] = asset;
    for (int i = 0; i < clips.size(); ++i) {
        auto clip = clips[i].toObject();
        if (clip.value("assetId").toString() != assetId) continue;
        clip.insert("status", "ready");
        clip.insert("resolvedPath", chosen.canonicalFilePath());
        clips[i] = clip;
    }
    const auto warnings = missingClipWarnings(clips, assets);
    auto next = m_projectData;
    next.insert("assets", assets);
    next.insert("clips", clips);
    next.insert("warnings", warnings);
    return commitEdit(next);
}
bool ProjectController::moveClip(const QString &id, int startFrame, int track) {
    if (m_projectPath.isEmpty()) { setError("Abra um projeto primeiro."); return false; }
    auto clips = m_projectData.value("clips").toArray();
    for (int i = 0; i < clips.size(); ++i) {
        auto clip = clips[i].toObject();
        if (clip.value("id").toString() != id) continue;
        const int duration = clip.value("durationFrames").toInt();
        if (track < 0 || track > 256 || startFrame < 0 || duration < 1
            || qint64(startFrame) + duration > 5000000) {
            setError("Posição ou faixa inválida."); return false;
        }
        if (track == clip.value("track").toInt() && startFrame == clip.value("timelineStartFrame").toInt())
            return true;
        clip.insert("timelineStartFrame", startFrame);
        clip.insert("track", track);
        if (overlapsSameTrack(clips, i, clip)) {
            setError("O movimento se sobrepõe a outro clipe da mesma faixa."); return false;
        }
        clips[i] = clip;
        auto next = m_projectData;
        next.insert("clips", clips);
        return commitEdit(next);
    }
    setError("Clipe não encontrado."); return false;
}
bool ProjectController::shiftClip(const QString &id, int deltaFrames) {
    if (m_projectPath.isEmpty()) { setError("Abra um projeto primeiro."); return false; }
    auto clips = m_projectData.value("clips").toArray();
    for (int i = 0; i < clips.size(); ++i) {
        QJsonObject clip = clips[i].toObject();
        if (clip.value("id").toString() != id) continue;
        const qint64 start = clip.value("timelineStartFrame").toInt();
        const qint64 updated = start + deltaFrames;
        if (updated < 0 || updated > 5000000 - clip.value("durationFrames").toInt()) {
            setError("Posição fora da timeline permitida.");
            return false;
        }
        clip.insert("timelineStartFrame", static_cast<int>(updated));
        if (overlapsSameTrack(clips, i, clip)) {
            setError("O movimento se sobrepõe a outro clipe da mesma faixa.");
            return false;
        }
        clips[i] = clip;
        QJsonObject changed = m_projectData;
        changed.insert("clips", clips);
        return commitEdit(changed);
    }
    setError("Clipe não encontrado.");
    return false;
}
bool ProjectController::splitClip(const QString &id, int absoluteFrame) {
    if (m_projectPath.isEmpty()) { setError("Abra um projeto primeiro."); return false; }
    auto clips = m_projectData.value("clips").toArray();
    for (int i = 0; i < clips.size(); ++i) {
        auto left = clips[i].toObject();
        if (left.value("id").toString() != id) continue;
        const QString type = left.value("type").toString();
        if (!QStringList{"video","audio","image"}.contains(type) ||
            !left.value("animation").toObject().isEmpty()) {
            setError("A divisão inicial aceita mídia sem animação."); return false;
        }
        const int start = left.value("timelineStartFrame").toInt();
        const int length = left.value("durationFrames").toInt();
        const int sourceIn = left.value("sourceInFrame").toInt(0);
        const qint64 offset = qint64(absoluteFrame)-start;
        if (offset <= 0 || offset >= length || sourceIn < 0 ||
            qint64(sourceIn) + length > 5000000) {
            setError("Posicione o cursor no interior do clipe."); return false;
        }
        auto right = left;
        right.insert("id", QUuid::createUuid().toString(QUuid::WithoutBraces));
        right.insert("timelineStartFrame", absoluteFrame);
        right.insert("durationFrames", length-int(offset));
        right.insert("sourceInFrame", sourceIn+int(offset));
        // The original scene startFrame is descriptive; keep the new local source offset.
        if (right.contains("startFrame"))
            right.insert("startFrame", right.value("startFrame").toInt()+int(offset));
        left.insert("durationFrames", int(offset));
        left.insert("sourceInFrame", sourceIn);
        clips[i] = left;
        clips.insert(i+1, right);
        auto next = m_projectData;
        next.insert("clips", clips);
        next.insert("warnings", missingClipWarnings(clips, next.value("assets").toArray()));
        return commitEdit(next);
    }
    setError("Clipe não encontrado."); return false;
}
bool ProjectController::trimClip(const QString &id, int deltaFrames) {
    if (m_projectPath.isEmpty()) { setError("Abra um projeto primeiro."); return false; }
    auto clips = m_projectData.value("clips").toArray();
    for (int i = 0; i < clips.size(); ++i) {
        QJsonObject clip = clips[i].toObject();
        if (clip.value("id").toString() != id) continue;
        const qint64 start = clip.value("timelineStartFrame").toInt();
        const qint64 duration = clip.value("durationFrames").toInt() + static_cast<qint64>(deltaFrames);
        if (duration < 1 || start + duration > 5000000 ||
            qint64(clip.value("sourceInFrame").toInt(0)) + duration > 5000000) {
            setError("A duração precisa ter pelo menos um quadro e caber na timeline.");
            return false;
        }
        if (deltaFrames == 0) { setError({}); return true; }
        clip.insert("durationFrames", static_cast<int>(duration));
        if (clip.value("type").toString() == "text") {
            auto animation = clip.value("animation").toObject();
            if (animation.value("preset").toString() == "fade-in" &&
                animation.value("durationFrames").toInt() > duration) {
                if (duration < 2) clip.remove("animation");
                else { animation.insert("durationFrames", int(duration)); clip.insert("animation", animation); }
            }
        }
        if (overlapsSameTrack(clips, i, clip)) {
            setError("A duração se sobrepõe a outro clipe da mesma faixa.");
            return false;
        }
        clips[i] = clip;
        QJsonObject changed = m_projectData;
        changed.insert("clips", clips);
        return commitEdit(changed);
    }
    setError("Clipe não encontrado.");
    return false;
}
bool ProjectController::trimClipStart(const QString &id, int deltaFrames) {
    if (m_projectPath.isEmpty()) { setError("Abra um projeto primeiro."); return false; }
    auto clips = m_projectData.value("clips").toArray();
    for (int i = 0; i < clips.size(); ++i) {
        auto clip = clips[i].toObject();
        if (clip.value("id").toString() != id) continue;
        const QString type = clip.value("type").toString();
        // Animated clips need keyframe rebasing; do not silently change the effect.
        if (!QStringList{"video","audio","image","text"}.contains(type) ||
            !clip.value("animation").toObject().isEmpty()) {
            setError("A borda esquerda aceita clipes sem animação nesta versão."); return false;
        }
        const qint64 start = qint64(clip.value("timelineStartFrame").toInt()) + deltaFrames;
        const qint64 length = qint64(clip.value("durationFrames").toInt()) - deltaFrames;
        const qint64 source = qint64(clip.value("sourceInFrame").toInt(0)) + deltaFrames;
        if (start < 0 || length < 1 || start + length > 5000000 ||
            (type != "text" && (source < 0 || source + length > 5000000))) {
            setError("Corte inicial fora do clipe ou da mídia de origem."); return false;
        }
        if (!deltaFrames) { setError({}); return true; }
        clip.insert("timelineStartFrame", int(start));
        clip.insert("durationFrames", int(length));
        if (type != "text") clip.insert("sourceInFrame", int(source));
        if (overlapsSameTrack(clips, i, clip)) {
            setError("O corte se sobrepõe a outro clipe da mesma faixa."); return false;
        }
        clips[i] = clip;
        auto next = m_projectData;
        next.insert("clips", clips);
        return commitEdit(next);
    }
    setError("Clipe não encontrado."); return false;
}
bool ProjectController::deleteClip(const QString &id) {
    if (m_projectPath.isEmpty()) { setError("Abra um projeto primeiro."); return false; }
    auto clips = m_projectData.value("clips").toArray();
    for (int i = 0; i < clips.size(); ++i) {
        if (clips[i].toObject().value("id").toString() != id) continue;
        clips.removeAt(i);
        QJsonObject changed = m_projectData;
        changed.insert("clips", clips);
        changed.insert("warnings", missingClipWarnings(clips, changed.value("assets").toArray()));
        return commitEdit(changed);
    }
    setError("Clipe não encontrado.");
    return false;
}
bool ProjectController::undoEdit() {
    if (m_undo.isEmpty()) return false;
    QJsonObject restored = m_undo.last();
    if (!saveState(restored)) return false;
    m_redo.append(m_projectData);
    m_undo.removeLast();
    showState(restored);
    return true;
}
bool ProjectController::redoEdit() {
    if (m_redo.isEmpty()) return false;
    QJsonObject restored = m_redo.last();
    if (!saveState(restored)) return false;
    m_undo.append(m_projectData);
    m_redo.removeLast();
    showState(restored);
    return true;
}
