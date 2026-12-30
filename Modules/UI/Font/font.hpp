#ifndef FT_UI_FONT_HPP
# define FT_UI_FONT_HPP

#include "../../Graphics/Render2D/render2d.hpp"

// Glyphs are sorted by Unicode scalar value and share one line height.
struct ft_bitmap_glyph
{
    uint32_t code_point;
    ft_render_rect source;
};

struct ft_bitmap_font
{
    ft_sprite_view atlas;
    const ft_bitmap_glyph *glyphs;
    ft_size_t count;
    int32_t spacing;
    int32_t line_gap;
};

int32_t ui_font_measure(const ft_bitmap_font &font, const char *text,
    ft_size_t length, int32_t scale, ft_render_size &output) noexcept;
int32_t ui_font_draw(ft_renderer &renderer, const ft_bitmap_font &font,
    const char *text, ft_size_t length, int32_t scale, ft_render_point origin) noexcept;
int32_t ui_font_draw_mask(ft_renderer &renderer, const ft_bitmap_font &font,
    const char *text, ft_size_t length, int32_t scale, ft_render_point origin,
    uint32_t ink) noexcept;

#endif
