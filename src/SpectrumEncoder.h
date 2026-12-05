#pragma once

#include <QImage>

#include <cstdint>
#include <vector>

struct EncoderParameters
{
    uint32_t spectralResolution = 512;
    double outputLength = 10.0;
    double lowFrequency = 0.0;
    double highFrequency = 22050.0;
    uint32_t pixelsPerSecond = 256;
    uint32_t sampleRate = 44100;
    bool performTailoff = false;
    double tailoffFactor = 0.1;
    bool normalize = true;
    double normalizedPeakDb = -1.0;
    bool logMapping = true;
    double logRangeDb = 80.0;
    bool randomPhase = true;
};

class SpectrumEncoder
{
public:
    explicit SpectrumEncoder(EncoderParameters parameters = {});

    std::vector<int16_t> encode(const QImage& image) const;

    const EncoderParameters& parameters() const { return m_parameters; }

private:
    EncoderParameters m_parameters;
};
