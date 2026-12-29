#include "test_ui_font_helpers.hpp"

FT_TEST(test_ui_font_rejects_missing_tables_and_bad_metrics)
{
    ft_bitmap_font font = TEST_FONT;
    ft_render_size size = {12, 14};

    font.glyphs = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(font, "A", 1U, 1, size));
    font = TEST_FONT;
    font.count = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(font, "A", 1U, 1, size));
    font.count = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_font_measure(font, "A", 1U, 1, size));
    font = TEST_FONT;
    font.spacing = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(font, "A", 1U, 1, size));
    font = TEST_FONT;
    font.line_gap = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(font, "A", 1U, 1, size));
    font = TEST_FONT;
    font.atlas.size.height = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(font, "A", 1U, 1, size));
    font = TEST_FONT;
    font.atlas.size.width = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(font, "A", 1U, 1, size));
    FT_ASSERT_EQ(12, size.width);
    FT_ASSERT_EQ(14, size.height);
    return (1);
}

FT_TEST(test_ui_font_rejects_duplicate_unsorted_and_non_scalar_glyphs)
{
    ft_bitmap_glyph glyphs[] = {FONT_GLYPHS[0], FONT_GLYPHS[1]};
    ft_bitmap_font font = {TEST_FONT.atlas, glyphs, 2U, 0, 0};
    ft_render_size size = {};
    const uint32_t invalid[] = {'A', '0', 0xD800U, 0xDFFFU, 0x110000U};
    ft_size_t index = 0U;

    while (index < sizeof(invalid) / sizeof(invalid[0]))
    {
        glyphs[1].code_point = invalid[index];
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(font, "A", 1U, 1, size));
        ++index;
    }
    glyphs[1].code_point = 0x10FFFFU;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_measure(font, "\xF4\x8F\xBF\xBF", 4U, 1, size));
    FT_ASSERT_EQ(1, size.width);
    return (1);
}

FT_TEST(test_ui_font_rejects_outside_or_inconsistent_glyph_rectangles)
{
    ft_bitmap_glyph glyphs[] = {FONT_GLYPHS[0], FONT_GLYPHS[1]};
    ft_bitmap_font font = {TEST_FONT.atlas, glyphs, 2U, 0, 0};
    ft_render_size size = {};
    const ft_render_rect outside[] = {{-1, 0, 1, 2}, {0, -1, 1, 2}, {4, 0, 1, 2},
        {0, 1, 1, 2}, {1, 0, INT32_MAX, 2}, {INT32_MAX, 0, 1, 2}};
    ft_size_t index = 0U;

    while (index < sizeof(outside) / sizeof(outside[0]))
    {
        glyphs[1].source = outside[index];
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_font_measure(font, "A", 1U, 1, size));
        ++index;
    }
    glyphs[1].source = {0, 0, 1, 1};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(font, "A", 1U, 1, size));
    glyphs[1].source = {0, 0, 0, 2};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(font, "A", 1U, 1, size));
    glyphs[1].source = {0, 0, 1, 0};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_font_measure(font, "A", 1U, 1, size));
    return (1);
}
