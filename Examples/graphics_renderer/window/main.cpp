#include "../menu.hpp"
#include "../../../Modules/Backends/DUMB/render_window.hpp"
#include <cstring>

static int32_t present_menu(void *context, const ft_render_frame &frame) noexcept
{
    ft_render_window &window = *static_cast<ft_render_window *>(context);
    ft_render_framebuffer &target = window.framebuffer();
    const ft_render_size size = frame.layout.surface.framebuffer;

    if (target.width != size.width || target.height != size.height
        || target.pixels == ft_nullptr)
        return (FT_ERR_INVALID_STATE);
    const ft_size_t area = static_cast<ft_size_t>(size.width)
        * static_cast<ft_size_t>(size.height);

    std::memcpy(target.pixels, frame.pixels, area * sizeof(uint32_t));
    return (window.present());
}

static int32_t display(ft_render_window &window, ft_renderer &renderer)
{
    if (window.poll_events() != FT_ERR_SUCCESS || window.should_close())
        return (FT_ERR_INVALID_STATE);
    const ft_render_framebuffer &target = window.framebuffer();
    const ft_render_size size = {target.width, target.height};
    const int32_t status = renderer.resize({MENU_CANVAS, size, size});

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (!hit_menu(renderer, {size.width / 2, size.height / 2}))
        return (FT_ERR_INVALID_STATE);
    return (draw_menu(renderer));
}

int main(int argc, char **argv)
{
    ft_render_window window;
    ft_renderer renderer;
    const ft_render_window_desc description = {1280, 720, "Libft menu", FT_RENDER_WINDOW_FLAG_RESIZABLE};

    if (window.initialize() != FT_ERR_SUCCESS || window.initialize(description) != FT_ERR_SUCCESS)
        return (1);
    if (renderer.initialize({MENU_CANVAS, {}, {}}, present_menu, &window) != FT_ERR_SUCCESS)
        return (2);
    if (display(window, renderer) != FT_ERR_SUCCESS)
        return (3);
    if (argc == 2 && std::strcmp(argv[1], "--fullscreen") == 0)
    {
        if (window.set_fullscreen(FT_TRUE) != FT_ERR_SUCCESS)
            return (4);
        const int32_t status = display(window, renderer);

        if (window.set_fullscreen(FT_FALSE) != FT_ERR_SUCCESS || status != FT_ERR_SUCCESS)
            return (5);
        if (display(window, renderer) != FT_ERR_SUCCESS)
            return (6);
    }
    return (0);
}
