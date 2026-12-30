#include "../../Modules/Audio/Sound/sound.hpp"
#include <cstdio>
#include <random>

// Keep private sample copies as an independent model of retained looping voices.
struct voice_copy
{
    int16_t samples[32];
    uint32_t length;
    uint32_t cursor;
};

int main()
{
    ft_audio_mixer mixer;
    ft_sound asset;
    voice_copy voices[FT_MIXER_VOICES] = {};
    std::mt19937_64 random(71023U);
    uint32_t iteration = 0U;

    if (mixer.initialize() || asset.initialize(48000))
        return (1);
    while (iteration < 10000U)
    {
        const uint32_t slot = static_cast<uint32_t>(random() % FT_MIXER_VOICES);
        const uint32_t id = slot + 1U;
        voice_copy &voice = voices[slot];

        if (voice.length && mixer.stop(id))
            return (2);
        voice.length = 2U + 2U * static_cast<uint32_t>(random() % 16U);
        voice.cursor = 0U;
        uint32_t index = 0U;
        while (index < voice.length)
        {
            const int32_t value = static_cast<int32_t>(random() % 2001U) - 1000;
            voice.samples[index++] = static_cast<int16_t>(value);
        }
        if (asset.assign({voice.samples, voice.length})
            || asset.play(mixer, id, 1000U, FT_TRUE))
            return (3);
        if (iteration % 3U == 0U && asset.unload())
            return (4);
        int16_t actual[32] = {};
        if (mixer.mix(actual, 32U))
            return (5);
        index = 0U;
        while (index < 32U)
        {
            int32_t expected = 0;
            uint32_t current = 0U;

            while (current < FT_MIXER_VOICES)
            {
                voice_copy &copy = voices[current++];
                if (!copy.length)
                    continue;
                expected += copy.samples[copy.cursor];
                copy.cursor = (copy.cursor + 1U) % copy.length;
            }
            if (actual[index] != expected)
            {
                std::fprintf(stderr, "Replacement %u sample %u failed\n", iteration, index);
                return (6);
            }
            ++index;
        }
        ++iteration;
    }
    if (asset.destroy() || mixer.stop_all() || mixer.active_count())
        return (7);
    std::puts("10000 replacements and 320000 mixed samples verified.");
    return (0);
}
