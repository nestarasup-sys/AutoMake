#include "PlaybackSmoke.h"
#include "PreviewProxyService.h"
#include <QGuiApplication>
#include <QAudioBufferOutput>
#include <QAudioBuffer>
#include <QVideoFrame>
#include <QVideoSink>
#include <QTimer>
#include <QDebug>
#include <QElapsedTimer>
#include <QMediaDevices>
#include <QAudioDevice>

// Exercise actual decoded video frames and audio buffers, not merely stream metadata.
int playbackSmoke(QGuiApplication &app, const QString &project, const QString &melt) {
    QVideoSink sink;
    QAudioBufferOutput audioBuffers;
    PreviewProxyService proxy;
    auto *player = proxy.player();
    // Qt 6.8 FFmpeg can decode to QAudioBufferOutput without a physical device.
    // When a device exists keep the normal pipeline, but mute it for CI.
    if (QMediaDevices::audioOutputs().isEmpty()) player->setAudioOutput(nullptr);
    else if (player->audioOutput()) player->audioOutput()->setMuted(true);
    qInfo() << "Audio devices" << QMediaDevices::audioOutputs().size();
    player->setAudioBufferOutput(&audioBuffers);
    proxy.attachVideoSink(&sink);
    int videoCount = 0, audioCount = 0, stage = 0;
    int resumeVideoCount = 0, resumeAudioCount = 0;
    QElapsedTimer elapsed;
    elapsed.start();
    qint64 lastLog = -1000;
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
    QObject::connect(&proxy, &PreviewProxyService::prepared, &app, [&](const QString &path) {
        qInfo() << "Proxy preparado" << path;
        proxy.play(); // Qt starts playback when loading is complete.
    });
    QObject::connect(player, &QMediaPlayer::mediaStatusChanged, &app, [&](QMediaPlayer::MediaStatus status) {
        qInfo() << "Media status" << status << "stage" << stage;
        if ((status == QMediaPlayer::LoadedMedia || status == QMediaPlayer::BufferedMedia) && stage == 0 && proxy.ready()) proxy.play();
    });
    QObject::connect(player, &QMediaPlayer::playbackStateChanged, &app, [&](QMediaPlayer::PlaybackState state) {
        qInfo() << "Playback state" << state << "stage" << stage;
    });
    QTimer poll;
    poll.setInterval(50);
    QObject::connect(&poll, &QTimer::timeout, &app, [&]() {
        if (elapsed.elapsed() - lastLog >= 1000) {
            lastLog = elapsed.elapsed();
            qInfo() << "Playback diagnóstico" << "stage" << stage << "position" << player->position()
                    << "duration" << player->duration() << "video" << videoCount << "audio" << audioCount
                    << "status" << player->mediaStatus() << "seekable" << player->isSeekable()
                    << "proxy" << proxy.status();
        }
        if (stage == 0 && player->position() >= 450 && videoCount >= 2 && audioCount >= 2) {
            stage = 1;
            proxy.pause();
        } else if (stage == 1 && player->playbackState() == QMediaPlayer::PausedState && player->isSeekable()) {
            stage = 2;
            proxy.seekFrame(45); // synthetic 30fps test, 1.5s
        } else if (stage == 2 && player->position() >= 1400 && player->position() <= 1700) {
            stage = 3;
            resumeVideoCount = videoCount;
            resumeAudioCount = audioCount;
            proxy.play();
        } else if (stage == 3 && player->position() >= 1900 && player->hasAudio() && player->hasVideo()
                   && videoCount > resumeVideoCount && audioCount > resumeAudioCount) {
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

/* Continuous 180-second reference playback with actual decoded data.
 * Audio buffers on a headless runner are not evidence of audible playback.
 */
int longPlaybackSmoke(QGuiApplication &app, const QString &project, const QString &melt) {
    QVideoSink sink;
    QAudioBufferOutput audioBuffers;
    PreviewProxyService proxy;
    auto *player = proxy.player();
    if (QMediaDevices::audioOutputs().isEmpty()) player->setAudioOutput(nullptr);
    else if (player->audioOutput()) player->audioOutput()->setMuted(true);
    player->setAudioBufferOutput(&audioBuffers);
    proxy.attachVideoSink(&sink);
    int videoCount = 0, audioCount = 0;
    qint64 totalAudioUs = 0, lastVideoEndUs = -1, lastAudioEndUs = -1, maxPosition = 0;
    QElapsedTimer playbackElapsed;
    bool started = false;
    bool reachedEnd = false;
    QObject::connect(&sink, &QVideoSink::videoFrameChanged, &app, [&](const QVideoFrame &frame) {
        if (!frame.isValid()) return;
        ++videoCount;
        lastVideoEndUs = qMax(lastVideoEndUs, frame.endTime());
    });
    QObject::connect(&audioBuffers, &QAudioBufferOutput::audioBufferReceived, &app,
        [&](const QAudioBuffer &buffer) {
            if (!buffer.isValid() || buffer.byteCount() <= 0) return;
            ++audioCount;
            totalAudioUs += buffer.duration();
            if (buffer.startTime() >= 0)
                lastAudioEndUs = qMax(lastAudioEndUs, buffer.startTime() + buffer.duration());
        });
    QObject::connect(player, &QMediaPlayer::positionChanged, &app, [&](qint64 ms) {
        maxPosition = qMax(maxPosition, ms);
    });
    QObject::connect(&proxy, &PreviewProxyService::failed, &app, [&](const QString &reason) {
        qCritical() << "Prévia longa falhou:" << reason; app.exit(111);
    });
    QObject::connect(player, &QMediaPlayer::errorOccurred, &app,
        [&](QMediaPlayer::Error, const QString &reason) {
            qCritical() << "Decodificação longa falhou:" << reason; app.exit(112);
        });
    QObject::connect(&proxy, &PreviewProxyService::prepared, &app, [&](const QString &path) {
        qInfo() << "Proxy longo preparado" << path;
        proxy.play();
    });
    QObject::connect(player, &QMediaPlayer::playbackStateChanged, &app, [&](QMediaPlayer::PlaybackState state) {
        if (state == QMediaPlayer::PlayingState && !started) {
            started = true;
            playbackElapsed.start();
        }
    });
    QObject::connect(player, &QMediaPlayer::mediaStatusChanged, &app, [&](QMediaPlayer::MediaStatus state) {
        if ((state == QMediaPlayer::LoadedMedia || state == QMediaPlayer::BufferedMedia)
            && !started && proxy.ready()) proxy.play();
        if (state != QMediaPlayer::EndOfMedia || reachedEnd) return;
        reachedEnd = true;
        QTimer::singleShot(200, &app, [&]() {
            const qint64 wallMs = started ? playbackElapsed.elapsed() : 0;
            qInfo() << "Long playback summary: durationMs" << player->duration()
                    << "maxPositionMs" << maxPosition << "wallMs" << wallMs
                    << "videoFrames" << videoCount << "audioBuffers" << audioCount
                    << "audioDecodedUs" << totalAudioUs
                    << "lastVideoEndUs" << lastVideoEndUs << "lastAudioEndUs" << lastAudioEndUs;
            // Fixture: 180 s / 30 fps = 5400 frames. Allow some headless display drops,
            // but require actual decoding throughout nearly the whole timeline.
            const bool valid = player->hasVideo() && player->hasAudio()
                && player->duration() >= 179000 && player->duration() <= 181000
                && maxPosition >= 179000 && wallMs >= 175000 && wallMs <= 240000
                && videoCount >= 4320 && audioCount > 100 && totalAudioUs >= 171000000
                && (lastVideoEndUs < 0 || lastVideoEndUs >= 178000000)
                && (lastAudioEndUs < 0 || lastAudioEndUs >= 178000000);
            if (!valid) { qCritical() << "Prévia longa não cumpriu os critérios."; app.exit(113); return; }
            qInfo() << "Playback longo aprovado: 180 segundos completos.";
            proxy.invalidate();
            app.exit(0);
        });
    });
    QTimer progress;
    progress.setInterval(10000);
    QObject::connect(&progress, &QTimer::timeout, &app, [&]() {
        qInfo() << "Long playback progress" << maxPosition << videoCount << audioCount << proxy.status();
    });
    progress.start();
    QTimer::singleShot(540000, &app, [&]() {
        qCritical() << "Timeout preview longo:" << maxPosition << videoCount << audioCount << proxy.status();
        app.exit(114);
    });
    if (!proxy.prepare(project, melt)) return 110;
    return app.exec();
}
