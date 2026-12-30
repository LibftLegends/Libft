#include "../../Modules/Engine/Input/input.hpp"
#include "../../Modules/Physics/Character/character.hpp"
#include "../../Examples/beacon_vault/menu.hpp"
#include <cstdio>

int main()
{
    vault room;
    vault_menu menu;
    ft_input input;
    ft_ui_accessibility settings;
    ft_bool quit = FT_FALSE;
    const char *path = "menu-test.sav";
    const ft_input_control down = {FT_INPUT_CONTROLLER, 1U, 65U};
    const ft_input_control enter = {FT_INPUT_KEYBOARD, 1U, 73U};

    settings.next = 16U;
    if (vault_initialize(room) != FT_ERR_SUCCESS
        || vault_restore(room, 775, -475, 2U) != FT_ERR_SUCCESS
        || input.initialize() != FT_ERR_SUCCESS || input.bind(down, 4U) != FT_ERR_SUCCESS
        || input.bind(enter, 2U) != FT_ERR_SUCCESS || input.feed({down, FT_TRUE}) != FT_ERR_SUCCESS
        || input.feed({enter, FT_TRUE}) != FT_ERR_SUCCESS)
        return (1);
    if (vault_navigate(room, menu, path, settings, input.pending().pressed, quit) != FT_ERR_SUCCESS
        || !menu.open || menu.selection != 1U || quit)
        return (2);
    menu.selection = 3U;
    if (vault_navigate(room, menu, path, {}, FT_UI_ACCEPT, quit) != FT_ERR_SUCCESS
        || menu.open || room.horizontal != 0 || quit)
        return (3);
    menu.open = FT_TRUE;
    if (vault_navigate(room, menu, path, {}, FT_UI_PREVIOUS | FT_UI_ACCEPT, quit) != FT_ERR_SUCCESS
        || menu.open || room.horizontal != 775 || room.depth != -475 || quit)
        return (4);
    menu = {};
    if (vault_navigate(room, menu, path, {}, FT_UI_PREVIOUS | FT_UI_ACCEPT, quit) != FT_ERR_SUCCESS
        || !quit || menu.selection != 4U)
        return (5);
    if (vault_navigate(room, menu, path, {}, FT_UI_BACK | FT_UI_ACCEPT, quit) != FT_ERR_SUCCESS
        || menu.open || quit)
        return (6);
    menu = {};
    settings.accept = settings.next;
    if (vault_navigate(room, menu, path, settings, 16U, quit) != FT_ERR_INVALID_ARGUMENT
        || !menu.open || menu.selection != 0U || quit)
        return (7);
    if (vault_navigate(room, menu, path, {}, FT_UI_ACCEPT, quit) != FT_ERR_SUCCESS
        || menu.open || quit)
        return (8);
    ft_renderer renderer;
    ft_render_frame frame = {};

    menu = {};
    if (renderer.initialize({CANVAS, CANVAS, CANVAS}) != FT_ERR_SUCCESS)
        return (9);
    uint32_t row = 0U;
    while (row < 5U)
    {
        if (menu.selection != row || vault_draw(room, renderer, menu) != FT_ERR_SUCCESS
            || renderer.capture(frame) != FT_ERR_SUCCESS
            || frame.pixels[320U * (49U + 18U * row) + 104U] != 0xFF544E9AU
            || vault_navigate(room, menu, path, {}, FT_UI_NEXT, quit) != FT_ERR_SUCCESS)
            return (10);
        ++row;
    }
    settings = {};
    settings.high_contrast = FT_TRUE;
    settings.text_scale = 2;
    ft_ui_theme theme;
    ft_ui_button button;
    button.focused = FT_TRUE;
    uint32_t pixel = 0xFFFFFFFFU;
    const ft_bitmap_glyph glyph = {'A', {0, 0, 1, 1}};
    const ft_bitmap_font font = {{&pixel, 1U, {1, 1}, 1U}, &glyph, 1U, 0, 0};

    if (menu.selection != 0U || ui_accessible_theme(settings, {}, theme) != FT_ERR_SUCCESS
        || renderer.begin(0U) != FT_ERR_SUCCESS
        || ui_theme_draw(renderer, theme, button, {0, 0, 12, 12}, font, "A", 1U) != FT_ERR_SUCCESS
        || renderer.finish() != FT_ERR_SUCCESS || renderer.capture(frame) != FT_ERR_SUCCESS
        || frame.pixels[0] != 0xFFFFFF00U || frame.pixels[320 * 5 + 5] != 0xFFFFFFFFU
        || frame.pixels[320 * 6 + 6] != 0xFFFFFFFFU || frame.pixels[320 * 6 + 7] != 0xFF000000U)
        return (11);
    std::puts("Vault menu passed.");
    return (0);
}
