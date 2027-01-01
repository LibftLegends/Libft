#ifndef FT_AUDIO_ADAPTIVE_MUSIC_HPP
# define FT_AUDIO_ADAPTIVE_MUSIC_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_track_blend
{
    uint32_t mix;
    uint32_t target;
    uint32_t remaining;
    uint32_t start;
    uint32_t duration;
};

int32_t audio_transition(ft_track_blend &blend, uint32_t target, uint32_t frames) noexcept;
int32_t audio_blend(ft_track_blend &blend, const int16_t *first, const int16_t *second,
    int16_t *output, ft_size_t frames) noexcept;

#endif
