#ifndef TEST_AUDIO_MUSIC_FIXTURE_HPP
#define TEST_AUDIO_MUSIC_FIXTURE_HPP

#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Audio/Music/music.hpp"

namespace
{
struct music_probe
{
    uint64_t length = 4U;
    uint32_t calls = 0U;
    uint32_t fail_at = 0U;
    uint64_t last = 0U;
};

static int32_t read_frames(void *context, uint64_t first, int16_t *output,
    ft_size_t frames) noexcept
{
    music_probe &probe = *static_cast<music_probe *>(context);
    ++probe.calls;
    probe.last = first;
    if (!frames || first >= probe.length || frames > probe.length - first)
        return (FT_ERR_OUT_OF_RANGE);
    if (probe.calls == probe.fail_at)
    {
        output[0] = INT16_MAX;
        return (FT_ERR_IO);
    }
    ft_size_t index = 0U;
    while (index < frames)
    {
        const int32_t value = static_cast<int32_t>((first + index) % 100U + 1U) * 100;
        output[2U * index] = static_cast<int16_t>(value);
        output[2U * index + 1U] = static_cast<int16_t>(-value);
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

static ft_music_source track(music_probe &probe)
{
    return (ft_music_source{read_frames, &probe, probe.length});
}
}

#endif
