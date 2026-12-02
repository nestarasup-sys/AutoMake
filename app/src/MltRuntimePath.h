#pragma once
#include <QDir>
#include <QFileInfo>
#include <QString>
#include <QUrl>

// Validate a user-selected local executable path, not its publisher or binary
// contents. Never search PATH or execute a candidate to identify it.
inline QString validatedMltRuntimePath(const QString &input) {
    const QUrl url(input);
    const QString path = QDir::fromNativeSeparators(url.isLocalFile() ? url.toLocalFile() : input);
    if (!QDir::isAbsolutePath(path) || path.startsWith("//")) return {};
    const QFileInfo info(path);
    if (!info.isFile() || !info.isReadable() || info.fileName().compare("melt.exe", Qt::CaseInsensitive) != 0)
        return {};
    const QString canonical = info.canonicalFilePath();
    if (canonical.isEmpty() || QDir::fromNativeSeparators(canonical).startsWith("//") ||
        QFileInfo(canonical).fileName().compare("melt.exe", Qt::CaseInsensitive) != 0)
        return {};
    return canonical;
}
