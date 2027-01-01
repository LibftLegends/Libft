#ifndef FT_AUDIO_SURFACE_HPP
# define FT_AUDIO_SURFACE_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_surface_cue
{
    uint32_t material;
    uint32_t event;
    uint64_t sound;
};

int32_t audio_surface(const ft_surface_cue *cues, ft_size_t count,
    uint32_t material, uint32_t event, uint32_t variant, uint64_t &sound) noexcept;

#endif
