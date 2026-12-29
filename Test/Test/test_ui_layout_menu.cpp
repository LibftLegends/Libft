#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Font/font.hpp"
#include "../../Modules/UI/Layout/layout.hpp"
#include "../../Modules/Engine/Input/input.hpp"

FT_TEST(test_ui_layout_menu_visible_pixels_match_window_hits_across_resizes)
{
    const ft_render_surface surfaces[] = {
        {{17, 13}, {47, 31}, {71, 51}},
        {{13, 17}, {33, 54}, {66, 108}},
        {{17, 13}, {47, 31}, {71, 51}}
    };
    const ft_ui_stack style = {FT_UI_AUTO, {1, 1}, {7, 5}, 2};
    const uint32_t pixels[] = {0xFF112233U, 0xFF445566U};
    const ft_bitmap_glyph glyphs[] = {{'A', {0, 0, 1, 1}}, {'B', {1, 0, 1, 1}}};
    const ft_bitmap_font font = {{pixels, 2U, {2, 1}, 2U}, glyphs, 2U, 0, 0};
    const char labels[] = "AB";
    ft_renderer renderer;
    ft_ui_item buttons[2] = {};
    ft_size_t transition = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surfaces[0]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_measure(font, labels, 1U, 3, buttons[0].measured));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_measure(font, labels + 1, 1U, 3, buttons[1].measured));
    while (transition < sizeof(surfaces) / sizeof(surfaces[0]))
    {
        const ft_render_surface surface = surfaces[transition];
        const ft_render_size size = surface.framebuffer;
        const ft_render_size window = surface.window;
        ft_render_frame frame = {};

        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize(surface));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_stack({0, 0, surface.canvas.width,
            surface.canvas.height}, style, buttons, 2U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U, 3U));
        ft_size_t button = 0U;

        while (button < 2U)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill(buttons[button].bounds,
                static_cast<uint32_t>(button + 1U)));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_draw(renderer, font, labels + button,
                1U, 3, buttons[button].content_origin));
            ++button;
        }
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
        int32_t index = 0;
        ft_bool seen[2] = {};

        while (index < window.width * window.height)
        {
            const ft_render_point point = {index % window.width, index / window.width};
            const int32_t column = point.x * size.width / window.width;
            const int32_t row = point.y * size.height / window.height;
            const uint32_t color = frame.pixels[row * size.width + column];
            ft_size_t hit = 7U;
            const int32_t status = ui_layout_hit(renderer, point, buttons, 2U, hit);

            if (color == 0U)
                FT_ASSERT_EQ(FT_ERR_NOT_FOUND, status);
            else if (color == 3U)
                FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, status);
            else
            {
                FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
                FT_ASSERT(hit < 2U);
                FT_ASSERT(color == hit + 1U || color == pixels[hit]);
                if (color == pixels[hit])
                    seen[hit] = FT_TRUE;
            }
            ++index;
        }
        FT_ASSERT(seen[0] && seen[1]);
        ++transition;
    }
    return (1);
}

FT_TEST(test_ui_layout_menu_click_routes_only_the_selected_action)
{
    ft_renderer renderer;
    ft_input input;
    ft_ui_item buttons[2] = {};
    const ft_ui_stack style = {FT_UI_COLUMN, {}, {8, 3}, 2};
    const ft_input_control play = {FT_INPUT_MOUSE, 0U, 0U};
    const ft_input_control exit_button = {FT_INPUT_MOUSE, 0U, 1U};
    ft_size_t hit = 9U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{16, 10}, {160, 100}, {320, 200}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_stack({0, 0, 16, 10}, style, buttons, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(play, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(exit_button, 6U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ui_layout_hit(renderer, {80, 50}, buttons, 2U, hit));
    FT_ASSERT_EQ(9U, hit);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_layout_hit(renderer, {80, 75}, buttons, 2U, hit));
    FT_ASSERT_EQ(1U, hit);
    const ft_input_control selected = {FT_INPUT_MOUSE, 0U, static_cast<uint32_t>(hit)};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({selected, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({selected, FT_FALSE}));
    FT_ASSERT_EQ(64U, input.pending().pressed);
    FT_ASSERT_EQ(64U, input.pending().released);
    FT_ASSERT_EQ(0U, input.pending().held);
    return (1);
}
