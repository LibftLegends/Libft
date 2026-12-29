#include "menu.hpp"

int32_t draw_menu(ft_renderer &renderer) noexcept
{
    const ft_render_rect shapes[] = {
        {64, 40, 192, 106}, {64, 36, 192, 106}, {64, 36, 192, 2},
        {149, 49, 22, 16}, {153, 45, 14, 24}, {157, 53, 6, 8},
        {100, 82, 120, 22}, MENU_BUTTON, {100, 110, 120, 14},
        {157, 85, 3, 10}, {160, 87, 3, 6}, {163, 89, 3, 2}
    };
    const uint32_t colors[] = {
        0xFF080B18U, 0xFF242A48U, 0xFF485880U,
        0xFFFFC969U, 0xFFFFC969U, 0xFF242A48U,
        0xFF318573U, MENU_ACCENT, 0xFF37415EU,
        0xFF113740U, 0xFF113740U, 0xFF113740U
    };
    int32_t status = renderer.begin(0xFF141931U, 0xFF080B18U);

    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_size_t index = 0U;

    while (index < sizeof(shapes) / sizeof(shapes[0]))
    {
        status = renderer.fill(shapes[index], colors[index]);
        if (status != FT_ERR_SUCCESS)
        {
            (void)renderer.cancel();
            return (status);
        }
        ++index;
    }
    return (renderer.finish());
}

ft_bool hit_menu(ft_renderer &renderer, ft_render_point window_point) noexcept
{
    ft_render_point point = {};

    if (renderer.window_to_canvas(window_point, point) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    return (point.x >= MENU_BUTTON.x && point.x < MENU_BUTTON.x + MENU_BUTTON.width
        && point.y >= MENU_BUTTON.y && point.y < MENU_BUTTON.y + MENU_BUTTON.height);
}
