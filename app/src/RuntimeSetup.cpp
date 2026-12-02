#include "RuntimeSetup.h"
#include "RuntimeReference.h"
#include "MltRuntimePath.h"
#include <QCryptographicHash>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#include <QStorageInfo>
#include <QTemporaryDir>
#include <QUrl>
#include <QUuid>
#ifdef Q_OS_WIN
#include <windows.h>
#endif

namespace {
QString systemTar() {
#ifdef Q_OS_WIN
    wchar_t buffer[MAX_PATH] = {};
    const auto n = GetSystemDirectoryW(buffer, MAX_PATH);
    if (n > 0 && n < MAX_PATH)
        return QDir(QString::fromWCharArray(buffer, int(n))).filePath("tar.exe");
#endif
    return {};
}
constexpr qint64 MaxArchive = 512LL*1024*1024;
constexpr qint64 MinFree = 2LL*1024*1024*1024;
}
RuntimeSetup::RuntimeSetup(QObject *parent, const QString &root)
    : QObject(parent),
      m_root(root.isEmpty() ? QDir(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation)).filePath("runtimes") : root) {
    m_status = "Selecione o ZIP oficial da versão " + referenceVersion() + ".";
    m_process.setProcessChannelMode(QProcess::MergedChannels);
    connect(&m_process, &QProcess::readyRead, this, [this]() { m_process.readAll(); });
    connect(&m_process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError error) {
        if (m_busy && error == QProcess::FailedToStart) fail("Não foi possível iniciar o extrator nativo do Windows.");
    });
    connect(&m_process, &QProcess::finished, this, &RuntimeSetup::finish);
}
RuntimeSetup::~RuntimeSetup() {
    m_process.disconnect(this);
    if (m_process.state() != QProcess::NotRunning) {
        m_process.kill();
        m_process.waitForFinished(3000);
    }
}
QString RuntimeSetup::releaseUrl() const { return QString::fromLatin1(AUTOMAKE_RUNTIME_RELEASE); }
QString RuntimeSetup::referenceVersion() const { return QString::fromLatin1(AUTOMAKE_RUNTIME_VERSION); }
bool RuntimeSetup::fail(const QString &error) {
    m_busy = false;
    m_stage.reset();
    m_status = error;
    emit changed();
    emit failed(error);
    return false;
}
bool RuntimeSetup::installArchive(const QString &input) {
    if (m_busy || m_process.state() != QProcess::NotRunning) return false;
    const auto tar = systemTar();
    if (!QFileInfo(tar).isFile()) return fail("O extrator tar.exe do Windows não está disponível.");
    const QUrl url(input);
    const auto path = QDir::fromNativeSeparators(url.isLocalFile() ? url.toLocalFile() : input);
    const QFileInfo info(path);
    if (!QDir::isAbsolutePath(path) || path.startsWith("//") || !info.isFile() || info.isSymLink() ||
        info.suffix().compare("zip", Qt::CaseInsensitive) || info.size() <= 0 || info.size() > MaxArchive)
        return fail("Escolha o ZIP oficial local, sem atalhos, de até 512 MiB.");
    if (!QDir().mkpath(m_root) || QFileInfo(m_root).isSymLink()) return fail("Pasta local de runtimes indisponível.");
    if (QStorageInfo(m_root).bytesAvailable() < MinFree) return fail("São necessários pelo menos 2 GiB livres para preparar o motor.");
    m_stage = std::make_unique<QTemporaryDir>(QDir(m_root).filePath(".setup-XXXXXX"));
    if (!m_stage->isValid()) return fail("Não foi possível criar a pasta temporária.");
    m_busy = true; m_cancelled = false;
    m_status = "Conferindo SHA-256 do ZIP oficial...";
    emit changed();
    // Copy and hash the exact bytes that will be extracted. No user ZIP is
    // passed to tar until its bytes match the pinned upstream archive.
    QFile source(path), privateZip(m_stage->filePath("reference.zip"));
    if (!source.open(QIODevice::ReadOnly) || !privateZip.open(QIODevice::WriteOnly | QIODevice::NewOnly))
        return fail("Não foi possível ler/copiar o ZIP.");
    QCryptographicHash hash(QCryptographicHash::Sha256);
    qint64 total = 0;
    while (!source.atEnd()) {
        const auto bytes = source.read(1024*1024);
        if (bytes.isEmpty() || (total += bytes.size()) > MaxArchive || privateZip.write(bytes) != bytes.size()) {
            source.close(); privateZip.close(); return fail("Erro ao copiar o ZIP.");
        }
        hash.addData(bytes);
    }
    source.close();
    if (!privateZip.flush()) { privateZip.close(); return fail("Erro ao gravar a cópia temporária."); }
    privateZip.close();
    if (hash.result().toHex() != QByteArray(AUTOMAKE_RUNTIME_SHA256))
        return fail("SHA-256 diferente do ZIP oficial fixado. Nenhum arquivo foi extraído.");
    m_unpack = m_stage->filePath("unpacked");
    if (!QDir().mkpath(m_unpack)) return fail("Não foi possível preparar a extração.");
    m_status = "Extraindo a distribuição oficial intacta, sem executar o motor...";
    emit changed();
    m_process.setProgram(tar);
    m_process.setArguments({"-xf", privateZip.fileName(), "-C", m_unpack});
    m_process.setWorkingDirectory(m_stage->path());
    m_process.start();
    return true;
}
void RuntimeSetup::cancel() {
    if (!m_busy) return;
    m_cancelled = true;
    m_process.kill();
}
void RuntimeSetup::finish(int code, QProcess::ExitStatus status) {
    if (!m_busy) return;
    if (m_cancelled || code != 0 || status != QProcess::NormalExit) {
        fail(m_cancelled ? "Preparação cancelada." : "Falha ao extrair o ZIP oficial."); return;
    }
    QStringList candidates;
    QDirIterator it(m_unpack, {"melt.exe"}, QDir::Files | QDir::NoSymLinks, QDirIterator::Subdirectories);
    while (it.hasNext()) candidates.append(it.next());
    if (candidates.size() != 1 || validatedMltRuntimePath(candidates.first()).isEmpty()) {
        fail("O ZIP não contém exatamente um motor local válido."); return;
    }
    const QString relative = QDir(m_unpack).relativeFilePath(candidates.first());
    const auto name = "shotcut-" + referenceVersion() + "-" + QUuid::createUuid().toString(QUuid::WithoutBraces);
    const auto target = QDir(m_root).filePath(name);
    if (QFileInfo::exists(target) || !QDir().rename(m_unpack, target)) {
        fail("Não foi possível publicar o runtime em uma nova pasta local."); return;
    }
    const auto melt = validatedMltRuntimePath(QDir(target).filePath(relative));
    if (melt.isEmpty()) { fail("Motor extraído, mas não localizado; selecione manualmente."); return; }
    m_busy = false;
    m_stage.reset();
    m_status = "Motor preparado. A exportação usará a distribuição oficial local.";
    emit changed();
    emit installed(melt);
}
