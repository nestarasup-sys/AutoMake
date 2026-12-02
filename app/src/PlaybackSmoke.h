#pragma once
#include <QString>
class QGuiApplication;
int playbackSmoke(QGuiApplication &app, const QString &project, const QString &melt);

int longPlaybackSmoke(QGuiApplication &app, const QString &project, const QString &melt);

int measureAudioGain(QGuiApplication &app, const QString &original, const QString &edited, double expectedDb);
