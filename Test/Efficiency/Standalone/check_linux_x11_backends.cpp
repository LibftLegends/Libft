#include "../../../Modules/DUMB/controls.hpp"
#include "../../../Modules/DUMB/render_window.hpp"
#include "../../../Modules/GPGR/ft_gpu_window.hpp"
#include <GL/gl.h>
#include <GL/glx.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/XTest.h>
#include <X11/keysym.h>
#include <chrono>
#include <cstdio>
#include <memory>
#include <thread>
#include <type_traits>

static void wait_for_x11()
{
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
    return ;
}

static Window find_window(Display *display, const char *title)
{
    uint32_t attempt = 0;
    while (attempt++ < 100U)
    {
        Window root;
        Window parent;
        Window *children = ft_nullptr;
        uint32_t child_count = 0;
        if (XQueryTree(display, DefaultRootWindow(display), &root, &parent,
                &children, &child_count) == 0)
            return (0);
        Window found = 0;
        uint32_t index = 0;
        while (index < child_count && found == 0)
        {
            char *name = ft_nullptr;
            if (XFetchName(display, children[index], &name) != 0 && name != ft_nullptr)
            {
                if (ft_strcmp(name, title) == 0)
                    found = children[index];
                XFree(name);
            }
            ++index;
        }
        if (children != ft_nullptr)
            XFree(children);
        if (found != 0)
            return (found);
        wait_for_x11();
    }
    return (0);
}

static ft_bool pixel_was_presented(Display *display, Window window, uint32_t color)
{
    uint32_t attempt = 0;
    while (attempt++ < 100U)
    {
        XWindowAttributes attributes;
        if (XGetWindowAttributes(display, window, &attributes) != 0
            && attributes.map_state == IsViewable)
        {
            XImage *image = XGetImage(display, window, 12, 12, 1, 1, AllPlanes, ZPixmap);
            if (image != ft_nullptr)
            {
                const auto pixel = XGetPixel(image, 0, 0);
                XDestroyImage(image);
                if ((pixel & 0x00ffffffU) == color)
                    return (FT_TRUE);
            }
        }
        wait_for_x11();
    }
    return (FT_FALSE);
}

static ft_bool request_close(Display *display, Window window)
{
    XEvent event{};
    event.xclient.type = ClientMessage;
    event.xclient.display = display;
    event.xclient.window = window;
    event.xclient.message_type = XInternAtom(display, "WM_PROTOCOLS", False);
    event.xclient.format = 32;
    event.xclient.data.l[0] = ft_platform_cast<std::make_signed_t<Atom>>(
        XInternAtom(display, "WM_DELETE_WINDOW", False));
    const auto sent = XSendEvent(display, window, False, NoEventMask, &event);
    XSync(display, False);
    return (sent != 0);
}

static ft_bool check_controls(Display *display, Window window)
{
    ft_dumb_controls_set_mouse_captured(FT_FALSE);
    ft_dumb_controls_set_keyboard_layout(FT_DUMB_KEYBOARD_LAYOUT_QWERTY);
    XSetInputFocus(display, window, RevertToParent, CurrentTime);
    XWarpPointer(display, None, window, 0, 0, 0, 0, 15, 15);
    XSync(display, False);
    ft_dumb_controls_poll();
    const KeyCode up_key = XKeysymToKeycode(display, XK_w);
    if (up_key == 0 || XTestFakeKeyEvent(display, up_key, True, CurrentTime) == 0
        || XTestFakeButtonEvent(display, Button1, True, CurrentTime) == 0)
        return (FT_FALSE);
    XWarpPointer(display, None, window, 0, 0, 0, 0, 26, 19);
    XSync(display, False);
    ft_dumb_controls_poll();
    const ft_dumb_mouse_delta delta = ft_dumb_controls_mouse_delta();
    const ft_bool pressed = ft_dumb_control_was_pressed(FT_DUMB_CONTROL_UP)
        && ft_dumb_control_was_pressed(FT_DUMB_CONTROL_MOUSE_PRIMARY)
        && delta.x == 11 && delta.y == 4;
    ft_dumb_controls_poll();
    const ft_bool held = ft_dumb_control_is_down(FT_DUMB_CONTROL_UP)
        && !ft_dumb_control_was_pressed(FT_DUMB_CONTROL_UP);
    XTestFakeKeyEvent(display, up_key, False, CurrentTime);
    XTestFakeButtonEvent(display, Button1, False, CurrentTime);
    XSync(display, False);
    ft_dumb_controls_poll();
    const ft_bool released = !ft_dumb_control_is_down(FT_DUMB_CONTROL_UP)
        && !ft_dumb_control_is_down(FT_DUMB_CONTROL_MOUSE_PRIMARY);
    ft_dumb_controls_set_mouse_captured(FT_TRUE);
    ft_dumb_controls_poll();
    XWarpPointer(display, None, window, 0, 0, 0, 0, 52, 28);
    XSync(display, False);
    ft_dumb_controls_poll();
    const ft_dumb_mouse_delta captured_delta = ft_dumb_controls_mouse_delta();
    ft_dumb_controls_poll();
    const ft_dumb_mouse_delta centered_delta = ft_dumb_controls_mouse_delta();
    ft_dumb_controls_set_mouse_captured(FT_FALSE);
    return (pressed && held && released && captured_delta.x == 4
        && captured_delta.y == -4 && centered_delta.x == 0 && centered_delta.y == 0);
}

static int32_t check_software_window(Display *display)
{
    constexpr uint32_t CLEAR_COLOR = 0x00336699U;
    const ft_render_window_desc description{96, 64, "Libft X11 software audit",
        FT_RENDER_WINDOW_FLAG_NONE};
    ft_render_window window;
    if (window.initialize() != FT_ERR_SUCCESS || window.initialize(description) != FT_ERR_SUCCESS
        || window.clear(CLEAR_COLOR) != FT_ERR_SUCCESS || window.present() != FT_ERR_SUCCESS)
        return (1);
    const Window native_window = find_window(display, description.title);
    if (native_window == 0 || !pixel_was_presented(display, native_window, CLEAR_COLOR))
        return (2);
    if (!check_controls(display, native_window))
        return (3);
    if (!request_close(display, native_window) || window.poll_events() != FT_ERR_SUCCESS
        || !window.should_close())
        return (4);
    return (0);
}

static int32_t check_glx_window(Display *display)
{
    constexpr char TITLE[] = "Libft X11 GLX audit";
    std::unique_ptr<ft_gpu_window> window(ft_gpu_window::create());
    if (!window || !window->initialize(TITLE, 96, 64, FT_FALSE)
        || glXGetCurrentContext() == ft_nullptr)
        return (5);
    const Window native_window = find_window(display, TITLE);
    if (native_window == 0)
        return (6);
    glClear(GL_COLOR_BUFFER_BIT);
    window->swap_buffers();
    if (glGetError() != GL_NO_ERROR)
        return (7);
    XResizeWindow(display, native_window, 112, 80);
    XSync(display, False);
    window->poll_events();
    if (window->get_width() != 112 || window->get_height() != 80)
        return (8);
    if (!request_close(display, native_window))
        return (9);
    window->poll_events();
    if (!window->should_close() || window->destroy() != FT_ERR_SUCCESS)
        return (10);
    if (glXGetCurrentContext() != ft_nullptr)
        return (11);
    return (0);
}

int main(int argument_count, char **arguments)
{
    const ft_bool software_only = argument_count == 2 && ft_strcmp(arguments[1], "software") == 0;
    const ft_bool glx_only = argument_count == 2 && ft_strcmp(arguments[1], "glx") == 0;
    if (argument_count != 1 && !software_only && !glx_only)
    {
        std::fputs("Expected software or glx\n", stderr);
        return (12);
    }
    std::unique_ptr<Display, int32_t (*)(Display *)> display(XOpenDisplay(ft_nullptr), XCloseDisplay);
    if (!display)
    {
        std::fputs("Failed to open the private X11 display\n", stderr);
        return (12);
    }
    int32_t result = 0;
    if (!glx_only)
    {
        result = check_software_window(display.get());
        if (result == 0)
            std::puts("Native X11 software pixels, keyboard and mouse state, and close events passed");
    }
    if (!software_only && result == 0)
    {
        result = check_glx_window(display.get());
        if (result == 0)
            std::puts("Native GLX resize, swap, and context teardown passed");
    }
    if (result != 0)
        std::fprintf(stderr, "X11 audit check failed at stage %d\n", result);
    return (result);
}
