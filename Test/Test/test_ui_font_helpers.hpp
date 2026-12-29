#ifndef TEST_UI_FONT_HELPERS_HPP
# define TEST_UI_FONT_HELPERS_HPP

#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Font/font.hpp"

constexpr uint32_t FONT_RED = 0xFFFF0000U;
constexpr uint32_t FONT_GREEN = 0xFF00FF00U;
constexpr uint32_t FONT_BLUE = 0xFF0000FFU;
constexpr uint32_t FONT_PIXELS[] = {
    FONT_RED, 0U, FONT_GREEN, FONT_BLUE, 0U,
    FONT_RED, FONT_RED, FONT_GREEN, 0U
};
constexpr ft_bitmap_glyph FONT_GLYPHS[] = {
    {'A', {0, 0, 2, 2}}, {0xE9U, {2, 0, 1, 2}}, {0x1F31FU, {3, 0, 1, 2}}
};
constexpr ft_bitmap_font TEST_FONT = {{FONT_PIXELS, 9U, {4, 2}, 5U}, FONT_GLYPHS, 3U, 1, 1};
constexpr ft_render_surface FONT_SURFACE = {{6, 5}, {6, 5}, {6, 5}};

#endif
