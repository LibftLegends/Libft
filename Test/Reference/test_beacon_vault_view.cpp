#include "../../Examples/beacon_vault/view.hpp"
#include <cstdio>

int main()
{
    vault room;
    ft_renderer renderer;
    vault_menu menu;
    ft_render_frame frame = {};

    if (vault_initialize(room) != FT_ERR_SUCCESS
        || renderer.initialize({CANVAS, CANVAS, CANVAS}) != FT_ERR_SUCCESS)
        return (1);
    while (menu.selection < 5U)
    {
        if (vault_draw(room, renderer, menu) != FT_ERR_SUCCESS
            || renderer.capture(frame) != FT_ERR_SUCCESS
            || frame.pixels[320 * (49 + menu.selection * 18) + 104] != 0xFF544E9AU)
            return (2);
        ++menu.selection;
    }
    menu.open = FT_FALSE;
    uint32_t keys = 0U;

    while (keys <= 3U)
    {
        if (vault_restore(room, 0, -425, keys) != FT_ERR_SUCCESS
            || vault_draw(room, renderer, menu) != FT_ERR_SUCCESS
            || renderer.capture(frame) != FT_ERR_SUCCESS
            || frame.pixels[320 * 90 + 160] != 0xFF8986C8U
            || (frame.pixels[320 * 8 + 12] == 0xFFFFC569U) != ((keys & 1U) != 0U)
            || (frame.pixels[320 * 8 + 26] == 0xFF66F0D4U) != ((keys & 2U) != 0U))
            return (3);
        ++keys;
    }
    std::puts("Menu, wall visibility and key indicators passed.");
    return (0);
}
