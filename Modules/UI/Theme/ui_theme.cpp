#include "theme.hpp"

int32_t ui_theme_resolve(const ft_ui_theme &theme, const ft_ui_button &state,
    ft_render_rect bounds, ft_ui_paint &paint) noexcept
{
    if (theme.border < 0 || theme.padding.width < 0 || theme.padding.height < 0
        || theme.scale <= 0 || bounds.width <= 0 || bounds.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    const int64_t x = static_cast<int64_t>(theme.border) + theme.padding.width;
    const int64_t y = static_cast<int64_t>(theme.border) + theme.padding.height;
    if (bounds.width <= 2 * x || bounds.height <= 2 * y
        || static_cast<int64_t>(bounds.x) + bounds.width - 1 > INT32_MAX
        || static_cast<int64_t>(bounds.y) + bounds.height - 1 > INT32_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    paint.content = {static_cast<int32_t>(bounds.x + x), static_cast<int32_t>(bounds.y + y),
        static_cast<int32_t>(bounds.width - 2 * x), static_cast<int32_t>(bounds.height - 2 * y)};
    paint.background = theme.normal;
    paint.outline = theme.outline;
    if (!state.enabled)
        paint.background = theme.disabled;
    else
    {
        if (state.focused)
            paint.outline = theme.focus;
        if (state.hovered)
            paint.background = theme.hover;
        if (state.captured && state.hovered)
            paint.background = theme.pressed;
    }
    return (FT_ERR_SUCCESS);
}

int32_t ui_theme_draw(ft_renderer &renderer, const ft_ui_theme &theme,
    const ft_ui_button &state, ft_render_rect bounds, const ft_bitmap_font &font,
    const char *label, ft_size_t length) noexcept
{
    ft_ui_paint paint = {};
    int32_t status = ui_theme_resolve(theme, state, bounds, paint);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_render_size size = {};
    status = ui_font_measure(font, label, length, theme.scale, size);
    if (status != FT_ERR_SUCCESS)
        return (status);
    const ft_render_rect area = paint.content;
    if (size.width > area.width || size.height > area.height)
        return (FT_ERR_OUT_OF_RANGE);
    status = render2d_sprite(renderer, font.atlas, {0, 0, 1, 1}, {});
    if (status != FT_ERR_SUCCESS)
        return (status);
    const int32_t border = theme.border;
    if (border)
        status = renderer.fill(bounds, paint.outline);
    if (status == FT_ERR_SUCCESS)
        status = renderer.fill({bounds.x + border, bounds.y + border,
            bounds.width - 2 * border, bounds.height - 2 * border}, paint.background);
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (ui_font_draw_mask(renderer, font, label, length, theme.scale,
        {area.x + (area.width - size.width) / 2, area.y + (area.height - size.height) / 2},
        theme.ink));
}
