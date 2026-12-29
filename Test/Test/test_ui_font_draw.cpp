#include "test_ui_font_helpers.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"

FT_TEST(test_ui_font_draw_multiline_pixels_and_borrowed_storage)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    const char text[] = "A\xC3\xA9\n\xF0\x9F\x8C\x9F";
    const uint32_t expected[] = {
        0U, FONT_RED, 0U, 0U, FONT_GREEN, 0U,
        0U, FONT_RED, FONT_RED, 0U, FONT_GREEN, 0U,
        0U, 0U, 0U, 0U, 0U, 0U,
        0U, FONT_BLUE, 0U, 0U, 0U, 0U,
        0U, 0U, 0U, 0U, 0U, 0U
    };

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(FONT_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = ui_font_draw(renderer, TEST_FONT, text, sizeof(text) - 1U, 1, {1, 0});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    ft_size_t index = 0U;

    while (index < sizeof(expected) / sizeof(expected[0]))
    {
        FT_ASSERT_EQ(expected[index], frame.pixels[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_ui_font_draw_clipped_scaled_glyphs_and_frame_cancellation)
{
    ft_renderer renderer;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(FONT_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_draw(renderer, TEST_FONT, "AA", 2U, 2, {-1, -1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(FONT_RED, frame.pixels[0]);
    FT_ASSERT_EQ(9U, frame.pixels[1]);
    FT_ASSERT_EQ(FONT_RED, frame.pixels[5]);
    FT_ASSERT_EQ(FONT_RED, frame.pixels[8]);
    FT_ASSERT_EQ(9U, frame.pixels[9]);
    FT_ASSERT_EQ(9U, frame.pixels[18]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_draw(renderer, TEST_FONT, "A", 1U, 1, {1, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.cancel());
    FT_ASSERT_EQ(9U, frame.pixels[1]);
    return (1);
}

FT_TEST(test_ui_font_draw_rejects_late_failure_without_partial_pixels)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    ft_bitmap_font font = TEST_FONT;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(FONT_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, ui_font_draw(renderer, font, nullptr, 0U, 1, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(37U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ui_font_draw(renderer, font, "A\nB", 3U, 1, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_draw(renderer, font, "A\xFF", 2U, 1, {}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_font_draw(renderer, font, "A\xC3", 2U, 1, {}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_font_draw(renderer, font, "A", 1U, 1, {INT32_MAX, 0}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_font_draw(renderer, font, "A", 1U, 1, {0, INT32_MAX}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_draw(renderer, font, "A", 1U, 1,
        {INT32_MAX - 1, INT32_MIN}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_draw(renderer, font, nullptr, 0U, 1, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_draw(renderer, font, "\n", 1U, 1, {}));
    font.atlas.count = 8U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_font_draw(renderer, font, "A", 1U, 1, {}));
    font.atlas.pixels = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_draw(renderer, font, "A", 1U, 1, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    ft_size_t index = 0U;

    while (index < 30U)
    {
        FT_ASSERT_EQ(37U, frame.pixels[index]);
        ++index;
    }
    return (1);
}
