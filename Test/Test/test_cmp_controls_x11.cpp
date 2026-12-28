#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Compatebility/compatebility_dumb_controls_internal.hpp"
#if !defined(_WIN32) && !defined(__APPLE__)
# include <X11/Xlib.h>
# include <X11/keysym.h>
# include <cstring>

namespace
{
struct x11_sample
{
    int32_t opens = 0;
    int32_t maps = 0;
    int32_t keys = 0;
    int32_t pointers = 0;
    int32_t warps = 0;
    int32_t attributes = 0;
    int32_t translated = 0;
    int32_t flushes = 0;
    int32_t x = 25;
    int32_t y = 30;
    uint32_t buttons = Button3Mask;
    ft_bool captured = FT_FALSE;
    ft_bool available = FT_TRUE;
    ft_bool sized = FT_TRUE;
    ft_bool valid = FT_TRUE;
};

static x11_sample sample;
static Display *display_token = reinterpret_cast<Display *>(&sample);

static Display *fake_open(const char *)
{
    ++sample.opens;
    return (ft_nullptr);
}

static void fake_map(Display *display, char *map)
{
    if (display != display_token)
        sample.valid = FT_FALSE;
    ++sample.maps;
    std::memset(map, 0, 32);
    map[0] = 1;
    map[2] = 2;
}

static KeyCode fake_key(Display *, KeySym key)
{
    ++sample.keys;
    if (key == XK_w)
        return (17);
    return (0);
}

static int fake_pointer(Display *display, Window root, Window *, Window *,
    int *x, int *y, int *, int *, unsigned int *buttons)
{
    if (display != display_token || root != 51)
        sample.valid = FT_FALSE;
    ++sample.pointers;
    *x = sample.x;
    *y = sample.y;
    *buttons = sample.buttons;
    return (sample.available);
}

static int fake_attributes(Display *display, Window window, XWindowAttributes *out)
{
    if (display != display_token || window != 74)
        sample.valid = FT_FALSE;
    ++sample.attributes;
    out->width = 80;
    out->height = 40;
    return (sample.sized);
}

static void fake_warp(Display *display, Window, Window dest, int, int,
    unsigned int, unsigned int, int x, int y)
{
    if (display != display_token || dest != 74 || x != 40 || y != 20)
        sample.valid = FT_FALSE;
    ++sample.warps;
}

static void fake_translate(Display *display, Window src, Window root,
    int x, int y, int *out_x, int *out_y, Window *)
{
    if (display != display_token || src != 74 || root != 51 || x != 40 || y != 20)
        sample.valid = FT_FALSE;
    ++sample.translated;
    *out_x = 140;
    *out_y = 220;
}
}

# undef DefaultRootWindow
# define DefaultRootWindow(display) 51UL
# define XOpenDisplay fake_open
# define XQueryKeymap fake_map
# define XKeysymToKeycode fake_key
# define XQueryPointer fake_pointer
# define XGetWindowAttributes fake_attributes
# define XWarpPointer fake_warp
# define XTranslateCoordinates fake_translate
# define XFlush(display) (++sample.flushes)
# define ft_dumb_controls_get_keyboard_layout() FT_DUMB_KEYBOARD_LAYOUT_QWERTY
# define ft_dumb_controls_get_mouse_captured() sample.captured
# define ft_dumb_controls_linux_register_window fixture_register
# define ft_dumb_controls_linux_unregister_window fixture_unregister
# define ft_dumb_platform_control_is_down fixture_down
# define ft_dumb_platform_mouse_delta fixture_delta
# define ft_dumb_platform_poll_x11 fixture_poll
# include "../../Modules/System/Compatebility/system_Compatebility_dumb_controls_linux_x11.cpp"
# undef ft_dumb_platform_poll_x11
# undef ft_dumb_platform_mouse_delta
# undef ft_dumb_platform_control_is_down
# undef ft_dumb_controls_linux_unregister_window
# undef ft_dumb_controls_linux_register_window
# undef ft_dumb_controls_get_mouse_captured
# undef ft_dumb_controls_get_keyboard_layout
# undef XFlush
# undef XTranslateCoordinates
# undef XWarpPointer
# undef XGetWindowAttributes
# undef XQueryPointer
# undef XKeysymToKeycode
# undef XQueryKeymap
# undef XOpenDisplay
# undef DefaultRootWindow

static void reset_x11()
{
    sample = x11_sample{};
    fixture_register(display_token, 74);
}

// CIN-14
FT_TEST(test_cmp_controls_x11_missing_display)
{
    reset_x11();
    fixture_unregister(74);
    ft_bool down[FT_DUMB_CONTROL_COUNT];
    std::memset(down, 1, sizeof(down));
    ft_dumb_mouse_delta delta{7, 8};
    fixture_poll(down, &delta);
    uint32_t index = 0;
    while (index < FT_DUMB_CONTROL_COUNT)
    {
        FT_ASSERT_EQ(FT_FALSE, down[index]);
        ++index;
    }
    FT_ASSERT_EQ(0, delta.x);
    FT_ASSERT_EQ(0, delta.y);
    FT_ASSERT_EQ(1, sample.opens);
    FT_ASSERT_EQ(0, sample.maps);
    FT_ASSERT_EQ(0, sample.keys);
    FT_ASSERT_EQ(0, sample.pointers);
    FT_ASSERT_EQ(FT_TRUE, sample.valid);
    return (1);
}

// CIN-15
FT_TEST(test_cmp_controls_x11_aggregate_sample)
{
    reset_x11();
    ft_bool down[FT_DUMB_CONTROL_COUNT]{};
    ft_dumb_mouse_delta delta{};
    fixture_poll(down, &delta);
    FT_ASSERT_EQ(1, sample.maps);
    FT_ASSERT_EQ(1, sample.pointers);
    uint32_t index = 0;
    while (index < FT_DUMB_CONTROL_COUNT)
    {
        const ft_bool expected = index == FT_DUMB_CONTROL_UP || index == FT_DUMB_CONTROL_MOUSE_SECONDARY;
        FT_ASSERT_EQ(expected, down[index]);
        ++index;
    }
    FT_ASSERT_EQ(FT_TRUE, sample.valid);
    return (1);
}

// CIN-16
FT_TEST(test_cmp_controls_x11_unmapped_key)
{
    reset_x11();
    FT_ASSERT_EQ(FT_FALSE, fixture_down(FT_DUMB_CONTROL_JUMP));
    FT_ASSERT_EQ(1, sample.maps);
    FT_ASSERT_EQ(1, sample.keys);
    FT_ASSERT_EQ(0, sample.pointers);
    FT_ASSERT_EQ(FT_TRUE, sample.valid);
    return (1);
}

// CIN-17
FT_TEST(test_cmp_controls_x11_secondary_button)
{
    reset_x11();
    FT_ASSERT_EQ(FT_TRUE, fixture_down(FT_DUMB_CONTROL_MOUSE_SECONDARY));
    FT_ASSERT_EQ(0, sample.maps);
    FT_ASSERT_EQ(0, sample.keys);
    FT_ASSERT_EQ(1, sample.pointers);
    FT_ASSERT_EQ(FT_TRUE, sample.valid);
    return (1);
}

// CIN-18
FT_TEST(test_cmp_controls_x11_lost_pointer)
{
    reset_x11();
    (void)fixture_delta();
    sample.available = FT_FALSE;
    const auto failed = fixture_delta();
    FT_ASSERT_EQ(0, failed.x);
    FT_ASSERT_EQ(0, failed.y);
    sample.available = FT_TRUE;
    sample.x = 91;
    sample.y = 77;
    const auto next = fixture_delta();
    FT_ASSERT_EQ(0, next.x);
    FT_ASSERT_EQ(0, next.y);
    FT_ASSERT_EQ(3, sample.pointers);
    FT_ASSERT_EQ(FT_TRUE, sample.valid);
    return (1);
}

// CIN-19
FT_TEST(test_cmp_controls_x11_uncaptured_movement)
{
    reset_x11();
    (void)fixture_delta();
    sample.x = 31;
    sample.y = 23;
    const auto delta = fixture_delta();
    FT_ASSERT_EQ(6, delta.x);
    FT_ASSERT_EQ(-7, delta.y);
    FT_ASSERT_EQ(0, sample.attributes);
    FT_ASSERT_EQ(0, sample.warps);
    FT_ASSERT_EQ(FT_TRUE, sample.valid);
    return (1);
}

// CIN-20
FT_TEST(test_cmp_controls_x11_missing_window_size)
{
    reset_x11();
    sample.captured = FT_TRUE;
    sample.sized = FT_FALSE;
    (void)fixture_delta();
    sample.x = 18;
    sample.y = 42;
    const auto delta = fixture_delta();
    FT_ASSERT_EQ(-7, delta.x);
    FT_ASSERT_EQ(12, delta.y);
    FT_ASSERT_EQ(2, sample.attributes);
    FT_ASSERT_EQ(0, sample.warps);
    FT_ASSERT_EQ(0, sample.translated);
    FT_ASSERT_EQ(FT_TRUE, sample.valid);
    return (1);
}

// CIN-21
FT_TEST(test_cmp_controls_x11_translated_baseline)
{
    reset_x11();
    sample.captured = FT_TRUE;
    (void)fixture_delta();
    sample.x = 145;
    sample.y = 214;
    const auto delta = fixture_delta();
    FT_ASSERT_EQ(5, delta.x);
    FT_ASSERT_EQ(-6, delta.y);
    FT_ASSERT_EQ(2, sample.warps);
    FT_ASSERT_EQ(2, sample.translated);
    FT_ASSERT_EQ(2, sample.flushes);
    FT_ASSERT_EQ(FT_TRUE, sample.valid);
    return (1);
}

// CIN-22
FT_TEST(test_cmp_controls_x11_unrelated_window)
{
    reset_x11();
    sample.captured = FT_TRUE;
    fixture_unregister(75);
    (void)fixture_delta();
    FT_ASSERT_EQ(0, sample.opens);
    FT_ASSERT_EQ(1, sample.pointers);
    FT_ASSERT_EQ(1, sample.attributes);
    FT_ASSERT_EQ(1, sample.warps);
    FT_ASSERT_EQ(FT_TRUE, sample.valid);
    return (1);
}
#endif
