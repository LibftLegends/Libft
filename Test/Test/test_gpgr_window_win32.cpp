#include "test_lifecycle_guard_fixture.hpp"

#if defined(_WIN32) && defined(LIBFT_TEST_BUILD)
#include "../../Modules/GPGR/gpgr_window_test_hooks.hpp"
#include "test_cma_failure_injection.hpp"
#include <memory>
#include <cstring>

namespace
{
using owner = std::unique_ptr<ft_gpu_window>;

struct window_trace
{
    char events[64]{};
    uint32_t count = 0;
    char failure = 0;
    uint32_t injected = 0;
    HWND windows[4]{};
    HDC devices[4]{};
    HGLRC contexts[4]{};
    uint32_t closed = 0;
    uint32_t released = 0;
    uint32_t deleted = 0;
    ft_bool cleanup_ok = FT_TRUE;
};

thread_local window_trace log_calls;

// Acquisition order is class, rectangle, window, DC, format selection,
// format installation, context, bind and load. Teardown runs in reverse.
ft_bool intercept(char stage)
{
    if (log_calls.count < sizeof(log_calls.events) - 1U)
        log_calls.events[log_calls.count++] = stage;
    if (stage != log_calls.failure)
        return (FT_FALSE);
    log_calls.failure = 0;
    ++log_calls.injected;
    SetLastError(ERROR_INVALID_HANDLE);
    return (FT_TRUE);
}

ATOM WINAPI register_window(const WNDCLASSA *wc)
{
    if (intercept('R'))
        return (0);
    return (RegisterClassA(wc));
}

BOOL WINAPI adjust_window(LPRECT rect, DWORD style, BOOL menu)
{
    if (intercept('A'))
        return (FALSE);
    return (AdjustWindowRect(rect, style, menu));
}

HWND WINAPI create_window(DWORD extended, LPCSTR name, LPCSTR title, DWORD style,
    int32_t x, int32_t y, int32_t width, int32_t height, HWND parent, HMENU menu,
    HINSTANCE instance, LPVOID data)
{
    if (intercept('W'))
        return (ft_nullptr);
    return (CreateWindowExA(extended, name, title, style, x, y, width, height,
        parent, menu, instance, data));
}

HDC WINAPI get_device(HWND handle)
{
    if (intercept('D'))
        return (ft_nullptr);
    return (GetDC(handle));
}

int32_t WINAPI choose_format(HDC dc, const PIXELFORMATDESCRIPTOR *format)
{
    if (intercept('P'))
        return (0);
    return (ChoosePixelFormat(dc, format));
}

BOOL WINAPI set_format(HDC dc, int32_t index, const PIXELFORMATDESCRIPTOR *format)
{
    if (intercept('F'))
        return (FALSE);
    return (SetPixelFormat(dc, index, format));
}

HGLRC WINAPI create_context(HDC dc)
{
    if (intercept('C'))
        return (ft_nullptr);
    return (wglCreateContext(dc));
}

BOOL WINAPI bind_context(HDC dc, HGLRC context)
{
    if (context)
    {
        if (intercept('B'))
            return (FALSE);
        return (wglMakeCurrent(dc, context));
    }
    const BOOL result = wglMakeCurrent(dc, context);
    if (!result)
        log_calls.cleanup_ok = FT_FALSE;
    if (intercept('u'))
        return (FALSE);
    return (result);
}

ft_bool load_functions() noexcept
{
    if (intercept('L'))
    {
        const ft_bool loaded = gpgr_test_load_gl_functions([](const char *) -> void * {
            return (ft_nullptr);
        });
        if (loaded || glCreateShader_ptr || glActiveTexture_ptr)
            log_calls.cleanup_ok = FT_FALSE;
        return (loaded);
    }
    return (gpgr_load_gl_functions());
}

LONG_PTR WINAPI retarget(HWND handle, int32_t index, LONG_PTR value)
{
    if (intercept('T'))
        return (0);
    return (SetWindowLongPtrA(handle, index, value));
}

// Perform the real release before reporting a synthetic cleanup failure.
BOOL WINAPI delete_context(HGLRC handle)
{
    if (log_calls.deleted < 4)
        log_calls.contexts[log_calls.deleted++] = handle;
    const BOOL result = wglDeleteContext(handle);
    if (!result)
        log_calls.cleanup_ok = FT_FALSE;
    if (intercept('c'))
        return (FALSE);
    return (result);
}

int32_t WINAPI release_device(HWND window, HDC dc)
{
    if (log_calls.released < 4)
        log_calls.devices[log_calls.released++] = dc;
    const int32_t result = ReleaseDC(window, dc);
    if (!result)
        log_calls.cleanup_ok = FT_FALSE;
    if (intercept('d'))
        return (0);
    return (result);
}

BOOL WINAPI close_window(HWND window)
{
    if (log_calls.closed < 4)
        log_calls.windows[log_calls.closed++] = window;
    const BOOL result = DestroyWindow(window);
    if (!result)
        log_calls.cleanup_ok = FT_FALSE;
    if (intercept('w'))
        return (FALSE);
    return (result);
}

ft_bool matches_trace(const char *events)
{
    return (log_calls.cleanup_ok && std::strcmp(events, log_calls.events) == 0);
}

ft_bool was_released(const gpgr_window_snapshot &data, uint32_t index)
{
    return (log_calls.closed > index && log_calls.released > index
        && log_calls.deleted > index && log_calls.windows[index] == data.window
        && log_calls.devices[index] == data.dc && log_calls.contexts[index] == data.context
        && !IsWindow(data.window));
}

ft_bool same_resources(const ft_gpu_window &window, const gpgr_window_snapshot &data)
{
    const auto now = gpgr_window_inspect(window);
    return (now.window == data.window && now.dc == data.dc && now.context == data.context);
}

struct window_scope
{
    gpgr_window_calls prior = g_gpgr_window_calls;
    HDC dc = wglGetCurrentDC();
    HGLRC context = wglGetCurrentContext();

    window_scope()
    {
        log_calls = window_trace{};
        g_gpgr_window_calls = {register_window, adjust_window, create_window,
            get_device, choose_format, set_format, create_context, bind_context,
            load_functions, retarget, delete_context, release_device, close_window, FT_TRUE};
    }

    ~window_scope()
    {
        g_gpgr_window_calls = prior;
        if (context)
            (void)wglMakeCurrent(dc, context);
        (void)gpgr_load_gl_functions();
    }
};

ft_bool open_hidden(ft_gpu_window &window)
{
    return (window.initialize("Libft GPGR fixture", 128, 96, FT_FALSE));
}

ft_bool live(const ft_gpu_window &window)
{
    const auto data = gpgr_window_inspect(window);
    return (data.state == FT_CLASS_STATE_INITIALISED && data.window && data.dc && data.context
        && IsWindow(data.window) && !IsWindowVisible(data.window)
        && GetWindowLongPtrA(data.window, GWLP_USERDATA) == reinterpret_cast<LONG_PTR>(&window)
        && WindowFromDC(data.dc) == data.window && wglGetCurrentDC() == data.dc
        && wglGetCurrentContext() == data.context && glCreateShader_ptr != ft_nullptr);
}

ft_bool destroyed(const ft_gpu_window &window)
{
    const auto data = gpgr_window_inspect(window);
    return (data.state == FT_CLASS_STATE_DESTROYED && !data.window && !data.dc && !data.context);
}
}

FT_TEST(test_gpgr_window_move_destroyed_source)
{
    window_scope scope;
    owner source(ft_gpu_window::create());
    owner target(ft_gpu_window::create());
    FT_ASSERT(source && target);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*source));
    FT_ASSERT(live(*source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source->destroy());
    FT_ASSERT(destroyed(*source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target->move(*source));
    FT_ASSERT(destroyed(*source) && destroyed(*target));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target->destroy());
    FT_ASSERT(matches_trace("RAWDPFCBLucdw"));
    return (1);
}

// GPW-15
FT_TEST(test_gpgr_window_reinitialize_native)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    const HWND handle = gpgr_window_inspect(*window).window;
    SendMessageA(handle, WM_MOUSEMOVE, 0, MAKELPARAM(7, 9));
    SendMessageA(handle, WM_LBUTTONDOWN, 0, 0);
    SendMessageA(handle, WM_KEYDOWN, VK_F1, 0);
    SendMessageA(handle, WM_CLOSE, 0, 0);
    FT_ASSERT(window->should_close() && window->was_mouse_clicked() && window->was_settings_key_pressed());
    FT_ASSERT_EQ(7, window->get_mouse_x());
    FT_ASSERT_EQ(9, window->get_mouse_y());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*window));
    FT_ASSERT(!IsWindow(handle));
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT(!window->should_close() && !window->was_mouse_clicked() && !window->was_settings_key_pressed());
    FT_ASSERT_EQ(0, window->get_mouse_x());
    FT_ASSERT_EQ(0, window->get_mouse_y());
    FT_ASSERT_EQ(0U, window->primary_press_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    return (1);
}

// GPW-01
FT_TEST(test_gpgr_window_get_width_destroyed_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*window));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)window->get_width(); }));
    return (1);
}

// GPW-02
FT_TEST(test_gpgr_window_get_height_destroyed_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*window));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)window->get_height(); }));
    return (1);
}

// GPW-03
FT_TEST(test_gpgr_window_should_close_destroyed_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*window));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)window->should_close(); }));
    return (1);
}

// GPW-04
FT_TEST(test_gpgr_window_get_mouse_x_destroyed_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*window));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)window->get_mouse_x(); }));
    return (1);
}

// GPW-05
FT_TEST(test_gpgr_window_get_mouse_y_destroyed_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*window));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)window->get_mouse_y(); }));
    return (1);
}

// GPW-06
FT_TEST(test_gpgr_window_was_mouse_clicked_destroyed_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*window));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)window->was_mouse_clicked(); }));
    return (1);
}

// GPW-07
FT_TEST(test_gpgr_window_primary_press_count_destroyed_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*window));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)window->primary_press_count(); }));
    return (1);
}

// GPW-08
FT_TEST(test_gpgr_window_was_settings_key_pressed_destroyed_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*window));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)window->was_settings_key_pressed(); }));
    return (1);
}

// GPW-09
FT_TEST(test_gpgr_window_set_cursor_visible_destroyed_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*window));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { window->set_cursor_visible(FT_FALSE); }));
    return (1);
}

// GPW-10
FT_TEST(test_gpgr_window_poll_events_fresh_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(1, test_guard_abort([&]() { window->poll_events(); }));
    return (1);
}

// GPW-11
FT_TEST(test_gpgr_window_poll_events_destroyed_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*window));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { window->poll_events(); }));
    return (1);
}

// GPW-12
FT_TEST(test_gpgr_window_swap_buffers_fresh_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(1, test_guard_abort([&]() { window->swap_buffers(); }));
    return (1);
}

// GPW-13
FT_TEST(test_gpgr_window_swap_buffers_destroyed_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*window));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { window->swap_buffers(); }));
    return (1);
}

// GPW-14
FT_TEST(test_gpgr_window_initialize_active_aborts)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)window->initialize("duplicate", 128, 96, FT_FALSE); }));
    return (1);
}

// GPW-16
FT_TEST(test_gpgr_window_destroyed_into_destroyed)
{
    window_scope scope;
    owner source(ft_gpu_window::create());
    owner target(ft_gpu_window::create());
    FT_ASSERT(source && target);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*source));
    FT_ASSERT_EQ(FT_TRUE, live(*source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*source));
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*target));
    FT_ASSERT_EQ(FT_TRUE, live(*target));
    const auto old = gpgr_window_inspect(*target);
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target->destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target->move(*source));
    FT_ASSERT(destroyed(*source) && destroyed(*target));
    FT_ASSERT(was_released(old, 0));
    FT_ASSERT(matches_trace("ucdw"));
    return (1);
}

// GPW-17
FT_TEST(test_gpgr_window_destroyed_into_live)
{
    window_scope scope;
    owner source(ft_gpu_window::create());
    owner target(ft_gpu_window::create());
    FT_ASSERT(source && target);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*source));
    FT_ASSERT_EQ(FT_TRUE, live(*source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*source));
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*target));
    FT_ASSERT_EQ(FT_TRUE, live(*target));
    const auto old = gpgr_window_inspect(*target);
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target->move(*source));
    FT_ASSERT(destroyed(*source) && destroyed(*target));
    FT_ASSERT(was_released(old, 0));
    FT_ASSERT(matches_trace("ucdw"));
    return (1);
}

// GPW-18
FT_TEST(test_gpgr_window_live_into_fresh)
{
    window_scope scope;
    owner source(ft_gpu_window::create());
    owner target(ft_gpu_window::create());
    FT_ASSERT(source && target);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*source));
    FT_ASSERT_EQ(FT_TRUE, live(*source));
    const auto before = gpgr_window_inspect(*source);
    SendMessageA(before.window, WM_MOUSEMOVE, 0, MAKELPARAM(31, 29));
    SendMessageA(before.window, WM_LBUTTONDOWN, 0, 0);
    SendMessageA(before.window, WM_KEYDOWN, VK_F1, 0);
    const int32_t width = source->get_width();
    const int32_t height = source->get_height();
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target->move(*source));
    FT_ASSERT(destroyed(*source));
    FT_ASSERT(live(*target) && same_resources(*target, before));
    FT_ASSERT_EQ(width, target->get_width());
    FT_ASSERT_EQ(height, target->get_height());
    FT_ASSERT_EQ(31, target->get_mouse_x());
    FT_ASSERT_EQ(29, target->get_mouse_y());
    FT_ASSERT_EQ(1U, target->primary_press_count());
    FT_ASSERT(target->was_settings_key_pressed() && !target->should_close());
    SendMessageA(before.window, WM_CLOSE, 0, 0);
    FT_ASSERT(target->should_close());
    target->swap_buffers();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target->destroy());
    source.reset();
    target.reset();
    FT_ASSERT(was_released(before, 0));
    FT_ASSERT(matches_trace("Tucdw"));
    return (1);
}

// GPW-19
FT_TEST(test_gpgr_window_live_into_destroyed)
{
    window_scope scope;
    owner source(ft_gpu_window::create());
    owner target(ft_gpu_window::create());
    FT_ASSERT(source && target);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*target));
    FT_ASSERT_EQ(FT_TRUE, live(*target));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target->destroy());
    FT_ASSERT_EQ(FT_TRUE, destroyed(*target));
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*source));
    FT_ASSERT_EQ(FT_TRUE, live(*source));
    const auto before = gpgr_window_inspect(*source);
    SendMessageA(before.window, WM_MOUSEMOVE, 0, MAKELPARAM(31, 29));
    SendMessageA(before.window, WM_LBUTTONDOWN, 0, 0);
    SendMessageA(before.window, WM_KEYDOWN, VK_F1, 0);
    const int32_t width = source->get_width();
    const int32_t height = source->get_height();
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target->move(*source));
    FT_ASSERT(destroyed(*source));
    FT_ASSERT(live(*target) && same_resources(*target, before));
    FT_ASSERT_EQ(width, target->get_width());
    FT_ASSERT_EQ(height, target->get_height());
    FT_ASSERT_EQ(31, target->get_mouse_x());
    FT_ASSERT_EQ(29, target->get_mouse_y());
    FT_ASSERT_EQ(1U, target->primary_press_count());
    FT_ASSERT(target->was_settings_key_pressed() && !target->should_close());
    SendMessageA(before.window, WM_CLOSE, 0, 0);
    FT_ASSERT(target->should_close());
    target->swap_buffers();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target->destroy());
    source.reset();
    target.reset();
    FT_ASSERT(was_released(before, 0));
    FT_ASSERT(matches_trace("Tucdw"));
    return (1);
}

// GPW-20
FT_TEST(test_gpgr_window_live_into_live)
{
    window_scope scope;
    owner source(ft_gpu_window::create());
    owner target(ft_gpu_window::create());
    FT_ASSERT(source && target);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*source));
    FT_ASSERT_EQ(FT_TRUE, live(*source));
    const auto before = gpgr_window_inspect(*source);
    SendMessageA(before.window, WM_MOUSEMOVE, 0, MAKELPARAM(31, 29));
    SendMessageA(before.window, WM_LBUTTONDOWN, 0, 0);
    SendMessageA(before.window, WM_KEYDOWN, VK_F1, 0);
    const int32_t width = source->get_width();
    const int32_t height = source->get_height();
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*target));
    FT_ASSERT_EQ(FT_TRUE, live(*target));
    const auto old = gpgr_window_inspect(*target);
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target->move(*source));
    FT_ASSERT(destroyed(*source));
    FT_ASSERT(was_released(old, 0));
    FT_ASSERT(live(*target) && same_resources(*target, before));
    FT_ASSERT_EQ(width, target->get_width());
    FT_ASSERT_EQ(height, target->get_height());
    FT_ASSERT_EQ(31, target->get_mouse_x());
    FT_ASSERT_EQ(29, target->get_mouse_y());
    FT_ASSERT_EQ(1U, target->primary_press_count());
    FT_ASSERT(target->was_settings_key_pressed() && !target->should_close());
    SendMessageA(before.window, WM_CLOSE, 0, 0);
    FT_ASSERT(target->should_close());
    target->swap_buffers();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target->destroy());
    source.reset();
    target.reset();
    FT_ASSERT(was_released(before, 1));
    FT_ASSERT(matches_trace("BLcdwTucdw"));
    return (1);
}

// GPW-21
FT_TEST(test_gpgr_window_live_into_self)
{
    window_scope scope;
    owner source(ft_gpu_window::create());
    owner target(ft_gpu_window::create());
    FT_ASSERT(source && target);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*source));
    FT_ASSERT_EQ(FT_TRUE, live(*source));
    const auto before = gpgr_window_inspect(*source);
    SendMessageA(before.window, WM_MOUSEMOVE, 0, MAKELPARAM(31, 29));
    SendMessageA(before.window, WM_LBUTTONDOWN, 0, 0);
    SendMessageA(before.window, WM_KEYDOWN, VK_F1, 0);
    const int32_t width = source->get_width();
    const int32_t height = source->get_height();
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source->move(*source));
    FT_ASSERT(live(*source) && same_resources(*source, before));
    FT_ASSERT_EQ(width, source->get_width());
    FT_ASSERT_EQ(height, source->get_height());
    FT_ASSERT_EQ(31, source->get_mouse_x());
    FT_ASSERT_EQ(29, source->get_mouse_y());
    FT_ASSERT_EQ(1U, source->primary_press_count());
    FT_ASSERT(source->was_settings_key_pressed() && !source->should_close());
    SendMessageA(before.window, WM_CLOSE, 0, 0);
    FT_ASSERT(source->should_close());
    source->swap_buffers();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source->destroy());
    source.reset();
    target.reset();
    FT_ASSERT(was_released(before, 0));
    FT_ASSERT(matches_trace("ucdw"));
    return (1);
}

// GPW-22
FT_TEST(test_gpgr_window_repeat_real_destroy)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    const auto original = gpgr_window_inspect(*window);
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT(destroyed(*window));
    window.reset();
    FT_ASSERT(was_released(original, 0));
    FT_ASSERT(matches_trace("ucdw"));
    return (1);
}

// GPW-23
FT_TEST(test_gpgr_window_owner_allocation_denied)
{
    window_scope scope;
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const int32_t armed = test_cma_failure_controller_fail_next(control, TEST_CMA_FAILURE_ALLOCATE);
    owner refused(ft_gpu_window::create());
    const ft_bool denied = !refused;
    refused.reset();
    const int32_t ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_TRUE, denied);
    FT_ASSERT_EQ(1U, control.allocation_attempts);
    FT_ASSERT_EQ(gpgr_window_owner_size(), control.denied_size);
    FT_ASSERT(matches_trace(""));
    owner retry(ft_gpu_window::create());
    FT_ASSERT(retry);
    return (1);
}

// GPW-24
FT_TEST(test_gpgr_window_retry_after_registration)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    log_calls.failure = 'R';
    FT_ASSERT_EQ(FT_FALSE, open_hidden(*window));
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(matches_trace("R"));
    const auto after = gpgr_window_inspect(*window);
    FT_ASSERT(!after.window && !after.dc && !after.context);
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT(matches_trace("RAWDPFCBLucdw"));
    return (1);
}

// GPW-25
FT_TEST(test_gpgr_window_retry_after_rectangle)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    log_calls.failure = 'A';
    FT_ASSERT_EQ(FT_FALSE, open_hidden(*window));
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(matches_trace("RA"));
    const auto after = gpgr_window_inspect(*window);
    FT_ASSERT(!after.window && !after.dc && !after.context);
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT(matches_trace("RAWDPFCBLucdw"));
    return (1);
}

// GPW-26
FT_TEST(test_gpgr_window_retry_after_create)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    log_calls.failure = 'W';
    FT_ASSERT_EQ(FT_FALSE, open_hidden(*window));
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(matches_trace("RAW"));
    const auto after = gpgr_window_inspect(*window);
    FT_ASSERT(!after.window && !after.dc && !after.context);
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT(matches_trace("RAWDPFCBLucdw"));
    return (1);
}

// GPW-27
FT_TEST(test_gpgr_window_retry_after_device)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    log_calls.failure = 'D';
    FT_ASSERT_EQ(FT_FALSE, open_hidden(*window));
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(matches_trace("RAWDw"));
    const auto after = gpgr_window_inspect(*window);
    FT_ASSERT(!after.window && !after.dc && !after.context);
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT(matches_trace("RAWDPFCBLucdw"));
    return (1);
}

// GPW-28
FT_TEST(test_gpgr_window_retry_after_choose_format)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    log_calls.failure = 'P';
    FT_ASSERT_EQ(FT_FALSE, open_hidden(*window));
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(matches_trace("RAWDPdw"));
    const auto after = gpgr_window_inspect(*window);
    FT_ASSERT(!after.window && !after.dc && !after.context);
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT(matches_trace("RAWDPFCBLucdw"));
    return (1);
}

// GPW-29
FT_TEST(test_gpgr_window_retry_after_set_format)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    log_calls.failure = 'F';
    FT_ASSERT_EQ(FT_FALSE, open_hidden(*window));
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(matches_trace("RAWDPFdw"));
    const auto after = gpgr_window_inspect(*window);
    FT_ASSERT(!after.window && !after.dc && !after.context);
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT(matches_trace("RAWDPFCBLucdw"));
    return (1);
}

// GPW-30
FT_TEST(test_gpgr_window_retry_after_context)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    log_calls.failure = 'C';
    FT_ASSERT_EQ(FT_FALSE, open_hidden(*window));
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(matches_trace("RAWDPFCdw"));
    const auto after = gpgr_window_inspect(*window);
    FT_ASSERT(!after.window && !after.dc && !after.context);
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT(matches_trace("RAWDPFCBLucdw"));
    return (1);
}

// GPW-31
FT_TEST(test_gpgr_window_retry_after_bind)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    log_calls.failure = 'B';
    FT_ASSERT_EQ(FT_FALSE, open_hidden(*window));
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(matches_trace("RAWDPFCBcdw"));
    const auto after = gpgr_window_inspect(*window);
    FT_ASSERT(!after.window && !after.dc && !after.context);
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT(matches_trace("RAWDPFCBLucdw"));
    return (1);
}

// GPW-32
FT_TEST(test_gpgr_window_retry_after_load)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    log_calls.failure = 'L';
    FT_ASSERT_EQ(FT_FALSE, open_hidden(*window));
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(matches_trace("RAWDPFCBLucdw"));
    const auto after = gpgr_window_inspect(*window);
    FT_ASSERT(!after.window && !after.dc && !after.context);
    log_calls = window_trace{};
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT(matches_trace("RAWDPFCBLucdw"));
    return (1);
}

// GPW-33
FT_TEST(test_gpgr_window_failed_move_bind)
{
    window_scope scope;
    owner source(ft_gpu_window::create());
    owner target(ft_gpu_window::create());
    FT_ASSERT(source && target);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*source));
    FT_ASSERT_EQ(FT_TRUE, live(*source));
    const auto original = gpgr_window_inspect(*source);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*target));
    FT_ASSERT_EQ(FT_TRUE, live(*target));
    const auto old = gpgr_window_inspect(*target);
    log_calls = window_trace{};
    log_calls.failure = 'B';
    FT_ASSERT_EQ(FT_ERR_INTERNAL, target->move(*source));
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(destroyed(*target));
    FT_ASSERT(was_released(old, 0));
    FT_ASSERT(same_resources(*source, original));
    FT_ASSERT_EQ(1U, log_calls.deleted);
    FT_ASSERT_EQ(1U, log_calls.released);
    FT_ASSERT_EQ(1U, log_calls.closed);
    FT_ASSERT(matches_trace("Bucdw"));
    FT_ASSERT(wglMakeCurrent(original.dc, original.context));
    FT_ASSERT(gpgr_load_gl_functions());
    FT_ASSERT(live(*source));
    SendMessageA(original.window, WM_MOUSEMOVE, 0, MAKELPARAM(12, 14));
    FT_ASSERT_EQ(12, source->get_mouse_x());
    FT_ASSERT_EQ(14, source->get_mouse_y());
    source->swap_buffers();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source->destroy());
    FT_ASSERT(was_released(original, 1));
    return (1);
}

// GPW-34
FT_TEST(test_gpgr_window_failed_move_reload)
{
    window_scope scope;
    owner source(ft_gpu_window::create());
    owner target(ft_gpu_window::create());
    FT_ASSERT(source && target);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*source));
    FT_ASSERT_EQ(FT_TRUE, live(*source));
    const auto original = gpgr_window_inspect(*source);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*target));
    FT_ASSERT_EQ(FT_TRUE, live(*target));
    const auto old = gpgr_window_inspect(*target);
    log_calls = window_trace{};
    log_calls.failure = 'L';
    FT_ASSERT_EQ(FT_ERR_INTERNAL, target->move(*source));
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(destroyed(*target));
    FT_ASSERT(was_released(old, 0));
    FT_ASSERT(same_resources(*source, original));
    FT_ASSERT_EQ(1U, log_calls.deleted);
    FT_ASSERT_EQ(1U, log_calls.released);
    FT_ASSERT_EQ(1U, log_calls.closed);
    FT_ASSERT(matches_trace("BLcdwL"));
    FT_ASSERT(live(*source));
    SendMessageA(original.window, WM_MOUSEMOVE, 0, MAKELPARAM(12, 14));
    FT_ASSERT_EQ(12, source->get_mouse_x());
    FT_ASSERT_EQ(14, source->get_mouse_y());
    source->swap_buffers();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source->destroy());
    FT_ASSERT(was_released(original, 1));
    return (1);
}

// GPW-35
FT_TEST(test_gpgr_window_failed_move_retarget)
{
    window_scope scope;
    owner source(ft_gpu_window::create());
    owner target(ft_gpu_window::create());
    FT_ASSERT(source && target);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*source));
    FT_ASSERT_EQ(FT_TRUE, live(*source));
    const auto original = gpgr_window_inspect(*source);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*target));
    FT_ASSERT_EQ(FT_TRUE, live(*target));
    const auto old = gpgr_window_inspect(*target);
    log_calls = window_trace{};
    log_calls.failure = 'T';
    FT_ASSERT_EQ(FT_ERR_INTERNAL, target->move(*source));
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(destroyed(*target));
    FT_ASSERT(was_released(old, 0));
    FT_ASSERT(same_resources(*source, original));
    FT_ASSERT_EQ(1U, log_calls.deleted);
    FT_ASSERT_EQ(1U, log_calls.released);
    FT_ASSERT_EQ(1U, log_calls.closed);
    FT_ASSERT(matches_trace("BLcdwT"));
    FT_ASSERT(live(*source));
    SendMessageA(original.window, WM_MOUSEMOVE, 0, MAKELPARAM(12, 14));
    FT_ASSERT_EQ(12, source->get_mouse_x());
    FT_ASSERT_EQ(14, source->get_mouse_y());
    source->swap_buffers();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source->destroy());
    FT_ASSERT(was_released(original, 1));
    return (1);
}

FT_TEST(test_gpgr_window_failed_retarget_fresh)
{
    window_scope scope;
    owner source(ft_gpu_window::create());
    owner target(ft_gpu_window::create());
    FT_ASSERT(source && target);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*source));
    FT_ASSERT_EQ(FT_TRUE, live(*source));
    const auto original = gpgr_window_inspect(*source);
    log_calls = window_trace{};
    log_calls.failure = 'T';
    FT_ASSERT_EQ(FT_ERR_INTERNAL, target->move(*source));
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(destroyed(*target));
    FT_ASSERT(same_resources(*source, original));
    FT_ASSERT_EQ(0U, log_calls.deleted);
    FT_ASSERT_EQ(0U, log_calls.released);
    FT_ASSERT_EQ(0U, log_calls.closed);
    FT_ASSERT(matches_trace("T"));
    FT_ASSERT(live(*source));
    SendMessageA(original.window, WM_MOUSEMOVE, 0, MAKELPARAM(12, 14));
    FT_ASSERT_EQ(12, source->get_mouse_x());
    FT_ASSERT_EQ(14, source->get_mouse_y());
    source->swap_buffers();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source->destroy());
    FT_ASSERT(was_released(original, 0));
    return (1);
}

// GPW-36
FT_TEST(test_gpgr_window_cleanup_failure_unbind)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    const auto original = gpgr_window_inspect(*window);
    log_calls = window_trace{};
    log_calls.failure = 'u';
    const int32_t result = window->destroy();
    FT_ASSERT(destroyed(*window));
    window.reset();
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(was_released(original, 0));
    FT_ASSERT(matches_trace("ucdw"));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, result);
    return (1);
}

// GPW-37
FT_TEST(test_gpgr_window_cleanup_failure_delete_context)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    const auto original = gpgr_window_inspect(*window);
    log_calls = window_trace{};
    log_calls.failure = 'c';
    const int32_t result = window->destroy();
    FT_ASSERT(destroyed(*window));
    window.reset();
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(was_released(original, 0));
    FT_ASSERT(matches_trace("ucdw"));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, result);
    return (1);
}

// GPW-38
FT_TEST(test_gpgr_window_cleanup_failure_release_dc)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    const auto original = gpgr_window_inspect(*window);
    log_calls = window_trace{};
    log_calls.failure = 'd';
    const int32_t result = window->destroy();
    FT_ASSERT(destroyed(*window));
    window.reset();
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(was_released(original, 0));
    FT_ASSERT(matches_trace("ucdw"));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, result);
    return (1);
}

// GPW-39
FT_TEST(test_gpgr_window_cleanup_failure_destroy_window)
{
    window_scope scope;
    owner window(ft_gpu_window::create());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_TRUE, open_hidden(*window));
    FT_ASSERT_EQ(FT_TRUE, live(*window));
    const auto original = gpgr_window_inspect(*window);
    log_calls = window_trace{};
    log_calls.failure = 'w';
    const int32_t result = window->destroy();
    FT_ASSERT(destroyed(*window));
    window.reset();
    FT_ASSERT_EQ(1U, log_calls.injected);
    FT_ASSERT(was_released(original, 0));
    FT_ASSERT(matches_trace("ucdw"));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, result);
    return (1);
}
#endif
