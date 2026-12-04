#include "Spectrogram.h"

#include <algorithm>
#include <cmath>
#include <complex>
#include <numbers>

namespace {

void fft(std::vector<std::complex<double>>& data)
{
    const size_t n = data.size();

    for (size_t i = 1, j = 0; i < n; ++i) {
        size_t bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;
        if (i < j)
            std::swap(data[i], data[j]);
    }

    for (size_t length = 2; length <= n; length <<= 1) {
        const double angle = -2.0 * std::numbers::pi / static_cast<double>(length);
        const std::complex<double> step(std::cos(angle), std::sin(angle));
        for (size_t start = 0; start < n; start += length) {
            std::complex<double> twiddle(1.0, 0.0);
            for (size_t k = 0; k < length / 2; ++k) {
                const std::complex<double> even = data[start + k];
                const std::complex<double> odd = data[start + k + length / 2] * twiddle;
                data[start + k] = even + odd;
                data[start + k + length / 2] = even - odd;
                twiddle *= step;
            }
        }
    }
}

}

QImage computeSpectrogram(const std::vector<int16_t>& samples, SpectrogramParameters parameters)
{
    const int fftSize = parameters.fftSize;
    const int hopSize = parameters.hopSize;
    const int bins = fftSize / 2;

    if (samples.size() < static_cast<size_t>(fftSize))
        return {};

    const int frames = static_cast<int>((samples.size() - fftSize) / hopSize) + 1;

    std::vector<double> window(fftSize);
    for (int i = 0; i < fftSize; ++i)
        window[i] = 0.5 - 0.5 * std::cos(2.0 * std::numbers::pi * i / (fftSize - 1));

    std::vector<float> magnitudes(static_cast<size_t>(frames) * bins);
    std::vector<std::complex<double>> buffer(fftSize);
    double maxMagnitude = 0.0;

    for (int frame = 0; frame < frames; ++frame) {
        const size_t offset = static_cast<size_t>(frame) * hopSize;
        for (int i = 0; i < fftSize; ++i)
            buffer[i] = std::complex<double>(samples[offset + i] * window[i], 0.0);

        fft(buffer);

        for (int bin = 0; bin < bins; ++bin) {
            const double magnitude = std::abs(buffer[bin]);
            magnitudes[static_cast<size_t>(frame) * bins + bin] = static_cast<float>(magnitude);
            maxMagnitude = std::max(maxMagnitude, magnitude);
        }
    }

    QImage image(frames, bins, QImage::Format_Grayscale8);
    image.fill(0);

    if (maxMagnitude <= 0.0)
        return image;

    for (int bin = 0; bin < bins; ++bin) {
        uchar* row = image.scanLine(bins - 1 - bin);
        for (int frame = 0; frame < frames; ++frame) {
            const double magnitude = magnitudes[static_cast<size_t>(frame) * bins + bin];
            const double decibels = 20.0 * std::log10(std::max(magnitude / maxMagnitude, 1e-12));
            const double level = std::clamp(1.0 + decibels / parameters.dynamicRangeDb, 0.0, 1.0);
            row[frame] = static_cast<uchar>(std::lround(level * 255.0));
        }
    }

    return image;
}
