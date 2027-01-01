#ifndef FT_GRAPHICS_LIGHTING2D_HPP
# define FT_GRAPHICS_LIGHTING2D_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Graphics/Renderer/renderer.hpp"

struct ft_point_light
{
    ft_render_point position;
    uint32_t radius;
    uint8_t strength;
};

int32_t light_sample(ft_render_point point, uint8_t ambient,
    const ft_point_light *lights, ft_size_t count, const ft_render_rect *walls,
    ft_size_t wall_count, uint8_t &brightness) noexcept;

#endif
