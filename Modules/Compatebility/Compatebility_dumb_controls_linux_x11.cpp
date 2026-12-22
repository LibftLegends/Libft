#if !defined(_WIN32) && !defined(__APPLE__)

#include "compatebility_dumb_controls_internal.hpp"

#include "../Basic/class_nullptr.hpp"
#include <X11/Xlib.h>
#include <X11/keysym.h>
#ifdef DEBUG
# include <cstdio>
#endif

static Display *g_dumb_controls_linux_display = ft_nullptr;
static Window g_dumb_controls_linux_window = 0;
static ft_bool g_dumb_controls_linux_has_previous_mouse_position = FT_FALSE;
static int32_t g_dumb_controls_linux_previous_mouse_x = 0;
static int32_t g_dumb_controls_linux_previous_mouse_y = 0;

void ft_dumb_controls_linux_register_window(void *display_pointer,
    unsigned long window_id)
{
    g_dumb_controls_linux_display = static_cast<Display *>(display_pointer);
    g_dumb_controls_linux_window = window_id;
    g_dumb_controls_linux_has_previous_mouse_position = FT_FALSE;
    g_dumb_controls_linux_previous_mouse_x = 0;
    g_dumb_controls_linux_previous_mouse_y = 0;
}

void ft_dumb_controls_linux_unregister_window(unsigned long window_id)
{
    if (g_dumb_controls_linux_window == window_id)
    {
        g_dumb_controls_linux_window = 0;
        g_dumb_controls_linux_display = ft_nullptr;
        g_dumb_controls_linux_has_previous_mouse_position = FT_FALSE;
        g_dumb_controls_linux_previous_mouse_x = 0;
        g_dumb_controls_linux_previous_mouse_y = 0;
    }
}

static Display *dumb_controls_linux_input_display(void)
{
    if (g_dumb_controls_linux_display != ft_nullptr)
        return (g_dumb_controls_linux_display);
    static Display *fallback_display = ft_nullptr;
    if (fallback_display == ft_nullptr)
        fallback_display = XOpenDisplay(ft_nullptr);
    return (fallback_display);
}

static ft_bool dumb_controls_linux_symbol_is_down(Display *display_pointer,
    const char (&key_states)[32], KeySym symbol)
{
    const uint32_t key_code = XKeysymToKeycode(display_pointer, symbol);
    return (key_code != 0U && (key_states[key_code / 8U] & (1U << (key_code % 8U))) != 0);
}

static ft_bool dumb_controls_linux_key_is_down(Display *display_pointer,
    const char (&key_states)[32], KeySym primary, KeySym secondary)
{
    return (dumb_controls_linux_symbol_is_down(display_pointer, key_states, primary)
        || (secondary != NoSymbol
            && dumb_controls_linux_symbol_is_down(display_pointer, key_states, secondary)));
}

struct dumb_controls_linux_pointer_sample
{
    int32_t root_x;
    int32_t root_y;
    unsigned int buttons;
};

static ft_bool dumb_controls_linux_query_pointer(Display *display_pointer,
    dumb_controls_linux_pointer_sample &sample)
{
    Window root_window;
    Window child_window;
    int window_x;
    int window_y;

    return (XQueryPointer(display_pointer, DefaultRootWindow(display_pointer),
        &root_window, &child_window, &sample.root_x, &sample.root_y,
        &window_x, &window_y, &sample.buttons) != 0);
}

static uint32_t dumb_controls_linux_button_mask(ft_dumb_control control)
{
    if (control == FT_DUMB_CONTROL_MOUSE_PRIMARY)
        return (Button1Mask);
    if (control == FT_DUMB_CONTROL_MOUSE_SECONDARY)
        return (Button3Mask);
    if (control == FT_DUMB_CONTROL_MOUSE_TERTIARY)
        return (Button2Mask);
    return (0U);
}

static ft_bool dumb_controls_linux_keyboard_control(Display *display_pointer,
    const char (&key_states)[32], ft_dumb_keyboard_layout layout, ft_dumb_control control)
{
    if (control == FT_DUMB_CONTROL_UP)
    {
        if (layout == FT_DUMB_KEYBOARD_LAYOUT_AZERTY)
            return (dumb_controls_linux_key_is_down(display_pointer, key_states, XK_z, XK_Up));
        return (dumb_controls_linux_key_is_down(display_pointer, key_states, XK_w, XK_Up));
    }
    if (control == FT_DUMB_CONTROL_DOWN)
        return (dumb_controls_linux_key_is_down(display_pointer, key_states, XK_s, XK_Down));
    if (control == FT_DUMB_CONTROL_LEFT)
    {
        if (layout == FT_DUMB_KEYBOARD_LAYOUT_AZERTY)
            return (dumb_controls_linux_key_is_down(display_pointer, key_states, XK_q, XK_Left));
        return (dumb_controls_linux_key_is_down(display_pointer, key_states, XK_a, XK_Left));
    }
    if (control == FT_DUMB_CONTROL_RIGHT)
        return (dumb_controls_linux_key_is_down(display_pointer, key_states, XK_d, XK_Right));
    if (control == FT_DUMB_CONTROL_CONFIRM)
        return (dumb_controls_linux_key_is_down(display_pointer, key_states, XK_Return, NoSymbol));
    if (control == FT_DUMB_CONTROL_BACK)
        return (dumb_controls_linux_key_is_down(display_pointer, key_states, XK_Escape, NoSymbol));
    if (control == FT_DUMB_CONTROL_JUMP)
        return (dumb_controls_linux_key_is_down(display_pointer, key_states, XK_space, NoSymbol));
    if (control == FT_DUMB_CONTROL_BOOST)
        return (dumb_controls_linux_key_is_down(display_pointer, key_states, XK_b, XK_B));
    if (control == FT_DUMB_CONTROL_SETTINGS)
        return (dumb_controls_linux_key_is_down(display_pointer, key_states, XK_m, XK_M));
    if (control == FT_DUMB_CONTROL_PLAYER_LIST)
        return (dumb_controls_linux_key_is_down(display_pointer, key_states, XK_Tab, NoSymbol));
    if (control == FT_DUMB_CONTROL_INVENTORY)
        return (dumb_controls_linux_key_is_down(display_pointer, key_states, XK_e, XK_E));
    return (FT_FALSE);
}

static ft_dumb_mouse_delta dumb_controls_linux_mouse_delta(
    const dumb_controls_linux_pointer_sample &pointer)
{
    ft_dumb_mouse_delta delta = {0, 0};
    const int32_t current_mouse_x = pointer.root_x;
    const int32_t current_mouse_y = pointer.root_y;
    if (g_dumb_controls_linux_has_previous_mouse_position == FT_TRUE)
    {
        delta.x = current_mouse_x - g_dumb_controls_linux_previous_mouse_x;
        delta.y = current_mouse_y - g_dumb_controls_linux_previous_mouse_y;
    }
    if (g_dumb_controls_linux_window != 0
        && ft_dumb_controls_get_mouse_captured() == FT_TRUE)
    {
        XWindowAttributes win_attrs;
        if (XGetWindowAttributes(g_dumb_controls_linux_display,
                g_dumb_controls_linux_window, &win_attrs) != 0)
        {
            int cx = win_attrs.width / 2;
            int cy = win_attrs.height / 2;
            XWarpPointer(g_dumb_controls_linux_display, None,
                g_dumb_controls_linux_window, 0, 0, 0, 0, cx, cy);
            XFlush(g_dumb_controls_linux_display);
            Window child_ret;
            int root_cx, root_cy;
            XTranslateCoordinates(g_dumb_controls_linux_display,
                g_dumb_controls_linux_window,
                DefaultRootWindow(g_dumb_controls_linux_display),
                cx, cy, &root_cx, &root_cy, &child_ret);
            g_dumb_controls_linux_previous_mouse_x = root_cx;
            g_dumb_controls_linux_previous_mouse_y = root_cy;
        }
        else
        {
            g_dumb_controls_linux_previous_mouse_x = current_mouse_x;
            g_dumb_controls_linux_previous_mouse_y = current_mouse_y;
        }
    }
    else
    {
        g_dumb_controls_linux_previous_mouse_x = current_mouse_x;
        g_dumb_controls_linux_previous_mouse_y = current_mouse_y;
    }
    g_dumb_controls_linux_has_previous_mouse_position = FT_TRUE;
    return (delta);
}

ft_bool ft_dumb_platform_control_is_down(ft_dumb_control control)
{
    Display *display_pointer = dumb_controls_linux_input_display();
    if (display_pointer == ft_nullptr)
        return (FT_FALSE);
    const uint32_t button_mask = dumb_controls_linux_button_mask(control);
    if (button_mask != 0U)
    {
        dumb_controls_linux_pointer_sample pointer;
        return (dumb_controls_linux_query_pointer(display_pointer, pointer)
            && (pointer.buttons & button_mask) != 0U);
    }
    char key_states[32] = {};
    XQueryKeymap(display_pointer, key_states);
    return (dumb_controls_linux_keyboard_control(display_pointer, key_states,
        ft_dumb_controls_get_keyboard_layout(), control));
}

static ft_dumb_mouse_delta dumb_controls_linux_sample_mouse_delta(
    const dumb_controls_linux_pointer_sample &pointer, ft_bool pointer_ready)
{
    if (g_dumb_controls_linux_display == ft_nullptr || g_dumb_controls_linux_window == 0)
    {
#ifdef DEBUG
        std::fprintf(stderr, "[mouse-debug] poll skipped display=%p window=%lu\n",
            static_cast<void *>(g_dumb_controls_linux_display), g_dumb_controls_linux_window);
#endif
        return (ft_dumb_mouse_delta{0, 0});
    }
    if (!pointer_ready)
    {
        g_dumb_controls_linux_has_previous_mouse_position = FT_FALSE;
#ifdef DEBUG
        std::fprintf(stderr, "[mouse-debug] poll failed\n");
#endif
        return (ft_dumb_mouse_delta{0, 0});
    }
    return (dumb_controls_linux_mouse_delta(pointer));
}

ft_dumb_mouse_delta ft_dumb_platform_mouse_delta(void)
{
    dumb_controls_linux_pointer_sample pointer{};
    const ft_bool pointer_ready = g_dumb_controls_linux_display != ft_nullptr
        && g_dumb_controls_linux_window != 0
        && dumb_controls_linux_query_pointer(g_dumb_controls_linux_display, pointer);
    return (dumb_controls_linux_sample_mouse_delta(pointer, pointer_ready));
}

void ft_dumb_platform_poll_x11(ft_bool *control_down, ft_dumb_mouse_delta *mouse_delta)
{
    Display *display_pointer = dumb_controls_linux_input_display();
    char key_states[32] = {};
    dumb_controls_linux_pointer_sample pointer{};
    ft_bool pointer_ready = FT_FALSE;
    if (display_pointer != ft_nullptr)
    {
        XQueryKeymap(display_pointer, key_states);
        pointer_ready = dumb_controls_linux_query_pointer(display_pointer, pointer);
    }
    const ft_dumb_keyboard_layout layout = ft_dumb_controls_get_keyboard_layout();
    uint32_t index_control = 0U;
    while (index_control < FT_DUMB_CONTROL_COUNT)
    {
        const ft_dumb_control control = static_cast<ft_dumb_control>(index_control);
        const uint32_t button_mask = dumb_controls_linux_button_mask(control);
        if (button_mask != 0U)
            control_down[index_control] = pointer_ready && (pointer.buttons & button_mask) != 0U;
        else
            control_down[index_control] = display_pointer != ft_nullptr
                && dumb_controls_linux_keyboard_control(display_pointer, key_states, layout, control);
        ++index_control;
    }
    if (mouse_delta != ft_nullptr)
        *mouse_delta = dumb_controls_linux_sample_mouse_delta(pointer, pointer_ready);
    return ;
}

#endif
