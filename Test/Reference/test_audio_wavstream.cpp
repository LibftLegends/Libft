#include "../../Modules/Audio/WavStream/wav_stream.hpp"
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <random>
#include <vector>

namespace
{
constexpr uint32_t FRAMES = 16387U;
constexpr uint32_t CAPACITY = 4099U;
constexpr const char *DIRECTORY = "libft-wavstream-fixture";
constexpr const char *PATH = "libft-wavstream-fixture/input.wav";

static void put(uint8_t *bytes, uint32_t value, uint32_t count)
{
    uint32_t index = 0U;

    while (index < count)
    {
        bytes[index++] = static_cast<uint8_t>(value & 255U);
        value >>= 8U;
    }
    return ;
}

static int32_t write_fixture(const std::vector<int16_t> &data, uint32_t channels)
{
    const uint32_t size = FRAMES * channels * 2U;
    std::vector<uint8_t> wav(44U + size);
    uint8_t *bytes = wav.data();

    std::memcpy(bytes, "RIFF", 4U);
    put(bytes + 4U, size + 36U, 4U);
    std::memcpy(bytes + 8U, "WAVEfmt ", 8U);
    put(bytes + 16U, 16U, 4U);
    put(bytes + 20U, 1U, 2U);
    put(bytes + 22U, channels, 2U);
    put(bytes + 24U, 48000U, 4U);
    put(bytes + 28U, 96000U * channels, 4U);
    put(bytes + 32U, channels * 2U, 2U);
    put(bytes + 34U, 16U, 2U);
    std::memcpy(bytes + 36U, "data", 4U);
    put(bytes + 40U, size, 4U);
    uint32_t index = 0U;
    while (index < data.size())
    {
        put(bytes + 44U + index * 2U, static_cast<uint16_t>(data[index]), 2U);
        ++index;
    }
    FILE *file = std::fopen(PATH, "wb");
    if (!file)
        return (0);
    const ft_size_t written = std::fwrite(bytes, 1U, wav.size(), file);
    return (std::fclose(file) == 0 && written == wav.size());
}

static int32_t compare(uint32_t channels)
{
    std::mt19937 rng(1103U + channels);
    std::uniform_int_distribution<int32_t> sample(INT16_MIN, INT16_MAX);
    std::uniform_int_distribution<uint32_t> seek(0U, FRAMES - 1U);
    std::uniform_int_distribution<uint32_t> length(1U, CAPACITY);
    std::vector<int16_t> data(FRAMES * channels);
    ft_wav_reader reader;
    ft_music_stream stream;
    uint32_t index = 0U;

    while (index < data.size())
        data[index++] = static_cast<int16_t>(sample(rng));
    if (!write_fixture(data, channels) || reader.initialize(PATH, 48000)
        || reader.source().frames != FRAMES || stream.initialize(reader.source(), CAPACITY))
        return (0);
    uint32_t trial = 0U;
    while (trial < 1000U)
    {
        const uint32_t first = seek(rng);
        const uint32_t count = length(rng);
        std::vector<int16_t> output(count * 2U);
        if (stream.seek(first) || stream.play() || stream.mix(output.data(), output.size()))
            return (0);
        index = 0U;
        while (index < count)
        {
            const uint32_t frame = first + index;
            int16_t left = 0;
            int16_t right = 0;
            if (frame < FRAMES)
            {
                left = data[frame * channels];
                right = data[frame * channels + channels - 1U];
            }
            if (output[2U * index] != left || output[2U * index + 1U] != right)
                return (0);
            ++index;
        }
        ++trial;
    }
    return (1);
}
}

int main()
{
    std::error_code error;
    if (!std::filesystem::create_directory(DIRECTORY, error))
        return (1);
    const int32_t result = compare(1U) && compare(2U);
    std::filesystem::remove(PATH, error);
    if (error || !std::filesystem::remove(DIRECTORY, error) || !result)
        return (1);
    std::puts("2000 mono and stereo WAV seeks matched original samples.");
    return (0);
}
