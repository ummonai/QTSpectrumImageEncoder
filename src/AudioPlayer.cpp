#include "AudioPlayer.h"

#include <QAudioFormat>
#include <QAudioSink>
#include <QMediaDevices>

#include <algorithm>

AudioPlayer::AudioPlayer(QObject* parent)
    : QObject(parent)
{
    m_timer.setInterval(16);
    connect(&m_timer, &QTimer::timeout, this, &AudioPlayer::updatePosition);
}

AudioPlayer::~AudioPlayer()
{
    blockSignals(true);
    stop();
}

void AudioPlayer::play(const std::vector<int16_t>& samples, uint32_t sampleRate)
{
    stop();

    if (samples.empty() || sampleRate == 0)
        return;

    QAudioFormat format;
    format.setSampleRate(static_cast<int>(sampleRate));
    format.setChannelCount(1);
    format.setSampleFormat(QAudioFormat::Int16);

    m_data = QByteArray(reinterpret_cast<const char*>(samples.data()), static_cast<qsizetype>(samples.size() * sizeof(int16_t)));
    m_buffer.setBuffer(&m_data);
    m_buffer.open(QIODevice::ReadOnly);
    m_sampleRate = sampleRate;

    m_sink = new QAudioSink(QMediaDevices::defaultAudioOutput(), format, this);
    connect(m_sink, &QAudioSink::stateChanged, this, &AudioPlayer::handleStateChanged);
    m_sink->start(&m_buffer);

    if (m_sink->error() != QAudio::NoError) {
        stop();
        return;
    }

    m_timer.start();
    emit playingChanged(true);
    emit positionChanged(0.0);
}

void AudioPlayer::stop()
{
    if (!m_sink)
        return;

    m_timer.stop();
    m_sink->disconnect(this);
    m_sink->stop();
    m_sink->deleteLater();
    m_sink = nullptr;
    m_buffer.close();

    emit positionChanged(-1.0);
    emit playingChanged(false);
}

void AudioPlayer::updatePosition()
{
    if (!m_sink)
        return;

    const double processed = m_sink->processedUSecs() * m_sampleRate / 1e6;
    const double queued = std::max<qsizetype>(0, m_sink->bufferSize() - m_sink->bytesFree()) / static_cast<double>(sizeof(int16_t));
    emit positionChanged(std::max(0.0, processed - queued));
}

void AudioPlayer::handleStateChanged(QAudio::State state)
{
    if (state == QAudio::StoppedState || (state == QAudio::IdleState && m_buffer.atEnd()))
        stop();
}
