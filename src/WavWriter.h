#pragma once

#include <cstdint>
#include <filesystem>
#include <vector>

namespace wav {

bool writeMono16(const std::filesystem::path& path, const std::vector<int16_t>& samples, uint32_t sampleRate);

}
