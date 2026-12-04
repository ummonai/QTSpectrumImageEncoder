#pragma once

#include <QImage>

#include <cstdint>
#include <vector>

struct SpectrogramParameters
{
    int fftSize = 1024;
    int hopSize = 256;
    double dynamicRangeDb = 80.0;
};

QImage computeSpectrogram(const std::vector<int16_t>& samples, SpectrogramParameters parameters = {});
