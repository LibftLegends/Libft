#ifndef FT_GRAPHICS_LIGHTING_HPP
# define FT_GRAPHICS_LIGHTING_HPP

#include "../Camera/camera.hpp"

struct ft_directional_light
{
    ft_render_position toward_light;
    uint32_t rgb = 0xffffffU;
    double intensity = 1.0;
};

int32_t lighting_diffuse(uint32_t color, ft_render_position normal, uint32_t ambient,
    const ft_directional_light *lights, ft_size_t count, uint32_t &output) noexcept;

#endif
