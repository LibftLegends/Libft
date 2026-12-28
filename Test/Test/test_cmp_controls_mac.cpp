#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Compatebility/compatebility_dumb_controls_internal.hpp"
#if defined(__APPLE__)
# include <ApplicationServices/ApplicationServices.h>

namespace
{
struct mac_sample
{
    int32_t events = 0;
    int32_t releases = 0;
    int32_t warps = 0;
    int32_t keys = 0;
    CGKeyCode code = 0;
    CGPoint position{140, 220};
    CGPoint warped{};
    ft_bool available = FT_FALSE;
    ft_bool valid = FT_TRUE;
};
static mac_sample mac;

static CGEventRef fixture_event()
{
    ++mac.events;
    if (!mac.available)
        return (ft_nullptr);
    return (reinterpret_cast<CGEventRef>(&mac));
}

static void fixture_release(CGEventRef event)
{
    if (event != reinterpret_cast<CGEventRef>(&mac))
        mac.valid = FT_FALSE;
    ++mac.releases;
}

static void fixture_warp(CGPoint point)
{
    ++mac.warps;
    mac.warped = point;
}

static int32_t fixture_key(CGKeyCode key)
{
    ++mac.keys;
    mac.code = key;
    return (0);
}
}

# define CGEventSourceKeyState(source, key) fixture_key(key)
# define CGEventSourceButtonState(source, button) 0
# define CGEventCreate(source) fixture_event()
# define CGEventGetLocation(event) mac.position
# define CFRelease(event) fixture_release(event)
# define CGDisplayBounds(display) CGRectMake(100, 200, 80, 40)
# define CGAssociateMouseAndMouseCursorPosition(state) ((void)0)
# define CGWarpMouseCursorPosition(point) fixture_warp(point)
# define ft_dumb_controls_get_keyboard_layout() FT_DUMB_KEYBOARD_LAYOUT_QWERTY
# define ft_dumb_controls_get_mouse_captured() FT_TRUE
# define ft_dumb_platform_control_is_down fixture_mac_down
# define ft_dumb_platform_mouse_delta fixture_mac_delta
# include "../../Modules/System/Compatebility/system_Compatebility_dumb_controls_platform_macos.mm"
# undef ft_dumb_platform_mouse_delta
# undef ft_dumb_platform_control_is_down
# undef ft_dumb_controls_get_mouse_captured
# undef ft_dumb_controls_get_keyboard_layout
# undef CGWarpMouseCursorPosition
# undef CGAssociateMouseAndMouseCursorPosition
# undef CGDisplayBounds
# undef CFRelease
# undef CGEventGetLocation
# undef CGEventCreate
# undef CGEventSourceButtonState
# undef CGEventSourceKeyState

static void reset_mac_sample()
{
    mac = mac_sample{};
    (void)fixture_mac_delta();
    mac.events = 0;
    mac.available = FT_TRUE;
}

// CIN-23
FT_TEST(test_cmp_controls_mac_failed_event)
{
    reset_mac_sample();
    (void)fixture_mac_delta();
    mac.available = FT_FALSE;
    const auto failed = fixture_mac_delta();
    FT_ASSERT_EQ(0, failed.x);
    FT_ASSERT_EQ(0, failed.y);
    mac.available = FT_TRUE;
    mac.position = {155, 201};
    const auto next = fixture_mac_delta();
    FT_ASSERT_EQ(0, next.x);
    FT_ASSERT_EQ(0, next.y);
    FT_ASSERT_EQ(3, mac.events);
    FT_ASSERT_EQ(2, mac.releases);
    FT_ASSERT_EQ(FT_TRUE, mac.valid);
    return (1);
}

// CIN-24
FT_TEST(test_cmp_controls_mac_centered_event)
{
    reset_mac_sample();
    const auto delta = fixture_mac_delta();
    FT_ASSERT_EQ(0, delta.x);
    FT_ASSERT_EQ(0, delta.y);
    FT_ASSERT_EQ(1, mac.events);
    FT_ASSERT_EQ(1, mac.releases);
    FT_ASSERT_EQ(0, mac.warps);
    FT_ASSERT_EQ(FT_TRUE, mac.valid);
    return (1);
}

// CIN-25
FT_TEST(test_cmp_controls_mac_offset_event)
{
    reset_mac_sample();
    (void)fixture_mac_delta();
    mac.position = {151, 213};
    const auto delta = fixture_mac_delta();
    FT_ASSERT_EQ(11, delta.x);
    FT_ASSERT_EQ(-7, delta.y);
    FT_ASSERT_EQ(1, mac.warps);
    FT_ASSERT_EQ(140, mac.warped.x);
    FT_ASSERT_EQ(220, mac.warped.y);
    FT_ASSERT_EQ(2, mac.releases);
    FT_ASSERT_EQ(FT_TRUE, mac.valid);
    return (1);
}

// CIN-26
FT_TEST(test_cmp_controls_mac_single_key)
{
    reset_mac_sample();
    FT_ASSERT_EQ(FT_FALSE, fixture_mac_down(FT_DUMB_CONTROL_JUMP));
    FT_ASSERT_EQ(1, mac.keys);
    FT_ASSERT_EQ(49U, mac.code);
    FT_ASSERT_EQ(FT_TRUE, mac.valid);
    return (1);
}
#endif
