#ifndef FT_UI_THEME_HPP
# define FT_UI_THEME_HPP

#include "../Widget/widget.hpp"
#include "../Font/font.hpp"

struct ft_ui_theme
{
    uint32_t normal = 0xFF202438U;
    uint32_t hover = 0xFF363D60U;
    uint32_t pressed = 0xFF544E9AU;
    uint32_t disabled = 0xFF343434U;
    uint32_t outline = 0xFF73789CU;
    uint32_t focus = 0xFFFFCE5CU;
    uint32_t ink = 0xFFFFFFFFU;
    int32_t border = 1;
    int32_t scale = 1;
    ft_render_size padding = {2, 1};
};

struct ft_ui_paint
{
    uint32_t background;
    uint32_t outline;
    ft_render_rect content;
};

int32_t ui_theme_resolve(const ft_ui_theme &theme, const ft_ui_button &state,
    ft_render_rect bounds, ft_ui_paint &paint) noexcept;
int32_t ui_theme_draw(ft_renderer &renderer, const ft_ui_theme &theme,
    const ft_ui_button &state, ft_render_rect bounds, const ft_bitmap_font &font,
    const char *label, ft_size_t length) noexcept;

#endif
