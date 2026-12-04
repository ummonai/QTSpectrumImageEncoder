#pragma once

#include <QImage>
#include <QString>

#include <cstdint>
#include <vector>

enum class WindowFunction
{
    Hann,
    Hamming,
    Blackman,
    BlackmanHarris,
    Rectangular
};

const std::vector<WindowFunction>& windowFunctions();
QString windowFunctionName(WindowFunction function);

struct SpectrogramParameters
{
    int fftSize = 1024;
    int hopSize = 256;
    WindowFunction window = WindowFunction::Hann;
    double dynamicRangeDb = 80.0;
};

QImage computeSpectrogram(const std::vector<int16_t>& samples, SpectrogramParameters parameters = {});
