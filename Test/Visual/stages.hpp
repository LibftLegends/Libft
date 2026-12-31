#pragma once

#include "../../Examples/gpu_canvas/scene.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_window.hpp"
#include <chrono>
#include <cstdio>
#include <memory>
#include <thread>

static int32_t check_back_buffer(const ft_renderer &reference, ft_render_size size)
{
    ft_render_frame frame = {};
    if (reference.capture(frame))
        return (10);
    const int32_t xs[] = {0, size.width / 2, size.width - 1};
    const int32_t ys[] = {0, size.height / 2, size.height - 1};
    uint32_t index = 0U;
    while (index < 9U)
    {
        const int32_t x = xs[index % 3U];
        const int32_t y = ys[index / 3U];
        const int32_t row = HEIGHT - 1 - y * HEIGHT / size.height;
        const int32_t column = x * WIDTH / size.width;
        uint32_t pixel = 0U;
        glReadPixels(x, y, 1, 1, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, &pixel);
        if ((pixel & 0x00ffffffU) != (frame.pixels[row * WIDTH + column] & 0x00ffffffU))
        {
            std::printf("Back buffer %dx%d at %d,%d expected %08x got %08x, GL error %u\n",
                size.width, size.height, x, y, frame.pixels[row * WIDTH + column], pixel, glGetError());
            return (11);
        }
        ++index;
    }
    return (glGetError() != GL_NO_ERROR);
}

#ifdef _WIN32
static int32_t set_bounds(HWND handle, LONG_PTR style, const RECT &area)
{
    SetLastError(ERROR_SUCCESS);
    if (!SetWindowLongPtrW(handle, GWL_STYLE, style) && GetLastError() != ERROR_SUCCESS)
        return (12);
    if (!SetWindowPos(handle, nullptr, area.left, area.top, area.right - area.left,
            area.bottom - area.top, SWP_FRAMECHANGED | SWP_NOACTIVATE | SWP_NOZORDER
                | SWP_NOCOPYBITS))
        return (13);
    return (0);
}

#endif

static int32_t play_stage(ft_gpu_window &window, int32_t first, int32_t last)
{
#ifdef _WIN32
    HGLRC context = wglGetCurrentContext();
    HWND handle = WindowFromDC(wglGetCurrentDC());
    RECT original = {};
    MONITORINFO monitor = {};

    monitor.cbSize = sizeof(monitor);
    if (!handle || !context || !GetWindowRect(handle, &original)
        || !GetMonitorInfoW(MonitorFromWindow(handle, MONITOR_DEFAULTTONEAREST), &monitor))
        return (14);
    const LONG_PTR style = GetWindowLongPtrW(handle, GWL_STYLE);
    const LONG_PTR borderless = (style & ~static_cast<LONG_PTR>(WS_OVERLAPPEDWINDOW))
        | WS_POPUP | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
#endif
    ft_gpu_canvas canvas;
    ft_renderer reference;
    ft_sprite_animation player;

    if (canvas.initialize({WIDTH, HEIGHT}) || player.initialize(RUN)
        || reference.initialize({{WIDTH, HEIGHT}, {WIDTH, HEIGHT}, {WIDTH, HEIGHT}}))
        return (2);
    int32_t tick = 0;
    while (tick < last)
    {
        const auto start = std::chrono::steady_clock::now();
        window.poll_events();
        if (window.should_close())
            return (3);
#ifdef _WIN32
        if (tick == 40 && set_bounds(handle, borderless, monitor.rcMonitor))
            return (15);
        if (tick == 80 && set_bounds(handle, style, original))
            return (16);
        RECT client = {};
        if (context != wglGetCurrentContext() || handle != WindowFromDC(wglGetCurrentDC())
            || !GetClientRect(handle, &client) || client.right != window.get_width()
            || client.bottom != window.get_height())
            return (17);
        if (tick == 40 && (client.right != monitor.rcMonitor.right - monitor.rcMonitor.left
                || client.bottom != monitor.rcMonitor.bottom - monitor.rcMonitor.top))
            return (18);
        if (tick == 80 && (client.right != 960 || client.bottom != 540))
            return (19);
#endif
        if (draw_fox(canvas, player, tick, &reference))
            return (4);
        if (tick < first)
        {
            ++tick;
            continue ;
        }
        const ft_render_size size = {window.get_width(), window.get_height()};
        int32_t status = canvas.present(size);
        if (!status)
            status = check_back_buffer(reference, size);
        if (status)
        {
            std::printf("Tick %d presentation failed at %dx%d with status %d\n",
                tick, size.width, size.height, status);
            return (5);
        }
        window.swap_buffers();
        if (tick % 40 == 39)
            std::printf("Passed frames %d to %d at %dx%d on %s\n", tick - 39, tick,
                size.width, size.height, glGetString(GL_RENDERER));
        std::this_thread::sleep_until(start + std::chrono::milliseconds(25));
        ++tick;
    }
    return (0);
}
