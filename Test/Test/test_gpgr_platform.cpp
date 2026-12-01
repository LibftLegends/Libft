#include "../test_internal.hpp"
#include "../../Modules/GPGR/ft_gpu_window.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#include <cstdlib>
#if defined(_WIN32)
# include "../../Modules/GPGR/gpgr_gl_funcs.hpp"
#endif

static ft_gpu_window *g_gpgr_platform_window_pointer = nullptr;

static void gpgr_platform_set_cursor_visible_destroyed(void)
{
    g_gpgr_platform_window_pointer->set_cursor_visible(FT_FALSE);
    return ;
}

FT_TEST(test_gpgr_platform_window_smoke_when_enabled)
{
    const char *integration_enabled;
    ft_gpu_window *window_pointer;
    ft_bool initialized;

    integration_enabled = std::getenv("FT_GPGR_INTEGRATION");
    if (integration_enabled == nullptr
        || std::strcmp(integration_enabled, "1") != 0)
        return (1);
    window_pointer = ft_gpu_window::create();
    FT_ASSERT(window_pointer != nullptr);
    initialized = window_pointer->initialize("libft GPGR test", 320, 240,
        FT_FALSE);
    FT_ASSERT_EQ(FT_TRUE, initialized);
    FT_ASSERT_EQ(320, window_pointer->get_width());
    FT_ASSERT_EQ(240, window_pointer->get_height());
    FT_ASSERT_EQ(FT_FALSE, window_pointer->should_close());
    window_pointer->set_cursor_visible(FT_FALSE);
    window_pointer->set_cursor_visible(FT_TRUE);
    window_pointer->poll_events();
    window_pointer->swap_buffers();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window_pointer->destroy());
    delete window_pointer;
    return (1);
}

FT_TEST(test_gpgr_platform_window_move_when_enabled)
{
    const char *integration_enabled;
    ft_gpu_window *source_window;
    ft_gpu_window *destination_window;

    integration_enabled = std::getenv("FT_GPGR_INTEGRATION");
    if (integration_enabled == nullptr
        || std::strcmp(integration_enabled, "1") != 0)
        return (1);
    source_window = ft_gpu_window::create();
    destination_window = ft_gpu_window::create();
    FT_ASSERT(source_window != nullptr);
    FT_ASSERT(destination_window != nullptr);
    FT_ASSERT_EQ(FT_TRUE, source_window->initialize("libft GPGR source",
        320, 240, FT_FALSE));
#if defined(_WIN32)
    const HGLRC source_context = wglGetCurrentContext();
    const HWND source_handle = WindowFromDC(wglGetCurrentDC());
    FT_ASSERT(source_context != nullptr);
    FT_ASSERT(source_handle != nullptr);
#endif
    FT_ASSERT_EQ(FT_TRUE, destination_window->initialize(
        "libft GPGR destination", 640, 480, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_window->move(*source_window));
    FT_ASSERT_EQ(320, destination_window->get_width());
    FT_ASSERT_EQ(240, destination_window->get_height());
#if defined(_WIN32)
    FT_ASSERT_EQ(source_context, wglGetCurrentContext());
    destination_window->poll_events();
    FT_ASSERT_EQ(FT_FALSE, destination_window->should_close());
    SendMessageA(source_handle, WM_SIZE, SIZE_RESTORED, MAKELPARAM(401, 259));
    FT_ASSERT_EQ(401, destination_window->get_width());
    FT_ASSERT_EQ(259, destination_window->get_height());
    SendMessageA(source_handle, WM_CLOSE, 0, 0);
    FT_ASSERT_EQ(FT_TRUE, destination_window->should_close());
    FT_ASSERT(IsWindow(source_handle));
#endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_window->destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_window->destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_window->destroy());
    delete source_window;
    delete destination_window;
    return (1);
}

#if defined(_WIN32)
FT_TEST(test_gpgr_platform_unrelated_window_destroy_preserves_capture_when_enabled)
{
    const char *integration_enabled = std::getenv("FT_GPGR_INTEGRATION");
    if (integration_enabled == nullptr || std::strcmp(integration_enabled, "1") != 0)
        return (1);
    ft_gpu_window *other_window = ft_gpu_window::create();
    ft_gpu_window *capture_window = ft_gpu_window::create();
    FT_ASSERT(other_window != nullptr);
    FT_ASSERT(capture_window != nullptr);
    FT_ASSERT_EQ(FT_TRUE, other_window->initialize("libft GPGR other",
        320, 240, FT_FALSE));
    FT_ASSERT_EQ(FT_TRUE, capture_window->initialize("libft GPGR capture owner",
        320, 240, FT_FALSE));
    const HGLRC capture_context = wglGetCurrentContext();
    const HWND capture_handle = WindowFromDC(wglGetCurrentDC());
    capture_window->set_cursor_visible(FT_FALSE);
    const HWND capture_before = GetCapture();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other_window->destroy());
    const HWND capture_after = GetCapture();
    const HGLRC context_after = wglGetCurrentContext();
    capture_window->set_cursor_visible(FT_TRUE);
    const HWND capture_released = GetCapture();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, capture_window->destroy());
    delete capture_window;
    delete other_window;
    FT_ASSERT(capture_handle != nullptr);
    FT_ASSERT_EQ(capture_handle, capture_before);
    FT_ASSERT_EQ(capture_handle, capture_after);
    FT_ASSERT_EQ(capture_context, context_after);
    FT_ASSERT(capture_released == nullptr);
    return (1);
}
#endif

FT_TEST(test_gpgr_platform_window_cursor_visibility_when_enabled)
{
    const char *integration_enabled;
    ft_gpu_window *window_pointer;

    integration_enabled = std::getenv("FT_GPGR_INTEGRATION");
    if (integration_enabled == nullptr
        || std::strcmp(integration_enabled, "1") != 0)
        return (1);
    window_pointer = ft_gpu_window::create();
    FT_ASSERT(window_pointer != nullptr);
    FT_ASSERT_EQ(FT_TRUE, window_pointer->initialize("libft GPGR cursor",
        320, 240, FT_FALSE));
    window_pointer->set_cursor_visible(FT_FALSE);
    window_pointer->set_cursor_visible(FT_FALSE);
    window_pointer->set_cursor_visible(FT_TRUE);
    window_pointer->set_cursor_visible(FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window_pointer->destroy());
    delete window_pointer;
    return (1);
}

FT_TEST(test_gpgr_platform_window_destroyed_cursor_visibility_aborts_when_enabled)
{
    const char *integration_enabled;

    integration_enabled = std::getenv("FT_GPGR_INTEGRATION");
    if (integration_enabled == nullptr
        || std::strcmp(integration_enabled, "1") != 0)
        return (1);
    g_gpgr_platform_window_pointer = ft_gpu_window::create();
    FT_ASSERT(g_gpgr_platform_window_pointer != nullptr);
    FT_ASSERT_EQ(FT_TRUE, g_gpgr_platform_window_pointer->initialize(
        "libft GPGR destroyed cursor", 320, 240, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        g_gpgr_platform_window_pointer->destroy());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        gpgr_platform_set_cursor_visible_destroyed));
    delete g_gpgr_platform_window_pointer;
    g_gpgr_platform_window_pointer = nullptr;
    return (1);
}
