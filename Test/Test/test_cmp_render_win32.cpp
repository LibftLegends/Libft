#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/DUMB/dumb_render_internal.hpp"
#include <cstring>
#if defined(_WIN32)
# define WIN32_LEAN_AND_MEAN
# include <windows.h>

namespace
{
struct render_script
{
    int32_t id = 0;
    uint32_t pixels[12]{};
    uint8_t tokens[5]{};
    void *state = ft_nullptr;
    char events[40]{};
    uint32_t count = 0;
    ft_bool valid = FT_TRUE;

    void record(char event, ft_bool correct = FT_TRUE)
    {
        if (!correct || count >= sizeof(events) - 1U)
            valid = FT_FALSE;
        else
            events[count++] = event;
    }
};
// Upper case records acquisition, lower case records the corresponding release.
// A state, R class, W window, D screen DC, B bitmap, M memory DC, S selection,
// G client geometry, P presentation.
static render_script win;
static HWND window_id = reinterpret_cast<HWND>(&win.tokens[0]);
static HDC screen_id = reinterpret_cast<HDC>(&win.tokens[1]);
static HDC memory_id = reinterpret_cast<HDC>(&win.tokens[2]);
static HBITMAP image_id = reinterpret_cast<HBITMAP>(&win.tokens[3]);
static HGDIOBJ old_image = reinterpret_cast<HGDIOBJ>(&win.tokens[4]);

static void *fake_heap(HANDLE heap, DWORD flags, SIZE_T size)
{
    win.record('A', flags == HEAP_ZERO_MEMORY);
    if (win.id == 1)
        return (ft_nullptr);
    win.state = HeapAlloc(heap, flags, size);
    return (win.state);
}

static void fake_free(HANDLE heap, DWORD flags, void *ptr)
{
    win.record('a', win.state == ptr && ptr);
    if (ptr && ptr == win.state)
        HeapFree(heap, flags, ptr);
    win.state = ft_nullptr;
    SetLastError(ERROR_INVALID_HANDLE);
}

static ATOM fake_register(const WNDCLASS *wc)
{
    win.record('R', wc->lpfnWndProc != ft_nullptr);
    if (win.id == 2 || win.id == 3)
    {
        DWORD error = ERROR_ACCESS_DENIED;
        if (win.id == 3)
            error = ERROR_CLASS_ALREADY_EXISTS;
        SetLastError(error);
        return (0);
    }
    return (1);
}

static HWND fake_create(DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, void *)
{
    win.record('W');
    SetLastError(ERROR_ACCESS_DENIED);
    if (win.id == 4)
        return (ft_nullptr);
    return (window_id);
}

static HDC fake_dc(HWND window)
{
    win.record('D', window == window_id);
    SetLastError(ERROR_ACCESS_DENIED);
    if (win.id == 5)
        return (ft_nullptr);
    return (screen_id);
}

static HBITMAP fake_image(HDC dc, const BITMAPINFO *info, UINT, void **pixels, HANDLE, DWORD)
{
    win.record('B', dc == screen_id && info->bmiHeader.biWidth == 4
        && info->bmiHeader.biHeight == -3 && info->bmiHeader.biBitCount == 32);
    SetLastError(ERROR_ACCESS_DENIED);
    if (win.id == 6)
        return (ft_nullptr);
    *pixels = win.pixels;
    return (image_id);
}

static HDC fake_compatible(HDC dc)
{
    win.record('M', dc == screen_id);
    SetLastError(ERROR_ACCESS_DENIED);
    if (win.id == 7)
        return (ft_nullptr);
    return (memory_id);
}

static HGDIOBJ fake_select(HDC dc, HGDIOBJ bitmap)
{
    if (bitmap == old_image)
    {
        win.record('s', dc == memory_id);
        return (image_id);
    }
    win.record('S', dc == memory_id && bitmap == image_id);
    SetLastError(ERROR_ACCESS_DENIED);
    if (win.id == 8)
        return (ft_nullptr);
    return (old_image);
}

static BOOL fake_rect(HWND window, RECT *rect)
{
    win.record('G', window == window_id);
    *rect = {5, 6, 105, 86};
    if (win.id == 9)
        rect->right = rect->left;
    if (win.id == 10)
    {
        SetLastError(ERROR_ACCESS_DENIED);
        return (FALSE);
    }
    return (TRUE);
}

static BOOL fake_blit(HDC out, int x, int y, int width, int height,
    HDC in, int sx, int sy, int sw, int sh, DWORD mode)
{
    win.record('P', out == screen_id && in == memory_id && !x && !y && !sx && !sy
        && width == 100 && height == 80 && sw == 4 && sh == 3 && mode == SRCCOPY);
    return (FALSE);
}
}

# define HeapAlloc fake_heap
# define HeapFree fake_free
# undef RegisterClass
# define RegisterClass fake_register
# undef CreateWindowEx
# define CreateWindowEx fake_create
# define AdjustWindowRect(...) ((void)0)
# define GetDC fake_dc
# define CreateDIBSection fake_image
# define CreateCompatibleDC fake_compatible
# define SelectObject fake_select
# define GetClientRect fake_rect
# define StretchBlt fake_blit
# define SetStretchBltMode(...) ((void)0)
# define ShowWindow(...) ((void)0)
# define UpdateWindow(...) ((void)0)
# define ReleaseDC(w, dc) win.record('d', w == window_id && dc == screen_id)
# define DeleteDC(dc) win.record('m', dc == memory_id)
# define DeleteObject(obj) win.record('b', obj == image_id)
# define DestroyWindow(w) win.record('w', w == window_id)
# define ft_render_platform_create_window fixture_render_create_window
# define ft_render_platform_destroy_window fixture_render_destroy_window
# define ft_render_platform_get_primary_screen_size fixture_render_get_primary_screen_size
# define ft_render_platform_set_fullscreen fixture_render_set_fullscreen
# define ft_render_platform_poll_events fixture_render_poll_events
# define ft_render_platform_present fixture_render_present
# include "../../Modules/System/Compatebility/system_Compatebility_dumb_render_win32.cpp"
# undef HeapAlloc
# undef HeapFree
# undef RegisterClass
# undef CreateWindowEx
# undef AdjustWindowRect
# undef GetDC
# undef CreateDIBSection
# undef CreateCompatibleDC
# undef SelectObject
# undef GetClientRect
# undef StretchBlt
# undef SetStretchBltMode
# undef ShowWindow
# undef UpdateWindow
# undef ReleaseDC
# undef DeleteDC
# undef DeleteObject
# undef DestroyWindow
# undef ft_render_platform_create_window
# undef ft_render_platform_destroy_window
# undef ft_render_platform_get_primary_screen_size
# undef ft_render_platform_set_fullscreen
# undef ft_render_platform_poll_events
# undef ft_render_platform_present

// CRW-01
FT_TEST(test_cmp_render_win_state_allocation)
{
    win = render_script{};
    win.id = 1;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &win;
    ft_render_framebuffer frame = {91, 73, &win.pixels[1]};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result.error_code);
    FT_ASSERT_EQ(0, result.system_error_code);
    FT_ASSERT(state == &win);
    FT_ASSERT(frame.pixels == &win.pixels[1] && frame.width == 91 && frame.height == 73);
    FT_ASSERT_EQ(0, std::strcmp("A", win.events));
    FT_ASSERT(win.valid && !win.state);
    return (1);
}

// CRW-02
FT_TEST(test_cmp_render_win_class_registration)
{
    win = render_script{};
    win.id = 2;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &win;
    ft_render_framebuffer frame = {91, 73, &win.pixels[1]};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, result.error_code);
    FT_ASSERT_EQ(ERROR_ACCESS_DENIED, result.system_error_code);
    FT_ASSERT(state == &win);
    FT_ASSERT(frame.pixels == &win.pixels[1] && frame.width == 91 && frame.height == 73);
    FT_ASSERT_EQ(0, std::strcmp("ARa", win.events));
    FT_ASSERT(win.valid && !win.state);
    return (1);
}

// CRW-03
FT_TEST(test_cmp_render_win_class_exists)
{
    win = render_script{};
    win.id = 3;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &win;
    ft_render_framebuffer frame = {91, 73, &win.pixels[1]};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.error_code);
    FT_ASSERT(state && state == win.state);
    FT_ASSERT(frame.pixels == win.pixels && frame.width == 4 && frame.height == 3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_destroy_window(&state, &frame).error_code);
    FT_ASSERT(!state && !frame.pixels);
    FT_ASSERT_EQ(0, std::strcmp("ARWDBMSsmbdwa", win.events));
    FT_ASSERT(win.valid && !win.state);
    return (1);
}

// CRW-04
FT_TEST(test_cmp_render_win_window_failure)
{
    win = render_script{};
    win.id = 4;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &win;
    ft_render_framebuffer frame = {91, 73, &win.pixels[1]};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, result.error_code);
    FT_ASSERT_EQ(ERROR_ACCESS_DENIED, result.system_error_code);
    FT_ASSERT(state == &win);
    FT_ASSERT(frame.pixels == &win.pixels[1] && frame.width == 91 && frame.height == 73);
    FT_ASSERT_EQ(0, std::strcmp("ARWa", win.events));
    FT_ASSERT(win.valid && !win.state);
    return (1);
}

// CRW-05
FT_TEST(test_cmp_render_win_screen_dc)
{
    win = render_script{};
    win.id = 5;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &win;
    ft_render_framebuffer frame = {91, 73, &win.pixels[1]};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, result.error_code);
    FT_ASSERT_EQ(ERROR_ACCESS_DENIED, result.system_error_code);
    FT_ASSERT(state == &win);
    FT_ASSERT(frame.pixels == &win.pixels[1] && frame.width == 91 && frame.height == 73);
    FT_ASSERT_EQ(0, std::strcmp("ARWDwa", win.events));
    FT_ASSERT(win.valid && !win.state);
    return (1);
}

// CRW-06
FT_TEST(test_cmp_render_win_dib_failure)
{
    win = render_script{};
    win.id = 6;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &win;
    ft_render_framebuffer frame = {91, 73, &win.pixels[1]};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, result.error_code);
    FT_ASSERT_EQ(ERROR_ACCESS_DENIED, result.system_error_code);
    FT_ASSERT(state == &win);
    FT_ASSERT(frame.pixels == &win.pixels[1] && frame.width == 91 && frame.height == 73);
    FT_ASSERT_EQ(0, std::strcmp("ARWDBdwa", win.events));
    FT_ASSERT(win.valid && !win.state);
    return (1);
}

// CRW-07
FT_TEST(test_cmp_render_win_memory_dc)
{
    win = render_script{};
    win.id = 7;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &win;
    ft_render_framebuffer frame = {91, 73, &win.pixels[1]};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, result.error_code);
    FT_ASSERT_EQ(ERROR_ACCESS_DENIED, result.system_error_code);
    FT_ASSERT(state == &win);
    FT_ASSERT(frame.pixels == &win.pixels[1] && frame.width == 91 && frame.height == 73);
    FT_ASSERT_EQ(0, std::strcmp("ARWDBMbdwa", win.events));
    FT_ASSERT(win.valid && !win.state);
    return (1);
}

// CRW-08
FT_TEST(test_cmp_render_win_select_failure)
{
    win = render_script{};
    win.id = 8;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &win;
    ft_render_framebuffer frame = {91, 73, &win.pixels[1]};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, result.error_code);
    FT_ASSERT_EQ(ERROR_ACCESS_DENIED, result.system_error_code);
    FT_ASSERT(state == &win);
    FT_ASSERT(frame.pixels == &win.pixels[1] && frame.width == 91 && frame.height == 73);
    FT_ASSERT_EQ(0, std::strcmp("ARWDBMSmbdwa", win.events));
    FT_ASSERT(win.valid && !win.state);
    return (1);
}

// CRW-09
FT_TEST(test_cmp_render_win_empty_width)
{
    win = render_script{};
    win.id = 9;
    ft_render_win32_state state{};
    state.window_handle = window_id;
    state.window_device_context = screen_id;
    state.memory_device_context = memory_id;
    ft_render_framebuffer frame = {4, 3, win.pixels};
    const auto result = fixture_render_present(&state, &frame, ft_nullptr, frame.pixels);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.error_code);
    FT_ASSERT_EQ(0, std::strcmp("G", win.events));
    FT_ASSERT(win.valid && !win.state);
    return (1);
}

// CRW-10
FT_TEST(test_cmp_render_win_geometry_error)
{
    win = render_script{};
    win.id = 10;
    ft_render_win32_state state{};
    state.window_handle = window_id;
    state.window_device_context = screen_id;
    state.memory_device_context = memory_id;
    ft_render_framebuffer frame = {4, 3, win.pixels};
    const auto result = fixture_render_present(&state, &frame, ft_nullptr, frame.pixels);
    FT_ASSERT_EQ(FT_ERR_IO, result.error_code);
    FT_ASSERT_EQ(ERROR_ACCESS_DENIED, result.system_error_code);
    FT_ASSERT_EQ(0, std::strcmp("G", win.events));
    FT_ASSERT(win.valid && !win.state);
    return (1);
}

// CRW-11
FT_TEST(test_cmp_render_win_failed_blit)
{
    win = render_script{};
    win.id = 11;
    ft_render_win32_state state{};
    state.window_handle = window_id;
    state.window_device_context = screen_id;
    state.memory_device_context = memory_id;
    ft_render_framebuffer frame = {4, 3, win.pixels};
    const auto result = fixture_render_present(&state, &frame, ft_nullptr, frame.pixels);
    FT_ASSERT_EQ(FT_ERR_IO, result.error_code);
    FT_ASSERT_EQ(0, std::strcmp("GP", win.events));
    FT_ASSERT(win.valid && !win.state);
    return (1);
}
#endif
