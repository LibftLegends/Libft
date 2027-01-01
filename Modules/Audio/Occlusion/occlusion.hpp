#ifndef FT_AUDIO_OCCLUSION_HPP
# define FT_AUDIO_OCCLUSION_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_sound_wall
{
    int32_t x1;
    int32_t y1;
    int32_t x2;
    int32_t y2;
    uint32_t transmission;
};

int32_t audio_occlusion(int32_t x, int32_t y, int32_t listener_x, int32_t listener_y,
    const ft_sound_wall *walls, ft_size_t count, uint32_t &gain) noexcept;

#endif
