#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#if defined(_WIN32)
# define WIN32_LEAN_AND_MEAN
# include <windows.h>
# include "../../Modules/DUMB/controls.hpp"

struct win_input_script
{
    RECT clip{};
    HWND captured = ft_nullptr;
    int32_t clips = 0;
    int32_t clears = 0;
    int32_t captures = 0;
    int32_t releases = 0;
    int32_t hides = 0;
    int32_t shows = 0;
    int32_t keys[4]{};
    int32_t queries = 0;
    int32_t pressed = 0;
    SHORT state = 0;
    uint32_t failed_corner = 0;
    ft_bool rectangle = FT_TRUE;
    ft_bool cursor = FT_TRUE;
    ft_dumb_keyboard_layout layout = FT_DUMB_KEYBOARD_LAYOUT_QWERTY;
};

static win_input_script script;
static uint8_t other_token;

static BOOL fixture_clip(const RECT *rect)
{
    if (rect)
    {
        ++script.clips;
        script.clip = *rect;
    }
    else
        ++script.clears;
    return (TRUE);
}

static HWND fixture_capture(HWND window)
{
    ++script.captures;
    script.captured = window;
    return (ft_nullptr);
}

static BOOL fixture_release()
{
    ++script.releases;
    script.captured = ft_nullptr;
    return (TRUE);
}

static int32_t fixture_show(BOOL show)
{
    if (show)
    {
        ++script.shows;
        return (0);
    }
    ++script.hides;
    return (-1);
}

static SHORT fixture_state(int32_t key)
{
    if (script.queries < 4)
        script.keys[script.queries] = key;
    ++script.queries;
    if (key == script.pressed)
        return (script.state);
    return (0);
}


static uint8_t g_test_window_token;
static HWND g_test_foreground;
static POINT g_test_position;
static ft_bool g_test_warp_succeeds;
static uint32_t g_test_cursor_queries;
static uint32_t g_test_coordinate_conversions;
static uint32_t g_test_warp_calls;

static HWND test_dumb_get_foreground_window()
{
    return (g_test_foreground);
}

static BOOL test_dumb_get_cursor_position(POINT *position)
{
    ++g_test_cursor_queries;
    if (!script.cursor)
        return (FALSE);
    *position = g_test_position;
    return (TRUE);
}

static BOOL test_dumb_get_client_rect(HWND, RECT *rect)
{
    if (!script.rectangle)
        return (FALSE);
    *rect = {0, 0, 80, 40};
    return (TRUE);
}

static BOOL test_dumb_convert_position(HWND, POINT *position)
{
    ++g_test_coordinate_conversions;
    if (script.failed_corner == g_test_coordinate_conversions)
        return (FALSE);
    position->x += 10;
    position->y += 20;
    return (TRUE);
}

static BOOL test_dumb_set_cursor_position(int32_t x, int32_t y)
{
    ++g_test_warp_calls;
    if (!g_test_warp_succeeds)
        return (FALSE);
    g_test_position = {x, y};
    return (TRUE);
}

# define ClipCursor fixture_clip
# define SetCapture fixture_capture
# define ReleaseCapture fixture_release
# define ShowCursor fixture_show
# define GetAsyncKeyState fixture_state
# define ft_dumb_controls_get_keyboard_layout fixture_layout
ft_dumb_keyboard_layout fixture_layout()
{
    return (script.layout);
}

# define GetForegroundWindow test_dumb_get_foreground_window
# define GetCursorPos test_dumb_get_cursor_position
# define GetClientRect test_dumb_get_client_rect
# define ClientToScreen test_dumb_convert_position
# define SetCursorPos test_dumb_set_cursor_position
# define ft_dumb_controls_win32_register_capture_window test_dumb_register_capture_window
# define ft_dumb_controls_win32_unregister_capture_window test_dumb_unregister_capture_window
# define ft_dumb_platform_control_is_down test_dumb_control_is_down
# define ft_dumb_platform_mouse_delta test_dumb_mouse_delta
# include "../../Modules/System/Compatebility/system_Compatebility_dumb_controls_win32.cpp"
# undef ClipCursor
# undef SetCapture
# undef ReleaseCapture
# undef ShowCursor
# undef GetAsyncKeyState
# undef ft_dumb_controls_get_keyboard_layout
# undef GetForegroundWindow
# undef GetCursorPos
# undef GetClientRect
# undef ClientToScreen
# undef SetCursorPos
# undef ft_dumb_controls_win32_register_capture_window
# undef ft_dumb_controls_win32_unregister_capture_window
# undef ft_dumb_platform_control_is_down
# undef ft_dumb_platform_mouse_delta

static void test_dumb_reset_mouse_poll()
{
    script = win_input_script{};
    g_dumb_controls_win32_cursor_hidden = FT_FALSE;
    g_dumb_controls_win32_capture_window = reinterpret_cast<HWND>(&g_test_window_token);
    g_dumb_controls_win32_has_previous_mouse_position = FT_FALSE;
    g_test_foreground = g_dumb_controls_win32_capture_window;
    g_test_position = {50, 40};
    g_test_warp_succeeds = FT_TRUE;
    g_test_cursor_queries = 0;
    g_test_coordinate_conversions = 0;
    g_test_warp_calls = 0;
    return ;
}

FT_TEST(test_dumb_win32_mouse_poll_skips_redundant_platform_calls)
{
    test_dumb_reset_mouse_poll();
    const ft_dumb_mouse_delta centered = test_dumb_mouse_delta();
    FT_ASSERT_EQ(0, centered.x);
    FT_ASSERT_EQ(1U, g_test_coordinate_conversions);
    FT_ASSERT_EQ(0U, g_test_warp_calls);
    g_test_position = {57, 34};
    const ft_dumb_mouse_delta moved = test_dumb_mouse_delta();
    FT_ASSERT_EQ(7, moved.x);
    FT_ASSERT_EQ(-6, moved.y);
    FT_ASSERT_EQ(2U, g_test_coordinate_conversions);
    FT_ASSERT_EQ(1U, g_test_warp_calls);
    g_test_foreground = nullptr;
    const ft_dumb_mouse_delta unfocused = test_dumb_mouse_delta();
    FT_ASSERT_EQ(0, unfocused.x);
    FT_ASSERT_EQ(2U, g_test_cursor_queries);
    return (1);
}

FT_TEST(test_dumb_win32_failed_warp_preserves_actual_cursor_position)
{
    test_dumb_reset_mouse_poll();
    g_test_position = {60, 40};
    g_test_warp_succeeds = FT_FALSE;
    const auto first = test_dumb_mouse_delta();
    FT_ASSERT_EQ(0, first.x);
    FT_ASSERT_EQ(0, first.y);
    const ft_dumb_mouse_delta unchanged = test_dumb_mouse_delta();
    FT_ASSERT_EQ(0, unchanged.x);
    FT_ASSERT_EQ(0, unchanged.y);
    FT_ASSERT_EQ(2U, g_test_warp_calls);
    g_test_position = {65, 33};
    const auto moved = test_dumb_mouse_delta();
    FT_ASSERT_EQ(5, moved.x);
    FT_ASSERT_EQ(-7, moved.y);
    FT_ASSERT_EQ(3U, g_test_warp_calls);
    return (1);
}

static void reset_registration()
{
    test_dumb_reset_mouse_poll();
    g_dumb_controls_win32_capture_window = ft_nullptr;
    test_dumb_register_capture_window(g_test_foreground);
}

// CIN-01
FT_TEST(test_cmp_controls_win_screen_bounds)
{
    reset_registration();
    FT_ASSERT_EQ(1, script.clips);
    FT_ASSERT_EQ(2U, g_test_coordinate_conversions);
    FT_ASSERT_EQ(10, script.clip.left);
    FT_ASSERT_EQ(20, script.clip.top);
    FT_ASSERT_EQ(90, script.clip.right);
    FT_ASSERT_EQ(60, script.clip.bottom);
    FT_ASSERT_EQ(1, script.captures);
    FT_ASSERT(script.captured == g_test_foreground);
    return (1);
}

// CIN-02
FT_TEST(test_cmp_controls_win_failed_rectangle)
{
    reset_registration();
    script.rectangle = FT_FALSE;
    test_dumb_register_capture_window(&other_token);
    FT_ASSERT_EQ(2U, g_test_coordinate_conversions);
    FT_ASSERT(g_dumb_controls_win32_capture_window == g_test_foreground);
    FT_ASSERT(script.captured == g_test_foreground);
    FT_ASSERT_EQ(1, script.clips);
    FT_ASSERT_EQ(1, script.captures);
    FT_ASSERT_EQ(1, script.hides);
    FT_ASSERT_EQ(0, script.shows);
    FT_ASSERT_EQ(0, script.releases);
    FT_ASSERT_EQ(0, script.clears);
    return (1);
}

// CIN-03
FT_TEST(test_cmp_controls_win_failed_second_corner)
{
    reset_registration();
    script.failed_corner = 4;
    test_dumb_register_capture_window(&other_token);
    FT_ASSERT_EQ(4U, g_test_coordinate_conversions);
    FT_ASSERT(g_dumb_controls_win32_capture_window == g_test_foreground);
    FT_ASSERT(script.captured == g_test_foreground);
    FT_ASSERT_EQ(1, script.clips);
    FT_ASSERT_EQ(1, script.captures);
    FT_ASSERT_EQ(1, script.hides);
    FT_ASSERT_EQ(0, script.shows);
    FT_ASSERT_EQ(0, script.releases);
    FT_ASSERT_EQ(0, script.clears);
    return (1);
}

// CIN-04
FT_TEST(test_cmp_controls_win_repeat_capture)
{
    reset_registration();
    test_dumb_register_capture_window(g_test_foreground);
    FT_ASSERT_EQ(2, script.captures);
    FT_ASSERT_EQ(1, script.hides);
    FT_ASSERT_EQ(0, script.shows);
    return (1);
}

// CIN-05
FT_TEST(test_cmp_controls_win_unrelated_release)
{
    reset_registration();
    test_dumb_unregister_capture_window(&other_token);
    FT_ASSERT(g_dumb_controls_win32_capture_window == g_test_foreground);
    FT_ASSERT(script.captured == g_test_foreground);
    FT_ASSERT_EQ(1, script.clips);
    FT_ASSERT_EQ(1, script.captures);
    FT_ASSERT_EQ(1, script.hides);
    FT_ASSERT_EQ(0, script.shows);
    FT_ASSERT_EQ(0, script.releases);
    FT_ASSERT_EQ(0, script.clears);
    return (1);
}

// CIN-06
FT_TEST(test_cmp_controls_win_matching_release)
{
    reset_registration();
    (void)test_dumb_mouse_delta();
    FT_ASSERT(script.captured == g_test_foreground);
    test_dumb_unregister_capture_window(g_test_foreground);
    FT_ASSERT_EQ(1, script.clears);
    FT_ASSERT_EQ(1, script.releases);
    FT_ASSERT_EQ(1, script.shows);
    FT_ASSERT(script.captured == ft_nullptr);
    FT_ASSERT(g_dumb_controls_win32_capture_window == ft_nullptr);
    g_test_position = {88, 63};
    const auto next = test_dumb_mouse_delta();
    FT_ASSERT_EQ(0, next.x);
    FT_ASSERT_EQ(0, next.y);
    return (1);
}

// CIN-07
FT_TEST(test_cmp_controls_win_null_release)
{
    reset_registration();
    (void)test_dumb_mouse_delta();
    FT_ASSERT(script.captured == g_test_foreground);
    test_dumb_register_capture_window(ft_nullptr);
    FT_ASSERT_EQ(1, script.clears);
    FT_ASSERT_EQ(1, script.releases);
    FT_ASSERT_EQ(1, script.shows);
    FT_ASSERT(script.captured == ft_nullptr);
    FT_ASSERT(g_dumb_controls_win32_capture_window == ft_nullptr);
    g_test_position = {88, 63};
    const auto next = test_dumb_mouse_delta();
    FT_ASSERT_EQ(0, next.x);
    FT_ASSERT_EQ(0, next.y);
    return (1);
}

// CIN-08
FT_TEST(test_cmp_controls_win_refocus)
{
    test_dumb_reset_mouse_poll();
    (void)test_dumb_mouse_delta();
    g_test_foreground = ft_nullptr;
    const auto lost = test_dumb_mouse_delta();
    FT_ASSERT_EQ(0, lost.x);
    FT_ASSERT_EQ(0, lost.y);
    g_test_foreground = g_dumb_controls_win32_capture_window;
    g_test_position = {80, 15};
    const auto next = test_dumb_mouse_delta();
    FT_ASSERT_EQ(0, next.x);
    FT_ASSERT_EQ(0, next.y);
    FT_ASSERT_EQ(2U, g_test_cursor_queries);
    return (1);
}

// CIN-09
FT_TEST(test_cmp_controls_win_cursor_failure)
{
    test_dumb_reset_mouse_poll();
    (void)test_dumb_mouse_delta();
    script.cursor = FT_FALSE;
    const auto failed = test_dumb_mouse_delta();
    FT_ASSERT_EQ(0, failed.x);
    FT_ASSERT_EQ(0, failed.y);
    script.cursor = FT_TRUE;
    g_test_position = {61, 21};
    const auto next = test_dumb_mouse_delta();
    FT_ASSERT_EQ(0, next.x);
    FT_ASSERT_EQ(0, next.y);
    FT_ASSERT_EQ(3U, g_test_cursor_queries);
    return (1);
}

// CIN-10
FT_TEST(test_cmp_controls_win_missing_sample_rectangle)
{
    test_dumb_reset_mouse_poll();
    script.rectangle = FT_FALSE;
    g_test_position = {79, 10};
    (void)test_dumb_mouse_delta();
    FT_ASSERT_EQ(0U, g_test_coordinate_conversions);
    FT_ASSERT_EQ(0U, g_test_warp_calls);
    script.rectangle = FT_TRUE;
    g_test_position = {83, 8};
    const auto next = test_dumb_mouse_delta();
    FT_ASSERT_EQ(4, next.x);
    FT_ASSERT_EQ(-2, next.y);
    return (1);
}

// CIN-11
FT_TEST(test_cmp_controls_win_transition_bit)
{
    test_dumb_reset_mouse_poll();
    script.pressed = VK_SPACE;
    script.state = 1;
    FT_ASSERT_EQ(FT_FALSE, test_dumb_control_is_down(FT_DUMB_CONTROL_JUMP));
    FT_ASSERT_EQ(1, script.queries);
    FT_ASSERT_EQ(VK_SPACE, script.keys[0]);
    return (1);
}

// CIN-12
FT_TEST(test_cmp_controls_win_azerty_forward)
{
    test_dumb_reset_mouse_poll();
    script.layout = FT_DUMB_KEYBOARD_LAYOUT_AZERTY;
    script.pressed = 'Z';
    script.state = -32768;
    FT_ASSERT_EQ(FT_TRUE, test_dumb_control_is_down(FT_DUMB_CONTROL_UP));
    FT_ASSERT_EQ(1, script.queries);
    FT_ASSERT_EQ('Z', script.keys[0]);
    return (1);
}

// CIN-13
FT_TEST(test_cmp_controls_win_alternate_left)
{
    test_dumb_reset_mouse_poll();
    script.pressed = VK_LEFT;
    script.state = -32768;
    FT_ASSERT_EQ(FT_TRUE, test_dumb_control_is_down(FT_DUMB_CONTROL_LEFT));
    FT_ASSERT_EQ(2, script.queries);
    FT_ASSERT_EQ('A', script.keys[0]);
    FT_ASSERT_EQ(VK_LEFT, script.keys[1]);
    return (1);
}
#endif
