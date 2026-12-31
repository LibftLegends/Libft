#ifndef FT_GRAPHICS_SPRITE_HPP
# define FT_GRAPHICS_SPRITE_HPP

#include "../Render2D/render2d.hpp"

struct ft_sprite_pose
{
    ft_render_rect source;
    ft_render_point pivot;
    double radians = 0.0;
    ft_bool flip_x = FT_FALSE;
    ft_bool flip_y = FT_FALSE;
};

struct ft_sprite_draw
{
    ft_sprite_instance sprite;
    int32_t layer;
};

int32_t sprite_bake(const ft_sprite_view &atlas, ft_sprite_pose pose,
    uint32_t *pixels, ft_size_t capacity, ft_sprite_view &image, ft_render_point &pivot) noexcept;
int32_t sprite_order(ft_sprite_draw *draws, ft_size_t count) noexcept;

#endif
