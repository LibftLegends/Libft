#pragma once
#include "../../Modules/System/Compatebility/compatebility_gpu_surface.hpp"
#include "../Visual/composed.hpp"

static uint32_t submissions = 0U;
static ft_bool reject_frame = FT_FALSE;
static ft_bool inspect_frame = FT_FALSE;

static BOOL WINAPI check_submission(HWND window, HDC destination, POINT *position,
    SIZE *size, HDC memory, POINT *origin, COLORREF key, BLENDFUNCTION *blend, DWORD flags)
{
    ++submissions;
    if (reject_frame || IsWindowVisible(window) || flags != ULW_OPAQUE)
        return (FALSE);
    if (inspect_frame && (GetPixel(memory, 0, 0) != RGB(255, 0, 0)
        || GetPixel(memory, size->cx - 1, 0) != RGB(0, 255, 0)
        || GetPixel(memory, 0, size->cy - 1) != RGB(0, 0, 255)
        || GetPixel(memory, size->cx - 1, size->cy - 1) != RGB(255, 255, 255)))
        return (FALSE);
    return (UpdateLayeredWindow(window, destination, position, size, memory, origin,
        key, blend, flags));
}

static HBITMAP WINAPI fail_bitmap(HDC, const BITMAPINFO *, UINT, void **, HANDLE, DWORD)
{
    return (nullptr);
}

static int32_t WINAPI fail_scale(HDC, int32_t, int32_t, int32_t, int32_t,
    int32_t, int32_t, int32_t, int32_t, const void *, const BITMAPINFO *, UINT, DWORD)
{
    return (0);
}

static ft_bool hidden_bounds(HWND window, int32_t width, int32_t height)
{
    RECT bounds = {};
    return (!IsWindowVisible(window) && GetWindowRect(window, &bounds)
        && bounds.right - bounds.left == width && bounds.bottom - bounds.top == height);
}

static int32_t check_composition(ft_gpu_window &window, ft_gpu_canvas &canvas)
{
    const HWND output = gpgr_window_inspect(window).window;
    const HWND host = WindowFromDC(wglGetCurrentDC());
    if (output == host || IsWindowVisible(host) || IsWindowVisible(output))
        return (131);
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_instance sprite = {{0, 0, 2, 2}, {0, 0, 2, 2}};
    if (canvas.upload({pixels, 4U, {2, 2}, 2U}) || canvas.draw(&sprite, 1U))
        return (132);
    g_cmp_gpu_surface_calls.submit = check_submission;
    inspect_frame = FT_TRUE;
    submissions = 0U;
    if (window.present_canvas(canvas) || !hidden_bounds(output, 320, 180)
        || window.present_canvas(canvas, 701, 403) || !hidden_bounds(output, 701, 403))
        return (133);
    if (window.present_canvas(canvas, 0, 20) != FT_ERR_INVALID_ARGUMENT
        || window.present_canvas(canvas, -1, 20) != FT_ERR_INVALID_ARGUMENT
        || window.present_canvas(canvas, 20, -1) != FT_ERR_INVALID_ARGUMENT
        || window.present_canvas(canvas, 65536, 20) != FT_ERR_OUT_OF_RANGE
        || window.present_canvas(canvas, 20, 65536) != FT_ERR_OUT_OF_RANGE)
        return (134);
    g_cmp_gpu_surface_calls.bitmap = fail_bitmap;
    if (window.present_canvas(canvas, 500, 300) != FT_ERR_INTERNAL)
        return (135);
    g_cmp_gpu_surface_calls.bitmap = CreateDIBSection;
    g_cmp_gpu_surface_calls.scale = fail_scale;
    if (window.present_canvas(canvas, 500, 300) != FT_ERR_INTERNAL || submissions != 2U)
        return (136);
    g_cmp_gpu_surface_calls.scale = StretchDIBits;
    reject_frame = FT_TRUE;
    if (window.present_canvas(canvas, 500, 300) != FT_ERR_INTERNAL
        || !hidden_bounds(output, 701, 403) || window.get_width() != 701
        || window.get_height() != 403 || submissions != 3U)
        return (137);
    reject_frame = FT_FALSE;
    if (window.present_canvas(canvas, 500, 300) || !hidden_bounds(output, 500, 300))
        return (138);
    inspect_frame = FT_FALSE;
    if (canvas.resize({64, 32}) || canvas.size().width != 64 || canvas.size().height != 32
        || canvas.clear(0x123456U) || window.present_canvas(canvas))
        return (139);
    if (play_composed(window) || submissions != 125U || !hidden_bounds(output, 960, 540))
        return (140);
    g_cmp_gpu_surface_calls = {};
    return (0);
}

static int32_t check_canvas_window()
{
    std::unique_ptr<ft_gpu_window> source(ft_gpu_window::create_for_canvas());
    std::unique_ptr<ft_gpu_window> target(ft_gpu_window::create());
    if (!source || !target || !source->initialize("Canvas mode", 320, 180, FT_FALSE))
        return (141);
    const auto snapshot = gpgr_window_inspect(*source);
    const HWND host = WindowFromDC(snapshot.dc);
    const char *vendor = reinterpret_cast<const char *>(glGetString(GL_VENDOR));
    if (!vendor || source->uses_composition() != (std::strstr(vendor, "Intel") != nullptr))
        return (142);
    ft_gpu_canvas canvas;
    if (canvas.initialize({2, 2}) || canvas.size().width != 2 || canvas.size().height != 2)
        return (143);
    if (source->uses_composition())
    {
        const int32_t status = check_composition(*source, canvas);
        if (status)
            return (status);
    }
    else if (canvas.clear(0x123456U) || source->present_canvas(canvas)
        || source->present_canvas(canvas, 100, 100) != FT_ERR_INVALID_ARGUMENT)
        return (144);
    if (target->move(*source) || source->destroy() || target->move(*target)
        || target->present_canvas(canvas) || IsWindowVisible(snapshot.window))
        return (145);
    SendMessageA(snapshot.window, WM_MOUSEMOVE, 0, MAKELPARAM(12, 34));
    SendMessageA(snapshot.window, WM_LBUTTONDOWN, 0, 0);
    SendMessageA(snapshot.window, WM_CLOSE, 0, 0);
    if (target->get_mouse_x() != 12 || target->get_mouse_y() != 34
        || target->primary_press_count() != 1U || !target->should_close())
        return (146);
    if (canvas.destroy() || target->destroy() || target->destroy()
        || IsWindow(host) || IsWindow(snapshot.window) || wglGetCurrentContext())
        return (147);
    if (!target->initialize("Reopened", 200, 150, FT_FALSE) || target->should_close()
        || target->primary_press_count() || target->destroy())
        return (148);
    std::puts("Canvas window presentation, move, input and teardown passed");
    return (0);
}
