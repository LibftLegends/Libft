#include "menu.hpp"

int main()
{
    ft_renderer renderer;
    const ft_render_surface sizes[] = {
        {MENU_CANVAS, {1280, 720}, {1280, 720}},
        {MENU_CANVAS, {1920, 1080}, {1920, 1080}},
        {MENU_CANVAS, {3840, 2160}, {3840, 2160}},
        {MENU_CANVAS, {1280, 800}, {2560, 1600}},
        {MENU_CANVAS, {1280, 720}, {1280, 720}}
    };
    ft_size_t index = 0U;

    if (renderer.initialize(sizes[0]) != FT_ERR_SUCCESS)
        return (1);
    while (index < sizeof(sizes) / sizeof(sizes[0]))
    {
        const ft_render_size size = sizes[index].window;
        ft_render_frame frame = {};

        if (renderer.resize(sizes[index]) != FT_ERR_SUCCESS
            || draw_menu(renderer) != FT_ERR_SUCCESS
            || renderer.capture(frame) != FT_ERR_SUCCESS)
            return (2);
        if (!hit_menu(renderer, {size.width / 2, size.height / 2})
            || hit_menu(renderer, {size.width / 2, size.height / 4})
            || frame.number != index + 1U)
            return (3);
        const int32_t width = frame.layout.surface.framebuffer.width;
        const int32_t height = frame.layout.surface.framebuffer.height;

        if (frame.pixels[(height / 2) * width + width / 2 - width / 10] != MENU_ACCENT)
            return (4);
        ++index;
    }
    return (0);
}
