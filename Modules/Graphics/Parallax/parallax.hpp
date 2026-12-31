#ifndef FT_GRAPHICS_PARALLAX_HPP
# define FT_GRAPHICS_PARALLAX_HPP

#include "../Render2D/render2d.hpp"

struct ft_parallax_layer
{
    ft_render_rect source;
    double factor_x;
    double factor_y;
    ft_render_point origin = {};
};

int32_t parallax_build(ft_render_rect camera, const ft_parallax_layer *layers,
    ft_size_t count, ft_sprite_instance *sprites, ft_size_t capacity, ft_size_t &written) noexcept;

#endif
