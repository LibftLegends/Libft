#include "menu.hpp"
#include "../../Modules/UI/Font/font.hpp"

static constexpr char MASK[] =
    ".#. ### ### #.. ##. ### #.# #.#"
    "#.# #.. .#. #.. #.# .#. #.# #.#"
    "### ##. .#. #.. ##. .#. .#. .#."
    "#.# #.. .#. #.. #.. .#. #.# .#."
    "#.# ### ### ### #.. .#. #.# .#.";

static constexpr ft_bitmap_glyph LETTERS[] = {
    {'A', {0, 0, 3, 5}}, {'E', {4, 0, 3, 5}}, {'I', {8, 0, 3, 5}},
    {'L', {12, 0, 3, 5}}, {'P', {16, 0, 3, 5}}, {'T', {20, 0, 3, 5}},
    {'X', {24, 0, 3, 5}}, {'Y', {28, 0, 3, 5}}
};

int32_t draw_buttons(ft_renderer &renderer, ft_ui_item (&buttons)[2], ft_size_t selected) noexcept
{
    const char *labels[] = {"PLAY", "EXIT"};
    const uint32_t colors[] = {0xFF69E3B2U, 0xFFFFDC7CU};
    const ft_ui_stack style = {FT_UI_COLUMN, {4, 3}, {48, 16}, 6};
    const ft_render_size size = renderer.layout().surface.canvas;
    uint32_t pixels[sizeof(MASK) - 1U] = {};
    ft_size_t index = 0U;

    while (index < sizeof(MASK) - 1U)
    {
        if (MASK[index] == '#')
            pixels[index] = 0xFF182039U;
        ++index;
    }
    const ft_bitmap_font font = {{pixels, sizeof(MASK) - 1U, {31, 5}, 31U}, LETTERS, 8U, 1, 0};
    int32_t status = FT_ERR_SUCCESS;

    index = 0U;
    while (index < 2U)
    {
        status = ui_font_measure(font, labels[index], 4U, 1, buttons[index].measured);
        if (status != FT_ERR_SUCCESS)
            return (status);
        ++index;
    }
    status = ui_layout_stack({0, 0, size.width, size.height}, style, buttons, 2U);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = renderer.begin(0xFF182039U, 0xFF080B18U);
    if (status != FT_ERR_SUCCESS)
        return (status);
    index = 0U;
    while (index < 2U)
    {
        status = renderer.fill(buttons[index].bounds, colors[index]);
        if (status == FT_ERR_SUCCESS && index == selected)
        {
            const ft_render_rect bounds = buttons[index].bounds;

            status = renderer.fill({bounds.x + 2, bounds.y + 2, 2, bounds.height - 4}, 0xFF182039U);
        }
        if (status == FT_ERR_SUCCESS)
            status = ui_font_draw(renderer, font, labels[index], 4U, 1, buttons[index].content_origin);
        if (status != FT_ERR_SUCCESS)
        {
            (void)renderer.cancel();
            return (status);
        }
        ++index;
    }
    return (renderer.finish());
}
