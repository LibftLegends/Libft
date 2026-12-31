#include "scene.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_window.hpp"
#include <chrono>
#include <memory>
#include <thread>

static int32_t run_fox(ft_gpu_window &window)
{
    ft_gpu_canvas canvas;
    ft_sprite_animation player;

    if (canvas.initialize({WIDTH, HEIGHT}) || player.initialize(RUN))
        return (1);
    int32_t tick = 0;
    while (!window.should_close())
    {
        const auto start = std::chrono::steady_clock::now();
        window.poll_events();
        if (window.should_close())
            break ;
        const ft_render_size size = {window.get_width(), window.get_height()};
        if (size.width > 0 && size.height > 0)
        {
            if (draw_fox(canvas, player, tick, nullptr) || canvas.present(size))
                return (2);
            window.swap_buffers();
            tick = (tick + 1) % 120;
        }
        std::this_thread::sleep_until(start + std::chrono::milliseconds(33));
    }
    return (0);
}

int main()
{
    std::unique_ptr<ft_gpu_window> window(ft_gpu_window::create());

    if (!window || !window->initialize("Libft GPU canvas", 960, 540, FT_FALSE))
        return (1);
    const int32_t result = run_fox(*window);
    if (window->destroy())
        return (3);
    return (result);
}
