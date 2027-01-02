#include "compatebility_gpu_surface.hpp"

#ifdef __APPLE__
# ifndef GL_SILENCE_DEPRECATION
#  define GL_SILENCE_DEPRECATION
# endif
# include <OpenGL/OpenGL.h>

ft_bool cmp_gpu_context_current() noexcept
{
    return (CGLGetCurrentContext() != ft_nullptr);
}
#elif defined(_WIN32)
#include "../../Core/Errno/errno.hpp"
#include <new>

struct cmp_gpu_surface
{
    HWND window;
    HDC memory;
    HBITMAP image;
    HGDIOBJ original;
    BITMAPINFO source;
    SIZE size;
    uint32_t *pixels;
    ft_size_t capacity;
    ft_bool hidden;
    ft_bool shown;
};

static BITMAPINFO cmp_gpu_bitmap(int32_t width, int32_t height) noexcept
{
    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    return (info);
}

int32_t cmp_gpu_surface_destroy(cmp_gpu_surface *surface) noexcept
{
    int32_t status = FT_ERR_SUCCESS;
    if (!surface)
        return (status);
    if (surface->window)
    {
        SetWindowLongPtrA(surface->window, GWLP_USERDATA, 0);
        if (!DestroyWindow(surface->window))
            status = FT_ERR_INTERNAL;
    }
    if (surface->original && !SelectObject(surface->memory, surface->original))
        status = FT_ERR_INTERNAL;
    if (surface->memory && !DeleteDC(surface->memory))
        status = FT_ERR_INTERNAL;
    if (surface->image && !DeleteObject(surface->image))
        status = FT_ERR_INTERNAL;
    delete[] surface->pixels;
    delete surface;
    return (status);
}

cmp_gpu_surface *cmp_gpu_surface_create(HWND host, const char *title, WNDPROC procedure,
    void *owner, int32_t width, int32_t height, ft_bool hidden) noexcept
{
    WNDCLASSA type = {};
    type.lpfnWndProc = procedure;
    type.hInstance = GetModuleHandleA(nullptr);
    type.lpszClassName = "libft_gpu_composed";
    type.hCursor = LoadCursor(nullptr, IDC_ARROW);
    if (!RegisterClassA(&type) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return (nullptr);
    cmp_gpu_surface *surface = new (std::nothrow) cmp_gpu_surface{};
    if (!surface)
        return (nullptr);
    surface->hidden = hidden;
    surface->memory = CreateCompatibleDC(nullptr);
    surface->window = CreateWindowExA(WS_EX_LAYERED, type.lpszClassName, title,
        WS_POPUP, 0, 0, width, height, nullptr, nullptr, type.hInstance, owner);
    if (!surface->memory || !surface->window || !SetWindowLongPtrA(host, GWLP_USERDATA, 0))
    {
        (void)cmp_gpu_surface_destroy(surface);
        return (nullptr);
    }
    return (surface);
}

HWND cmp_gpu_surface_window(const cmp_gpu_surface *surface) noexcept
{
    return (surface->window);
}

int32_t cmp_gpu_surface_prepare(cmp_gpu_surface *surface, int32_t width,
    int32_t height, uint32_t **pixels) noexcept
{
    if (width <= 0 || height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_size_t count = static_cast<ft_size_t>(width) * static_cast<ft_size_t>(height);
    if (count > PTRDIFF_MAX / sizeof(uint32_t))
        return (FT_ERR_OUT_OF_RANGE);
    if (count > surface->capacity)
    {
        uint32_t *next = new (std::nothrow) uint32_t[count];
        if (!next)
            return (FT_ERR_NO_MEMORY);
        delete[] surface->pixels;
        surface->pixels = next;
        surface->capacity = count;
    }
    surface->source = cmp_gpu_bitmap(width, height);
    *pixels = surface->pixels;
    return (FT_ERR_SUCCESS);
}

static int32_t cmp_gpu_resize(cmp_gpu_surface *surface, int32_t width, int32_t height) noexcept
{
    if (width == surface->size.cx && height == surface->size.cy)
        return (FT_ERR_SUCCESS);
    const BITMAPINFO info = cmp_gpu_bitmap(width, height);
    void *bits = nullptr;
#ifdef LIBFT_TEST_BUILD
    const auto bitmap = g_cmp_gpu_surface_calls.bitmap;
#else
    const auto bitmap = CreateDIBSection;
#endif
    HBITMAP image = bitmap(surface->memory, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!image)
        return (FT_ERR_INTERNAL);
    HGDIOBJ previous = SelectObject(surface->memory, image);
    if (!previous)
    {
        DeleteObject(image);
        return (FT_ERR_INTERNAL);
    }
    if (!surface->original)
        surface->original = previous;
    if (surface->image)
        DeleteObject(surface->image);
    surface->image = image;
    surface->size = {width, height};
    return (FT_ERR_SUCCESS);
}

int32_t cmp_gpu_surface_present(cmp_gpu_surface *surface, int32_t width,
    int32_t height) noexcept
{
    MONITORINFO monitor = {};
    monitor.cbSize = sizeof(monitor);
    if (!GetMonitorInfoA(MonitorFromWindow(surface->window, MONITOR_DEFAULTTOPRIMARY), &monitor))
        return (FT_ERR_INTERNAL);
    const RECT &screen = monitor.rcMonitor;
    POINT position = {screen.left + (screen.right - screen.left - width) / 2,
        screen.top + (screen.bottom - screen.top - height) / 2};
    POINT origin = {};
    if (cmp_gpu_resize(surface, width, height))
        return (FT_ERR_INTERNAL);
#ifdef LIBFT_TEST_BUILD
    const auto scale = g_cmp_gpu_surface_calls.scale;
    const auto submit = g_cmp_gpu_surface_calls.submit;
#else
    const auto scale = StretchDIBits;
    const auto submit = UpdateLayeredWindow;
#endif
    if (scale(surface->memory, 0, 0, width, height, 0, 0,
            surface->source.bmiHeader.biWidth, -surface->source.bmiHeader.biHeight,
            surface->pixels, &surface->source, DIB_RGB_COLORS, SRCCOPY) <= 0
        || !submit(surface->window, nullptr, &position, &surface->size, surface->memory,
            &origin, 0, nullptr, ULW_OPAQUE))
        return (FT_ERR_INTERNAL);
    if (!surface->hidden && !surface->shown)
    {
        ShowWindow(surface->window, SW_SHOW);
        surface->shown = FT_TRUE;
    }
    return (FT_ERR_SUCCESS);
}
#endif
