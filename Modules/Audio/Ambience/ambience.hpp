#ifndef FT_AUDIO_AMBIENCE_HPP
# define FT_AUDIO_AMBIENCE_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_ambient_layer
{
    uint64_t required;
    uint64_t excluded;
    uint32_t volume;
    uint32_t current;
    uint32_t fade;
};

int32_t audio_ambience(ft_ambient_layer *layers, ft_size_t count,
    uint64_t environment, uint32_t ticks) noexcept;

#endif
