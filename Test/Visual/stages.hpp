#pragma once

#include "../../Examples/gpu_canvas/scene.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_window.hpp"
#include <chrono>
#include <cstdarg>
#include <cstring>
#include <cstdio>
#include <memory>
#include <thread>

static std::FILE *visual_log = nullptr;

static void visual_report(const char *format, ...)
{
    std::va_list args;

    va_start(args, format);
    std::vprintf(format, args);
    va_end(args);
    if (visual_log)
    {
        va_start(args, format);
        std::vfprintf(visual_log, format, args);
        va_end(args);
        std::fflush(visual_log);
    }
    return ;
}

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
            visual_report("Back buffer %dx%d at %d,%d expected %08x got %08x, GL error %u\n",
                size.width, size.height, x, y, frame.pixels[row * WIDTH + column], pixel, glGetError());
            return (11);
        }
        ++index;
    }
    return (glGetError() != GL_NO_ERROR);
}

static int32_t present_checked(const ft_gpu_canvas &canvas, const ft_renderer &reference,
    ft_render_size size, int32_t tick, ft_bool recover,
    int32_t (*verify)(const ft_renderer &, ft_render_size) = check_back_buffer)
{
    uint32_t retries = 0U;

    while (true)
    {
        const int32_t status = canvas.present(size);
        if (status)
            return (status);
        const int32_t result = verify(reference, size);
        if (!result && retries)
            visual_report("Tick %d recovered after %u redraws\n", tick, retries);
        if (result != 11 || !recover || retries == 3U)
            return (result);
        // Keep the last good front buffer and redraw this same canvas.
        ++retries;
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
#ifdef _WIN32
        if (!wglMakeCurrent(wglGetCurrentDC(), wglGetCurrentContext()))
            return (20);
        glDrawBuffer(GL_BACK);
        glReadBuffer(GL_BACK);
#endif
    }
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
    const char *vendor = reinterpret_cast<const char *>(glGetString(GL_VENDOR));
    const ft_bool recover = vendor && std::strstr(vendor, "Intel") != nullptr;
    HGLRC context = wglGetCurrentContext();
    HWND handle = WindowFromDC(wglGetCurrentDC());
    RECT original = {};
    MONITORINFO monitor = {};

    monitor.cbSize = sizeof(monitor);
    if (!handle || !context || !GetWindowRect(handle, &original)
        || !GetMonitorInfoW(MonitorFromWindow(handle, MONITOR_DEFAULTTONEAREST), &monitor))
        return (14);
    if (recover)
    {
        const PROC entry = wglGetProcAddress("wglSwapIntervalEXT");
        const uintptr_t address = reinterpret_cast<uintptr_t>(entry);
        if (address > 3U && address != UINTPTR_MAX)
        {
            const auto swap_interval = reinterpret_cast<PFNWGLSWAPINTERVALEXTPROC>(
                reinterpret_cast<void *>(entry));
            if (swap_interval(1))
                visual_report("Enabled synchronized swaps for Intel\n");
        }
    }
    const LONG_PTR style = GetWindowLongPtrW(handle, GWL_STYLE);
    const LONG_PTR borderless = (style & ~static_cast<LONG_PTR>(WS_OVERLAPPEDWINDOW))
        | WS_POPUP | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
#else
    const ft_bool recover = FT_FALSE;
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
        if (recover && (tick == 40 || tick == 80))
        {
            glFinish();
            window.poll_events();
            if (window.should_close())
                return (3);
            if (!wglMakeCurrent(wglGetCurrentDC(), context))
                return (20);
            glDrawBuffer(GL_BACK);
            glReadBuffer(GL_BACK);
        }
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
        const int32_t draw_status = draw_fox(canvas, player, tick, &reference);
        if (draw_status)
        {
            visual_report("Canvas check failed at tick %d with status %d\n", tick, draw_status);
            return (4);
        }
        if (tick < first)
        {
            ++tick;
            continue ;
        }
        const ft_render_size size = {window.get_width(), window.get_height()};
        const int32_t status = present_checked(canvas, reference, size, tick, recover);
        if (status)
        {
            visual_report("Tick %d presentation failed at %dx%d with status %d\n",
                tick, size.width, size.height, status);
            return (5);
        }
        window.swap_buffers();
        if (tick % 40 == 39)
            visual_report("Passed frames %d to %d at %dx%d on %s\n", tick - 39, tick,
                size.width, size.height, glGetString(GL_RENDERER));
        std::this_thread::sleep_until(start + std::chrono::milliseconds(25));
        ++tick;
    }
    return (0);
}
