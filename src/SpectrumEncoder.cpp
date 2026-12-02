#include "SpectrumEncoder.h"

#include <algorithm>
#include <cmath>
#include <numbers>

SpectrumEncoder::SpectrumEncoder(EncoderParameters parameters)
    : m_parameters(parameters)
{
}

std::vector<int16_t> SpectrumEncoder::encode(const QImage& image) const
{
    if (image.isNull() || image.height() == 0)
        return {};

    const auto& p = m_parameters;

    const double aspectRatio = image.width() / static_cast<double>(image.height());
    const int height = static_cast<int>(p.spectralResolution);
    const int width = std::max(1, static_cast<int>(std::lround(height * aspectRatio)));

    const QImage source = image.convertToFormat(QImage::Format_Grayscale8)
                              .scaled(width, height, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

    const double frequencyStep = (p.highFrequency - p.lowFrequency) / static_cast<double>(p.spectralResolution);
    const uint32_t samplesPerColumn = p.sampleRate / p.pixelsPerSecond;
    const uint32_t tailoffSamples = static_cast<uint32_t>(samplesPerColumn * p.tailoffFactor);
    const uint32_t tailoffStart = samplesPerColumn - tailoffSamples;

    std::vector<double> envelope(samplesPerColumn, 1.0);
    if (p.performTailoff && tailoffSamples > 0) {
        for (uint32_t i = tailoffStart; i < samplesPerColumn; ++i)
            envelope[i] = 1.0 - static_cast<double>(i - tailoffStart + 1) / tailoffSamples;
    }

    std::vector<double> mix(static_cast<size_t>(samplesPerColumn) * width, 0.0);

    for (int y = 0; y < height; ++y) {
        const uchar* row = source.constScanLine(y);
        const double frequency = p.lowFrequency + (p.spectralResolution - y) * frequencyStep;
        const double angularStep = 2.0 * std::numbers::pi * frequency / p.sampleRate;

        for (int x = 0; x < width; ++x) {
            const uchar intensity = row[x];
            if (intensity == 0)
                continue;

            const double amplitude = intensity / 255.0 / p.spectralResolution;
            const size_t offset = static_cast<size_t>(x) * samplesPerColumn;

            for (uint32_t i = 0; i < samplesPerColumn; ++i)
                mix[offset + i] += amplitude * envelope[i] * std::sin(angularStep * (offset + i));
        }
    }

    double gain = 1.0;
    if (p.normalize) {
        double peak = 0.0;
        for (double value : mix)
            peak = std::max(peak, std::abs(value));
        if (peak > 0.0)
            gain = p.normalizedPeak / peak;
    }

    std::vector<int16_t> samples(mix.size());
    std::transform(mix.begin(), mix.end(), samples.begin(), [gain](double value) {
        return static_cast<int16_t>(std::lround(std::clamp(value * gain, -1.0, 1.0) * INT16_MAX));
    });

    return samples;
}
