#include "../../Modules/UI/Font/font.hpp"

static constexpr char MASK[] =
    ".#. #.. ##. #.#"
    "#.# #.. #.# #.#"
    "### #.. ##. .#."
    "#.# #.. #.. .#."
    "#.# ### #.. .#.";

static constexpr ft_bitmap_glyph LETTERS[] = {
    {'A', {0, 0, 3, 5}}, {'L', {4, 0, 3, 5}},
    {'P', {8, 0, 3, 5}}, {'Y', {12, 0, 3, 5}}
};

int main()
{
    uint32_t pixels[75] = {};
    ft_size_t index = 0U;

    while (index < sizeof(MASK) - 1U)
    {
        if (MASK[index] == '#')
            pixels[index] = 0xFFFFDC7CU;
        ++index;
    }
    const ft_bitmap_font font = {{pixels, 75U, {15, 5}, 15U}, LETTERS, 4U, 1, 0};
    const ft_render_surface surface = {{320, 180}, {640, 360}, {1280, 720}};
    ft_render_size size = {};
    ft_renderer renderer;
    ft_render_frame frame = {};

    if (ui_font_measure(font, "PLAY", 4U, 2, size) != FT_ERR_SUCCESS)
        return (1);
    const ft_render_point origin = {(surface.canvas.width - size.width) / 2,
        (surface.canvas.height - size.height) / 2};

    if (renderer.initialize(surface) != FT_ERR_SUCCESS
        || renderer.begin(0xFF182039U) != FT_ERR_SUCCESS
        || ui_font_draw(renderer, font, "PLAY", 4U, 2, origin) != FT_ERR_SUCCESS
        || renderer.finish() != FT_ERR_SUCCESS || renderer.capture(frame) != FT_ERR_SUCCESS)
        return (1);
    if (size.width != 30 || size.height != 10 || frame.pixels[340 * 1280 + 580] != pixels[8])
        return (1);
    return (0);
}
