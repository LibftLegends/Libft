#include "../../Modules/UI/Font/font.hpp"
#include <cstdio>

static constexpr uint32_t INK = 0xFFEAC124U;
static constexpr uint32_t ACCENT = 0xFF00FAFEU;
static constexpr uint32_t ATLAS[] = {INK, 0U, ACCENT, INK, INK, ACCENT};
static constexpr ft_bitmap_glyph GLYPHS[] = {{'A', {0, 0, 2, 2}}, {0x3A9U, {2, 0, 1, 2}}};
static constexpr ft_bitmap_font FONT = {{ATLAS, 6U, {3, 2}, 3U}, GLYPHS, 2U, 1, 1};
static constexpr char LABEL[] = "A\xCE\xA9\n\xCE\xA9" "A";

static uint32_t expected_cell(ft_render_point point, int32_t scale)
{
    // Independent hand-painted grid for the two lines.
    constexpr uint32_t GRID[] = {
        INK, 0U, 0U, ACCENT,
        INK, INK, 0U, ACCENT,
        0U, 0U, 0U, 0U,
        ACCENT, 0U, INK, 0U,
        ACCENT, 0U, INK, INK
    };
    const int32_t left = (17 - 4 * scale) / 2;
    const int32_t top = (13 - 5 * scale) / 2;

    if (point.x < left || point.y < top || point.x >= left + 4 * scale
        || point.y >= top + 5 * scale)
        return (0U);
    return (GRID[((point.y - top) / scale) * 4 + (point.x - left) / scale]);
}

static int32_t check_frame(ft_renderer &renderer, ft_render_size size, int32_t scale)
{
    ft_render_size bounds = {};
    ft_render_frame frame = {};

    if (ui_font_measure(FONT, LABEL, sizeof(LABEL) - 1U, scale, bounds) != FT_ERR_SUCCESS
        || bounds.width != 4 * scale || bounds.height != 5 * scale)
        return (1);
    const ft_render_point origin = {(17 - bounds.width) / 2, (13 - bounds.height) / 2};

    if (renderer.begin(0U, 1U) != FT_ERR_SUCCESS
        || ui_font_draw(renderer, FONT, LABEL, sizeof(LABEL) - 1U, scale, origin) != FT_ERR_SUCCESS
        || renderer.finish() != FT_ERR_SUCCESS || renderer.capture(frame) != FT_ERR_SUCCESS)
        return (1);
    int32_t index = 0;

    while (index < size.width * size.height)
    {
        const ft_render_point pixel = {index % size.width, index / size.width};
        ft_render_point point = {};
        const int32_t status = renderer.window_to_canvas(pixel, point);
        uint32_t expected = 1U;

        if (status == FT_ERR_SUCCESS)
            expected = expected_cell(point, scale);
        else if (status != FT_ERR_OUT_OF_RANGE)
            return (1);
        if (frame.pixels[index] != expected)
        {
            std::fprintf(stderr, "Size %dx%d scale %d pixel (%d,%d) differs\n",
                size.width, size.height, scale, pixel.x, pixel.y);
            return (1);
        }
        ++index;
    }
    return (0);
}

int main()
{
    ft_renderer renderer;

    if (renderer.initialize({{17, 13}, {}, {}}) != FT_ERR_SUCCESS)
        return (1);
    int32_t width = 1;

    while (width <= 32)
    {
        int32_t height = 1;

        while (height <= 32)
        {
            const ft_render_size size = {width, height};

            if (renderer.resize({{17, 13}, size, size}) != FT_ERR_SUCCESS)
                return (1);
            int32_t scale = 1;

            while (scale <= 4)
            {
                if (check_frame(renderer, size, scale) != 0)
                    return (1);
                ++scale;
            }
            ++height;
        }
        ++width;
    }
    return (0);
}
