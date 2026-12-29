#include "test_ui_font_helpers.hpp"

FT_TEST(test_ui_font_measure_utf8_multiline_spacing_and_scale)
{
    const char text[] = "A\xC3\xA9\n\xF0\x9F\x8C\x9F";
    ft_render_size size = {};
    ft_bitmap_font font = TEST_FONT;

    font.atlas.pixels = nullptr;
    font.atlas.count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_measure(font, text, sizeof(text) - 1U, 3, size));
    FT_ASSERT_EQ(12, size.width);
    FT_ASSERT_EQ(15, size.height);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_measure(font, text, 1U, 1, size));
    FT_ASSERT_EQ(2, size.width);
    FT_ASSERT_EQ(2, size.height);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_measure(font, "\nA\n\n", 4U, 1, size));
    FT_ASSERT_EQ(2, size.width);
    FT_ASSERT_EQ(11, size.height);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_measure(font, nullptr, 0U, 1, size));
    FT_ASSERT_EQ(0, size.width);
    FT_ASSERT_EQ(0, size.height);
    return (1);
}

FT_TEST(test_ui_font_measure_bad_utf8_missing_glyph_and_invalid_arguments)
{
    ft_render_size size = {51, 52};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(TEST_FONT, nullptr, 1U, 1, size));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(TEST_FONT, "A", 1U, 0, size));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(TEST_FONT, "A", 1U, -1, size));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_font_measure(TEST_FONT, "A", UINT64_MAX, 1, size));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(TEST_FONT, "A\xC0\x80", 3U, 1, size));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_font_measure(TEST_FONT, "A\xC3", 2U, 1, size));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ui_font_measure(TEST_FONT, "AB", 2U, 1, size));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ui_font_measure(TEST_FONT, "A\0A", 3U, 1, size));
    FT_ASSERT_EQ(51, size.width);
    FT_ASSERT_EQ(52, size.height);
    return (1);
}

FT_TEST(test_ui_font_measure_exact_limits_and_overflow)
{
    const ft_bitmap_glyph glyph = {'A', {0, 0, 1, 1}};
    ft_bitmap_font font = {TEST_FONT.atlas, &glyph, 1U, 0, 0};
    ft_render_size size = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_measure(font, "A", 1U, INT32_MAX, size));
    FT_ASSERT_EQ(INT32_MAX, size.width);
    FT_ASSERT_EQ(INT32_MAX, size.height);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_font_measure(font, "AA", 2U, INT32_MAX, size));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_font_measure(font, "\n", 1U, INT32_MAX, size));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_font_measure(TEST_FONT, "A", 1U, INT32_MAX, size));
    font.spacing = INT32_MAX;
    font.line_gap = INT32_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_font_measure(font, "AA", 2U, 1, size));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_font_measure(font, "A\n", 2U, 1, size));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_measure(font, "A", 1U, 1, size));
    FT_ASSERT_EQ(1, size.width);
    FT_ASSERT_EQ(1, size.height);
    return (1);
}
