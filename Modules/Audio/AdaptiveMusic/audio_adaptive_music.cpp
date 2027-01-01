#include "adaptive_music.hpp"

int32_t audio_transition(ft_track_blend &blend, uint32_t target, uint32_t frames) noexcept
{
    if (target > 65536 || blend.mix > 65536)
        return (FT_ERR_INVALID_ARGUMENT);
    if (!frames)
        blend.mix = target;
    blend.start = blend.mix;
    blend.duration = frames;
    blend.target = target;
    blend.remaining = frames;
    return (FT_ERR_SUCCESS);
}

int32_t audio_blend(ft_track_blend &blend, const int16_t *first, const int16_t *second,
    int16_t *output, ft_size_t frames) noexcept
{
    if (!first || !second || !output || frames > PTRDIFF_MAX / 4
        || blend.mix > 65536 || blend.target > 65536 || blend.start > 65536
        || blend.remaining > blend.duration)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    while (index < frames)
    {
        if (blend.remaining)
        {
            blend.remaining--;
            uint64_t value = static_cast<uint64_t>(blend.start) * blend.remaining
                + static_cast<uint64_t>(blend.target) * (blend.duration - blend.remaining);
            blend.mix = static_cast<uint32_t>(value / blend.duration);
        }
        uint32_t channel = 0;
        while (channel < 2)
        {
            ft_size_t sample = 2 * index + channel++;
            int64_t weighted = static_cast<int64_t>(first[sample]) * (65536 - blend.mix)
                + static_cast<int64_t>(second[sample]) * blend.mix;
            output[sample] = static_cast<int16_t>(weighted / 65536);
        }
        index++;
    }
    return (FT_ERR_SUCCESS);
}
