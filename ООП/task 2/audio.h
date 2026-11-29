#pragma once

#include <cstdint>
#include <vector>
#include <cstddef>

using Samples = std::vector<std::int16_t>;

inline constexpr std::size_t samplesPerSecond = 44100;

inline std::size_t sampleIndexAt(std::uint64_t seconds, std::size_t sampleCount)
//перевод секунд в индекс семпла
{
    if (seconds > sampleCount / samplesPerSecond) {
        return sampleCount;
    }

    return static_cast<std::size_t>(seconds) * samplesPerSecond;
}