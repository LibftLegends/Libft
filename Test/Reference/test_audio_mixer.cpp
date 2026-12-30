#include "../../Modules/Audio/Mixer/mixer.hpp"
#include <cstdio>
#include <random>

struct test_voice
{
    int16_t samples[34];
    uint32_t length;
    uint32_t gain;
    ft_bool loop;
};

// Compute each sample directly from its absolute position, without cursors.
static int16_t expected(const test_voice *voices, uint32_t count, uint32_t position,
    uint32_t master)
{
    int64_t total = 0;
    uint32_t index = 0U;

    while (index < count)
    {
        const test_voice &voice = voices[index++];
        if (voice.loop || position < voice.length)
        {
            const int64_t value = voice.samples[position % voice.length];
            total += value * voice.gain * master;
        }
    }
    total /= 1000000;
    if (total < -32768)
        total = -32768;
    if (total > 32767)
        total = 32767;
    return (static_cast<int16_t>(total));
}

static uint32_t draw(std::mt19937_64 &random)
{
    return (static_cast<uint32_t>(random()));
}

static int32_t run_case(std::mt19937_64 &random, uint32_t count)
{
    ft_audio_mixer whole;
    ft_audio_mixer chunks;
    test_voice voices[FT_MIXER_VOICES] = {};
    int16_t first[256] = {};
    int16_t second[256] = {};
    const uint32_t master = draw(random) % 1001U;
    uint32_t index = 0U;
    uint32_t looping = 0U;

    if (whole.initialize() || chunks.initialize()
        || whole.set_master_gain(master) || chunks.set_master_gain(master))
        return (1);
    while (index < count)
    {
        test_voice &voice = voices[index];
        voice.length = 2U * (1U + draw(random) % 17U);
        voice.gain = draw(random) % 1001U;
        voice.loop = static_cast<ft_bool>(draw(random) % 2U);
        looping += voice.loop;
        uint32_t sample = 0U;
        while (sample < voice.length)
        {
            const int32_t value = static_cast<int32_t>(draw(random) % 65536U) - 32768;
            voice.samples[sample++] = static_cast<int16_t>(value);
        }
        ++index;
        if (whole.play(index, {voice.samples, voice.length}, voice.gain, voice.loop))
            return (1);
    }
    while (index > 0U)
    {
        const test_voice &voice = voices[index - 1U];
        if (chunks.play(index, {voice.samples, voice.length}, voice.gain, voice.loop))
            return (1);
        --index;
    }
    if (whole.mix(first, 256U))
        return (1);
    while (index < 256U)
    {
        uint32_t length = 2U * (1U + draw(random) % 13U);
        if (length > 256U - index)
            length = 256U - index;
        if (chunks.mix(second + index, length))
            return (1);
        index += length;
    }
    index = 0U;
    while (index < 256U)
    {
        if (first[index] != expected(voices, count, index, master) || first[index] != second[index])
            return (1);
        ++index;
    }
    if (whole.active_count() != looping || chunks.active_count() != looping)
        return (1);
    return (0);
}

int main()
{
    std::mt19937_64 random(84722U);
    uint32_t index = 0U;

    while (index < 1024U)
    {
        if (run_case(random, index % (FT_MIXER_VOICES + 1U)))
        {
            std::fprintf(stderr, "Mixer mismatch in case %u\n", index);
            return (1);
        }
        ++index;
    }
    std::puts("262144 samples matched across voice orders and buffer sizes.");
    return (0);
}
