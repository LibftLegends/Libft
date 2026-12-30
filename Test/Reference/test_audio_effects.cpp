#include "../../Modules/Audio/Effects/effects.hpp"
#include <algorithm>
#include <cstdio>
#include <random>
#include <vector>

namespace
{
constexpr uint32_t SAMPLES = 8192U;

static int16_t limit(int64_t value)
{
    return (static_cast<int16_t>(std::clamp<int64_t>(value, INT16_MIN, INT16_MAX)));
}

// Store the entire timeline. Only values from exactly one delay ago contribute.
static int32_t compare(std::mt19937 &rng, uint32_t frames)
{
    std::uniform_int_distribution<int32_t> sample(INT16_MIN, INT16_MAX);
    std::uniform_int_distribution<uint32_t> size(1U, 193U);
    std::uniform_int_distribution<uint32_t> gain(0U, 1000U);
    std::uniform_int_distribution<uint32_t> feedback(0U, 999U);
    std::vector<int16_t> input(SAMPLES);
    std::vector<int16_t> history(SAMPLES);
    ft_audio_delay delay;
    uint32_t offset = 0U;
    uint32_t begin = 0U;
    uint32_t block = 0U;

    if (delay.initialize(frames))
        return (0);
    while (offset < SAMPLES)
    {
        const ft_delay_mix mix = {gain(rng), gain(rng), feedback(rng)};
        const uint32_t length = std::min(SAMPLES - offset, 2U * size(rng));
        if (block == 11U)
        {
            if (delay.clear())
                return (0);
            begin = offset;
        }
        if (delay.set_mix(mix))
            return (0);
        std::vector<int16_t> output(length);
        uint32_t index = 0U;
        while (index < length)
        {
            input[offset + index] = static_cast<int16_t>(sample(rng));
            output[index] = input[offset + index];
            ++index;
        }
        if (delay.process(output.data(), length))
            return (0);
        index = 0U;
        while (index < length)
        {
            const uint32_t now = offset + index;
            const int64_t value = input[now];
            int64_t echo = 0;
            if (now - begin >= frames * 2U)
                echo = history[now - frames * 2U];
            history[now] = limit(value + echo * mix.feedback / 1000);
            const int16_t expected = limit((value * mix.dry + echo * mix.wet) / 1000);
            if (expected != output[index])
            {
                std::fprintf(stderr, "Delay %u, sample %u, expected %d, received %d\n",
                    frames, now, expected, output[index]);
                return (0);
            }
            ++index;
        }
        ++block;
        offset += length;
    }
    return (1);
}
}

int main()
{
    std::mt19937 rng(9143U);
    uint32_t length = 1U;

    while (length <= 256U)
    {
        if (!compare(rng, length))
            return (1);
        ++length;
    }
    std::puts("2097152 delay samples matched the complete timeline.");
    return (0);
}
