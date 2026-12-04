#pragma once

#include "Spectrogram.h"

#include <QMainWindow>

#include <cstdint>
#include <vector>

class DrawingCanvas;
class EncoderParametersWidget;
class SpectrogramSettingsWidget;
class SpectrogramView;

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

private:
    SpectrogramParameters spectrogramParameters() const;

    DrawingCanvas* m_canvas = nullptr;
    SpectrogramView* m_spectrogram = nullptr;
    EncoderParametersWidget* m_parameters = nullptr;
    SpectrogramSettingsWidget* m_spectrogramSettings = nullptr;
    std::vector<int16_t> m_samples;
    uint32_t m_samplesSampleRate = 0;
};
