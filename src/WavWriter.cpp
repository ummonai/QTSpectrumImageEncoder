#include "WavWriter.h"

#include <fstream>

namespace wav {

namespace {

template <typename T>
void writeValue(std::ofstream& stream, T value)
{
    stream.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

}

bool writeMono16(const std::filesystem::path& path, const std::vector<int16_t>& samples, uint32_t sampleRate)
{
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    if (!file)
        return false;

    constexpr uint32_t chunkId = 0x46464952;
    constexpr uint32_t format = 0x45564157;
    constexpr uint32_t subchunk1Id = 0x20746d66;
    constexpr uint32_t subchunk1Size = 16;
    constexpr uint16_t audioFormat = 1;
    constexpr uint16_t channelsNum = 1;
    constexpr uint16_t bitsPerSample = 16;
    constexpr uint32_t subchunk2Id = 0x61746164;

    const uint16_t blockAlign = channelsNum * (bitsPerSample / 8);
    const uint32_t byteRate = sampleRate * blockAlign;
    const uint32_t subchunk2Size = static_cast<uint32_t>(samples.size() * blockAlign);
    const uint32_t chunkSize = 36 + subchunk2Size;

    writeValue(file, chunkId);
    writeValue(file, chunkSize);
    writeValue(file, format);
    writeValue(file, subchunk1Id);
    writeValue(file, subchunk1Size);
    writeValue(file, audioFormat);
    writeValue(file, channelsNum);
    writeValue(file, sampleRate);
    writeValue(file, byteRate);
    writeValue(file, blockAlign);
    writeValue(file, bitsPerSample);
    writeValue(file, subchunk2Id);
    writeValue(file, subchunk2Size);

    file.write(reinterpret_cast<const char*>(samples.data()), static_cast<std::streamsize>(subchunk2Size));

    return static_cast<bool>(file);
}

}
