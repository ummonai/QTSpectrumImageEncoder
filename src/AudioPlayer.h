#pragma once

#include <QAudio>
#include <QBuffer>
#include <QByteArray>
#include <QObject>
#include <QTimer>

#include <cstdint>
#include <vector>

class QAudioSink;

class AudioPlayer : public QObject
{
    Q_OBJECT

public:
    explicit AudioPlayer(QObject* parent = nullptr);
    ~AudioPlayer() override;

    bool isPlaying() const { return m_sink != nullptr; }

public slots:
    void play(const std::vector<int16_t>& samples, uint32_t sampleRate);
    void stop();

signals:
    void playingChanged(bool playing);
    void positionChanged(double sample);

private:
    void updatePosition();
    void handleStateChanged(QAudio::State state);

    QAudioSink* m_sink = nullptr;
    QByteArray m_data;
    QBuffer m_buffer;
    QTimer m_timer;
    uint32_t m_sampleRate = 0;
};
