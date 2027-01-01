#ifndef FT_GRAPHICS_DEBUG_DRAW_HPP
# define FT_GRAPHICS_DEBUG_DRAW_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Graphics/Renderer/renderer.hpp"

struct ft_debug_line
{
    ft_render_point from;
    ft_render_point to;
    uint32_t color;
};

struct ft_debug_lines
{
    ft_debug_line *lines;
    ft_size_t count;
    ft_size_t capacity;
};

int32_t debug_path(ft_debug_lines &batch, const ft_render_point *points,
    ft_size_t count, uint32_t color) noexcept;
int32_t debug_bounds(ft_debug_lines &batch, ft_render_rect box, uint32_t color) noexcept;

#endif
