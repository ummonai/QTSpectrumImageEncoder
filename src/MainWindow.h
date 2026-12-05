#pragma once

#include "Spectrogram.h"

#include <QMainWindow>

#include <cstdint>
#include <vector>

class QPushButton;
class AudioPlayer;
class DrawingCanvas;
class EncoderParametersWidget;
class SpectrogramSettingsWidget;
class SpectrogramView;
class WaveformView;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void convert();
    void updateSpectrogram();
    void updateColorMap();
    void updateSpectrogramPixelsPerSecond();
    void exportWav();
    void exportPng();
    void togglePlayback();
    void updatePlayhead(double sample);

private:
    SpectrogramParameters spectrogramParameters() const;

    DrawingCanvas* m_canvas = nullptr;
    SpectrogramView* m_spectrogram = nullptr;
    WaveformView* m_waveform = nullptr;
    EncoderParametersWidget* m_parameters = nullptr;
    SpectrogramSettingsWidget* m_spectrogramSettings = nullptr;
    QPushButton* m_exportWavButton = nullptr;
    QPushButton* m_playButton = nullptr;
    AudioPlayer* m_player = nullptr;
    std::vector<int16_t> m_samples;
    uint32_t m_samplesSampleRate = 0;
};
