#pragma once

#include "stages.hpp"

static int32_t play_composed(ft_gpu_window &window)
{
    ft_gpu_canvas canvas;
    ft_renderer reference;
    ft_sprite_animation player;
    const HGLRC context = wglGetCurrentContext();

    if (canvas.initialize({WIDTH, HEIGHT}) || player.initialize(RUN)
        || reference.initialize({{WIDTH, HEIGHT}, {WIDTH, HEIGHT}, {WIDTH, HEIGHT}}))
        return (2);
    int32_t tick = 0;
    while (tick < 120)
    {
        const auto start = std::chrono::steady_clock::now();
        window.poll_events();
        if (window.should_close() || (GetAsyncKeyState(VK_ESCAPE) & 0x8000))
            return (3);
        int32_t width = 960;
        int32_t height = 540;
        if (tick >= 40 && tick < 80)
        {
            width = GetSystemMetrics(SM_CXSCREEN);
            height = GetSystemMetrics(SM_CYSCREEN);
        }
        if (wglGetCurrentContext() != context)
            return (17);
        if (draw_fox(canvas, player, tick, &reference))
            return (4);
        const int32_t status = window.present_canvas(canvas, width, height);
        if (status)
        {
            visual_report("Composition failed at tick %d with status %d\n", tick, status);
            return (5);
        }
        if (window.get_width() != width || window.get_height() != height)
            return (18);
        if (tick % 40 == 39)
            visual_report("Composed frames %d to %d at %dx%d on %s\n", tick - 39,
                tick, width, height, glGetString(GL_RENDERER));
        std::this_thread::sleep_until(start + std::chrono::milliseconds(25));
        ++tick;
    }
    return (0);
}
