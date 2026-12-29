#include "menu.hpp"

int main()
{
    ft_renderer renderer;
    ft_ui_item buttons[2] = {};
    const ft_render_surface sizes[] = {
        {LABEL_CANVAS, {1280, 720}, {1280, 720}},
        {LABEL_CANVAS, {1920, 1080}, {1920, 1080}},
        {LABEL_CANVAS, {3840, 2160}, {3840, 2160}},
        {LABEL_CANVAS, {1280, 800}, {2560, 1600}},
        {LABEL_CANVAS, {1280, 720}, {1280, 720}}
    };

    if (renderer.initialize(sizes[0]) != FT_ERR_SUCCESS)
        return (1);
    ft_size_t index = 0U;

    while (index < sizeof(sizes) / sizeof(sizes[0]))
    {
        if (renderer.resize(sizes[index]) != FT_ERR_SUCCESS
            || draw_buttons(renderer, buttons) != FT_ERR_SUCCESS)
            return (1);
        const ft_render_size window = sizes[index].window;
        const int32_t center = window.height / 2;
        const int32_t offset = window.width * 11 / LABEL_CANVAS.width;
        ft_size_t selected = 2U;

        if (ui_layout_hit(renderer, {window.width / 2, center - offset}, buttons,
                2U, selected) != FT_ERR_SUCCESS || selected != 0U)
            return (1);
        if (ui_layout_hit(renderer, {window.width / 2, center + offset}, buttons,
                2U, selected) != FT_ERR_SUCCESS || selected != 1U)
            return (1);
        if (ui_layout_hit(renderer, {window.width / 2, center}, buttons,
                2U, selected) != FT_ERR_NOT_FOUND)
            return (1);
        ++index;
    }
    return (0);
}
