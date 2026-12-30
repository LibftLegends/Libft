#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Theme/theme.hpp"

FT_TEST(test_ui_theme_pixels_ink)
{
    ft_renderer renderer;
    ft_ui_theme theme;
    ft_ui_button state;
    ft_render_frame frame = {};
    uint32_t pixel = 0xFF123456U;
    const ft_bitmap_glyph glyph = {'A', {0, 0, 1, 1}};
    ft_bitmap_font font = {{&pixel, 1U, {1, 1}, 1U}, &glyph, 1U, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{9, 9}, {9, 9}, {9, 9}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(12U));
    theme.ink = 0xFFEEDDCCU;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_theme_draw(renderer, theme, state, {0, 0, 9, 9}, font, "A", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(theme.ink, frame.pixels[40]);
    FT_ASSERT_EQ(theme.normal, frame.pixels[39]);
    FT_ASSERT_EQ(theme.outline, frame.pixels[0]);
    return (1);
}

FT_TEST(test_ui_theme_pixels_focus)
{
    ft_renderer renderer;
    ft_ui_theme theme;
    ft_ui_button state;
    ft_render_frame frame = {};
    uint32_t pixel = 0xFF123456U;
    const ft_bitmap_glyph glyph = {'A', {0, 0, 1, 1}};
    ft_bitmap_font font = {{&pixel, 1U, {1, 1}, 1U}, &glyph, 1U, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{9, 9}, {9, 9}, {9, 9}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(12U));
    state.focused = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_theme_draw(renderer, theme, state, {0, 0, 9, 9}, font, "A", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(theme.focus, frame.pixels[8]);
    return (1);
}

FT_TEST(test_ui_theme_pixels_invisible)
{
    ft_renderer renderer;
    ft_ui_theme theme;
    ft_ui_button state;
    ft_render_frame frame = {};
    uint32_t pixel = 0xFF123456U;
    const ft_bitmap_glyph glyph = {'A', {0, 0, 1, 1}};
    ft_bitmap_font font = {{&pixel, 1U, {1, 1}, 1U}, &glyph, 1U, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{9, 9}, {9, 9}, {9, 9}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(12U));
    theme.ink = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_theme_draw(renderer, theme, state, {0, 0, 9, 9}, font, "A", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(theme.normal, frame.pixels[40]);
    return (1);
}

FT_TEST(test_ui_theme_pixels_transparent)
{
    ft_renderer renderer;
    ft_ui_theme theme;
    ft_ui_button state;
    ft_render_frame frame = {};
    uint32_t pixel = 0xFF123456U;
    const ft_bitmap_glyph glyph = {'A', {0, 0, 1, 1}};
    ft_bitmap_font font = {{&pixel, 1U, {1, 1}, 1U}, &glyph, 1U, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{9, 9}, {9, 9}, {9, 9}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(12U));
    pixel = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_theme_draw(renderer, theme, state, {0, 0, 9, 9}, font, "A", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(theme.normal, frame.pixels[40]);
    return (1);
}

FT_TEST(test_ui_theme_pixels_alpha)
{
    ft_renderer renderer;
    ft_ui_theme theme;
    ft_ui_button state;
    ft_render_frame frame = {};
    uint32_t pixel = 0xFF123456U;
    const ft_bitmap_glyph glyph = {'A', {0, 0, 1, 1}};
    ft_bitmap_font font = {{&pixel, 1U, {1, 1}, 1U}, &glyph, 1U, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{9, 9}, {9, 9}, {9, 9}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(12U));
    pixel = 0x80000000U;
    theme.normal = 0xFF000000U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_theme_draw(renderer, theme, state, {0, 0, 9, 9}, font, "A", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(0xFF808080U, frame.pixels[40]);
    return (1);
}

FT_TEST(test_ui_theme_pixels_scale)
{
    ft_renderer renderer;
    ft_ui_theme theme;
    ft_ui_button state;
    ft_render_frame frame = {};
    uint32_t pixel = 0xFF123456U;
    const ft_bitmap_glyph glyph = {'A', {0, 0, 1, 1}};
    ft_bitmap_font font = {{&pixel, 1U, {1, 1}, 1U}, &glyph, 1U, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{9, 9}, {9, 9}, {9, 9}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(12U));
    theme.scale = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_theme_draw(renderer, theme, state, {0, 0, 9, 9}, font, "A", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(theme.ink, frame.pixels[30]);
    FT_ASSERT_EQ(theme.ink, frame.pixels[40]);
    FT_ASSERT_EQ(theme.normal, frame.pixels[41]);
    return (1);
}

FT_TEST(test_ui_theme_pixels_too_big)
{
    ft_renderer renderer;
    ft_ui_theme theme;
    ft_ui_button state;
    ft_render_frame frame = {};
    uint32_t pixel = 0xFF123456U;
    const ft_bitmap_glyph glyph = {'A', {0, 0, 1, 1}};
    ft_bitmap_font font = {{&pixel, 1U, {1, 1}, 1U}, &glyph, 1U, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{9, 9}, {9, 9}, {9, 9}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(12U));
    theme.scale = 4;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_theme_draw(renderer, theme, state, {0, 0, 9, 9}, font, "A", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(12U, frame.pixels[0]);
    FT_ASSERT_EQ(12U, frame.pixels[40]);
    return (1);
}

FT_TEST(test_ui_theme_pixels_bad_atlas)
{
    ft_renderer renderer;
    ft_ui_theme theme;
    ft_ui_button state;
    ft_render_frame frame = {};
    uint32_t pixel = 0xFF123456U;
    const ft_bitmap_glyph glyph = {'A', {0, 0, 1, 1}};
    ft_bitmap_font font = {{&pixel, 1U, {1, 1}, 1U}, &glyph, 1U, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{9, 9}, {9, 9}, {9, 9}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(12U));
    font.atlas.pixels = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_theme_draw(renderer, theme, state, {0, 0, 9, 9}, font, "A", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(12U, frame.pixels[0]);
    return (1);
}

FT_TEST(test_ui_theme_pixels_borderless)
{
    ft_renderer renderer;
    ft_ui_theme theme;
    ft_ui_button state;
    ft_render_frame frame = {};
    uint32_t pixel = 0xFF123456U;
    const ft_bitmap_glyph glyph = {'A', {0, 0, 1, 1}};
    ft_bitmap_font font = {{&pixel, 1U, {1, 1}, 1U}, &glyph, 1U, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{9, 9}, {9, 9}, {9, 9}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(12U));
    theme.border = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_theme_draw(renderer, theme, state, {0, 0, 9, 9}, font, "A", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(theme.normal, frame.pixels[0]);
    return (1);
}
