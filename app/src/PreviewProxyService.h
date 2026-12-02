#pragma once
#include <QObject>
#include "VideoEngineAdapter.h"
#include <QElapsedTimer>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QVideoSink>
#include <QTimer>
#include <QUrl>
#include <memory>

class QTemporaryDir;

// One temporary composition per revision, never a source clip in isolation.
class PreviewProxyService final : public QObject {
    Q_OBJECT
    Q_PROPERTY(QMediaPlayer* player READ player CONSTANT)
    Q_PROPERTY(bool busy READ busy NOTIFY changed)
    Q_PROPERTY(bool ready READ ready NOTIFY changed)
    Q_PROPERTY(QString status READ status NOTIFY changed)
    Q_PROPERTY(QString outputPath READ outputPath NOTIFY changed)
    Q_PROPERTY(int currentFrame READ currentFrame NOTIFY positionChanged)
public:
    explicit PreviewProxyService(QObject *parent = nullptr);
    ~PreviewProxyService() override;
    QMediaPlayer *player() { return &m_player; }
    bool busy() const { return m_busy; }
    bool ready() const { return m_ready; }
    QString status() const { return m_status; }
    QString outputPath() const { return m_ready ? m_path : QString(); }
    int currentFrame() const;
    Q_INVOKABLE bool prepare(const QString &projectFile, const QString &meltExe);
    Q_INVOKABLE void invalidate();
    Q_INVOKABLE void attachVideoSink(QVideoSink *sink);
    Q_INVOKABLE void play();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void seekFrame(int frame);
    Q_INVOKABLE void setVolume(qreal volume);
signals:
    void changed();
    void positionChanged();
    void prepared(const QString &path);
    void failed(const QString &reason);
private:
    void fail(const QString &reason);
    void abort(const QString &reason);
    void finishAbort();
    QTimer m_watchdog;
    QElapsedTimer m_renderElapsed;
    QAudioOutput m_audio;
    QMediaPlayer m_player;
    std::unique_ptr<QTemporaryDir> m_temp;
    QString m_path, m_status = "Prepare a prévia da montagem.", m_abort;
    int m_num = 30, m_den = 1, m_frames = 0;
    bool m_busy = false, m_ready = false;
    // Destroy renderer before removing its destination directory.
    VideoEngineAdapter m_renderer;
};
