#ifndef FT_UI_LAYOUT_HPP
# define FT_UI_LAYOUT_HPP

#include "../../Graphics/Renderer/renderer.hpp"

enum ft_ui_direction : uint8_t
{
    FT_UI_AUTO,
    FT_UI_ROW,
    FT_UI_COLUMN
};

struct ft_ui_stack
{
    ft_ui_direction direction;
    ft_render_size padding;
    ft_render_size minimum;
    int32_t gap;
};

struct ft_ui_item
{
    ft_render_size measured;
    ft_render_rect bounds;
    ft_render_point content_origin;
};

int32_t ui_layout_stack(ft_render_rect region, ft_ui_stack style,
    ft_ui_item *items, ft_size_t count) noexcept;
ft_bool ui_layout_contains(ft_render_rect bounds, ft_render_point point) noexcept;
int32_t ui_layout_hit(const ft_renderer &renderer, ft_render_point window_point,
    const ft_ui_item *items, ft_size_t count, ft_size_t &index) noexcept;

#endif
