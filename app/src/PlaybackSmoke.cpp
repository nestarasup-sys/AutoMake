#include "PlaybackSmoke.h"
#include "PreviewProxyService.h"
#include <QGuiApplication>
#include <QAudioBufferOutput>
#include <QAudioBuffer>
#include <QVideoFrame>
#include <QVideoSink>
#include <QTimer>
#include <QDebug>

// Exercise actual decoded video frames and audio buffers, not merely stream metadata.
int playbackSmoke(QGuiApplication &app, const QString &project, const QString &melt) {
    QVideoSink sink;
    QAudioBufferOutput audioBuffers;
    PreviewProxyService proxy;
    auto *player = proxy.player();
    player->setAudioOutput(nullptr); // headless runner has no guaranteed sound device
    player->setAudioBufferOutput(&audioBuffers);
    proxy.attachVideoSink(&sink);
    int videoCount = 0, audioCount = 0, stage = 0;
    QObject::connect(&sink, &QVideoSink::videoFrameChanged, &app, [&](const QVideoFrame &frame) {
        if (frame.isValid()) ++videoCount;
    });
    QObject::connect(&audioBuffers, &QAudioBufferOutput::audioBufferReceived, &app,
        [&](const QAudioBuffer &buffer) { if (buffer.isValid() && buffer.byteCount() > 0) ++audioCount; });
    QObject::connect(&proxy, &PreviewProxyService::failed, &app, [&](const QString &reason) {
        qCritical() << reason; app.exit(51);
    });
    QObject::connect(player, &QMediaPlayer::errorOccurred, &app,
        [&](QMediaPlayer::Error, const QString &reason) { qCritical() << reason; app.exit(52); });
    QObject::connect(player, &QMediaPlayer::mediaStatusChanged, &app, [&](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::LoadedMedia && stage == 0) proxy.play();
    });
    QTimer poll;
    poll.setInterval(50);
    QObject::connect(&poll, &QTimer::timeout, &app, [&]() {
        if (stage == 0 && player->position() >= 450 && videoCount >= 2 && audioCount >= 2) {
            proxy.pause();
            stage = 1;
        } else if (stage == 1 && player->playbackState() == QMediaPlayer::PausedState && player->isSeekable()) {
            stage = 2;
            proxy.seekFrame(45); // synthetic 30fps test, 1.5s
        } else if (stage == 2 && player->position() >= 1400 && player->position() <= 1700) {
            stage = 3;
            proxy.play();
        } else if (stage == 3 && player->position() >= 1900 && player->hasAudio() && player->hasVideo()) {
            qInfo() << "Playback aprovado: quadros" << videoCount << "buffers de áudio" << audioCount
                    << "posição" << player->position() << "ms";
            proxy.invalidate();
            if (proxy.ready() || !player->source().isEmpty()) { app.exit(54); return; }
            app.exit(0);
        }
    });
    poll.start();
    QTimer::singleShot(180000, &app, [&]() {
        qCritical() << "Timeout playback" << stage << videoCount << audioCount << player->position() << proxy.status();
        app.exit(53);
    });
    if (!proxy.prepare(project, melt)) return 50;
    return app.exec();
}
