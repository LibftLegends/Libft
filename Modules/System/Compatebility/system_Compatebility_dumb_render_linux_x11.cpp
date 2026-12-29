#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#if !defined(_WIN32) && !defined(__APPLE__)

#include "../../Backends/DUMB/dumb_render_internal.hpp"

#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/Xdbe.h>
#include <errno.h>
#include <new>
#include <stdlib.h>
#include <string.h>

void ft_dumb_controls_linux_register_window(void *display_pointer,
    unsigned long window_id);
void ft_dumb_controls_linux_unregister_window(unsigned long window_id);

static constexpr int32_t FRAMEBUFFER_BYTES_PER_PIXEL = sizeof(uint32_t);

struct ft_render_x11_state
{
    Display             *display;
    int32_t             screen;
    Window              window;
    GC                  graphics_context;

    XImage              *image;
    int32_t             width;
    int32_t             height;

    int32_t             pending_width;
    int32_t             pending_height;
    ft_bool             is_fullscreen;
    ft_bool             has_back_buffer;
    XdbeBackBuffer      back_buffer;

    Atom                wm_delete_window;
    Atom                net_wm_state;
    Atom                net_wm_state_fullscreen;
};

static void ft_render_x11_setup_window_metadata(ft_render_x11_state *state,
    const char *title)
{
    char delete_window[] = "WM_DELETE_WINDOW";
    char window_state[] = "_NET_WM_STATE";
    char fullscreen[] = "_NET_WM_STATE_FULLSCREEN";
    char *names[] = {delete_window, window_state, fullscreen};
    Atom atoms[3] = {};
    if (XInternAtoms(state->display, names, 3, False, atoms) == 0)
    {
        atoms[0] = XInternAtom(state->display, delete_window, False);
        atoms[1] = XInternAtom(state->display, window_state, False);
        atoms[2] = XInternAtom(state->display, fullscreen, False);
    }
    state->wm_delete_window = atoms[0];
    state->net_wm_state = atoms[1];
    state->net_wm_state_fullscreen = atoms[2];
    XSetWMProtocols(state->display, state->window, &state->wm_delete_window, 1);
    XStoreName(state->display, state->window, title);
    return ;
}

static ft_render_platform_result ft_render_x11_create_image(
    ft_render_x11_state *state,
    ft_render_framebuffer *out_framebuffer
)
{
    int32_t             bytes_per_row;
    char                *data;

    bytes_per_row = state->width * FRAMEBUFFER_BYTES_PER_PIXEL;
    data = static_cast<char *>(malloc(static_cast<ft_size_t>(bytes_per_row)
        * static_cast<ft_size_t>(state->height)));
    if (data == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_NO_MEMORY, 0 });
    }
    state->image = XCreateImage(
        state->display,
        DefaultVisual(state->display, state->screen),
        24,
        ZPixmap,
        0,
        data,
        static_cast<uint32_t>(state->width),
        static_cast<uint32_t>(state->height),
        32,
        bytes_per_row
    );
    if (state->image == NULL)
    {
        free(data);
        return ((ft_render_platform_result){ FT_ERR_INITIALIZATION_FAILED, errno });
    }
    out_framebuffer->width = state->width;
    out_framebuffer->height = state->height;
    out_framebuffer->pixels = reinterpret_cast<uint32_t *>(state->image->data);
    return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
}

static ft_render_platform_result ft_render_x11_create_software_window(
    ft_render_x11_state *state,
    ft_render_framebuffer *out_framebuffer,
    const ft_render_window_desc &desc
)
{
    long                    event_mask;
    ft_render_platform_result img_result;
    int32_t                 dbe_major_version;
    int32_t                 dbe_minor_version;

    event_mask = ExposureMask | StructureNotifyMask | ButtonPressMask;
    state->window = XCreateSimpleWindow(
        state->display,
        RootWindow(state->display, state->screen),
        0,
        0,
        static_cast<uint32_t>(state->width),
        static_cast<uint32_t>(state->height),
        1,
        BlackPixel(state->display, state->screen),
        WhitePixel(state->display, state->screen)
    );
    if (state->window == 0)
    {
        return ((ft_render_platform_result){ FT_ERR_INITIALIZATION_FAILED, errno });
    }
    XSelectInput(state->display, state->window, event_mask);
    ft_render_x11_setup_window_metadata(state, desc.title);
    XMapWindow(state->display, state->window);
    state->graphics_context = XCreateGC(state->display, state->window, 0, NULL);
    if (state->graphics_context == NULL)
    {
        XDestroyWindow(state->display, state->window);
        state->window = 0;
        return ((ft_render_platform_result){ FT_ERR_INITIALIZATION_FAILED, errno });
    }
    state->has_back_buffer = FT_FALSE;
    state->back_buffer = 0;
    if (XdbeQueryExtension(state->display, &dbe_major_version,
            &dbe_minor_version) != 0)
    {
        state->back_buffer = XdbeAllocateBackBufferName(state->display,
            state->window, XdbeUndefined);
        if (state->back_buffer != 0)
        {
            state->has_back_buffer = FT_TRUE;
        }
    }
    img_result = ft_render_x11_create_image(state, out_framebuffer);
    if (img_result.error_code != FT_ERR_SUCCESS)
    {
        if (state->has_back_buffer == FT_TRUE)
        {
            XdbeDeallocateBackBufferName(state->display, state->back_buffer);
            state->back_buffer = 0;
            state->has_back_buffer = FT_FALSE;
        }
        XFreeGC(state->display, state->graphics_context);
        state->graphics_context = NULL;
        XDestroyWindow(state->display, state->window);
        state->window = 0;
        return (img_result);
    }
    return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
}

ft_render_platform_result ft_render_platform_get_primary_screen_size(
    ft_render_screen_size *out_size)
{
    Display             *display;
    int32_t             screen;

    if (out_size == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_INVALID_ARGUMENT, 0 });
    }
    out_size->width = 0;
    out_size->height = 0;
    display = XOpenDisplay(NULL);
    if (display == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_INITIALIZATION_FAILED, errno });
    }
    screen = DefaultScreen(display);
    out_size->width = DisplayWidth(display, screen);
    out_size->height = DisplayHeight(display, screen);
    XCloseDisplay(display);
    if (out_size->width <= 0 || out_size->height <= 0)
    {
        return ((ft_render_platform_result){ FT_ERR_INITIALIZATION_FAILED, errno });
    }
    return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
}

ft_render_platform_result ft_render_platform_create_window(
    void **out_platform_state,
    ft_render_framebuffer *out_framebuffer,
    const ft_render_window_desc &desc
)
{
    ft_render_x11_state      *state;
    ft_render_platform_result create_result;

    if (out_platform_state == NULL || out_framebuffer == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_INVALID_ARGUMENT, 0 });
    }
    if (desc.width <= 0 || desc.height <= 0)
        return (ft_render_platform_result{FT_ERR_INVALID_ARGUMENT, 0});
    const ft_size_t width = static_cast<ft_size_t>(desc.width);
    const ft_size_t height = static_cast<ft_size_t>(desc.height);
    if (width > FT_INT32_MAX / FRAMEBUFFER_BYTES_PER_PIXEL
        || height > FT_SYSTEM_SIZE_MAX / (width * FRAMEBUFFER_BYTES_PER_PIXEL))
        return (ft_render_platform_result{FT_ERR_OUT_OF_RANGE, 0});
    state = static_cast<ft_render_x11_state *>(calloc(1,
        sizeof(ft_render_x11_state)));
    if (state == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_NO_MEMORY, 0 });
    }
    state->display = XOpenDisplay(NULL);
    if (state->display == NULL)
    {
        free(state);
        return ((ft_render_platform_result){ FT_ERR_INITIALIZATION_FAILED, errno });
    }
    state->screen = DefaultScreen(state->display);
    state->width = desc.width;
    state->height = desc.height;
    state->pending_width = desc.width;
    state->pending_height = desc.height;
    state->is_fullscreen = FT_FALSE;
    create_result = ft_render_x11_create_software_window(state, out_framebuffer,
        desc);
    if (create_result.error_code != FT_ERR_SUCCESS)
    {
        XCloseDisplay(state->display);
        free(state);
        return (create_result);
    }
    *out_platform_state = state;
    ft_dumb_controls_linux_register_window(state->display,
        state->window);
    return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
}

static void ft_render_x11_release_image(XImage *image)
{
    if (image != nullptr)
    {
        if (image->data != nullptr)
            free(image->data);
        image->data = nullptr;
        XDestroyImage(image);
    }
    return ;
}

ft_render_platform_result ft_render_platform_destroy_window(
    void **platform_state,
    ft_render_framebuffer *framebuffer
)
{
    ft_render_x11_state      *state;

    if (platform_state == NULL || *platform_state == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
    }
    state = static_cast<ft_render_x11_state *>(*platform_state);
    ft_render_x11_release_image(state->image);
    if (state->has_back_buffer == FT_TRUE)
    {
        XdbeDeallocateBackBufferName(state->display, state->back_buffer);
        state->back_buffer = 0;
        state->has_back_buffer = FT_FALSE;
    }
    if (state->graphics_context != NULL)
    {
        XFreeGC(state->display, state->graphics_context);
        state->graphics_context = NULL;
    }
    if (state->window != 0)
    {
        ft_dumb_controls_linux_unregister_window(
            state->window);
        XDestroyWindow(state->display, state->window);
        state->window = 0;
    }
    XCloseDisplay(state->display);
    free(state);
    *platform_state = NULL;
    if (framebuffer != NULL)
    {
        framebuffer->width = 0;
        framebuffer->height = 0;
        framebuffer->pixels = NULL;
    }
    return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
}

static ft_render_platform_result ft_render_x11_resize(ft_render_x11_state *state,
    ft_render_framebuffer *framebuffer, ft_render_depth_buffer *depth_buffer)
{
    const int32_t width = state->pending_width;
    const int32_t height = state->pending_height;

    if (width <= 0 || height <= 0 || (width == state->width && height == state->height))
        return (ft_render_platform_result{FT_ERR_SUCCESS, 0});
    const ft_size_t columns = static_cast<ft_size_t>(width);
    const ft_size_t rows = static_cast<ft_size_t>(height);

    if (columns > FT_INT32_MAX / FRAMEBUFFER_BYTES_PER_PIXEL
        || rows > FT_SYSTEM_SIZE_MAX / (columns * FRAMEBUFFER_BYTES_PER_PIXEL))
        return (ft_render_platform_result{FT_ERR_OUT_OF_RANGE, 0});
    ft_render_x11_state replacement = *state;
    ft_render_framebuffer color = {};

    replacement.width = width;
    replacement.height = height;
    replacement.image = nullptr;
    const ft_render_platform_result result = ft_render_x11_create_image(&replacement, &color);

    if (result.error_code != FT_ERR_SUCCESS)
        return (result);
    uint8_t *depth = new (std::nothrow) uint8_t[columns * rows]();

    if (depth == nullptr)
    {
        ft_render_x11_release_image(replacement.image);
        return (ft_render_platform_result{FT_ERR_NO_MEMORY, 0});
    }
    memset(color.pixels, 0, columns * rows * FRAMEBUFFER_BYTES_PER_PIXEL);
    ft_render_x11_release_image(state->image);
    delete[] depth_buffer->values;
    state->width = width;
    state->height = height;
    state->image = replacement.image;
    *framebuffer = color;
    *depth_buffer = {width, height, depth};
    return (result);
}

ft_render_platform_result ft_render_platform_poll_events(
    void *platform_state,
    ft_bool *out_should_close,
    ft_render_framebuffer *framebuffer,
    ft_render_depth_buffer *depth_buffer,
    ft_render_click &click
)
{
    ft_render_x11_state      *state;
    XEvent                   event;

    if (platform_state == NULL || out_should_close == NULL
        || framebuffer == nullptr || depth_buffer == nullptr)
    {
        return ((ft_render_platform_result){ FT_ERR_INVALID_ARGUMENT, 0 });
    }
    state = static_cast<ft_render_x11_state *>(platform_state);
    *out_should_close = FT_FALSE;
    int32_t pending = XPending(state->display);
    while (pending > 0)
    {
        while (pending > 0)
        {
            XNextEvent(state->display, &event);
            if (event.type == ClientMessage && static_cast<Atom>(event.xclient.data.l[0])
                    == state->wm_delete_window)
                *out_should_close = FT_TRUE;
            if (event.type == ButtonPress && event.xbutton.window == state->window
                && event.xbutton.button == Button1 && !click.pressed)
            {
                if (event.xbutton.x >= 0 && event.xbutton.x < state->pending_width
                    && event.xbutton.y >= 0 && event.xbutton.y < state->pending_height)
                    click = {FT_TRUE, event.xbutton.x, event.xbutton.y};
            }
            if (event.type == ConfigureNotify && event.xconfigure.window == state->window)
            {
                // A press on an older geometry must never activate a newly moved button.
                if (state->pending_width != event.xconfigure.width
                    || state->pending_height != event.xconfigure.height)
                    click = {};
                state->pending_width = event.xconfigure.width;
                state->pending_height = event.xconfigure.height;
            }
            --pending;
        }
        pending = XPending(state->display);
    }
    if (*out_should_close)
        return (ft_render_platform_result{FT_ERR_SUCCESS, 0});
    return (ft_render_x11_resize(state, framebuffer, depth_buffer));
}

static void ft_render_x11_present_software(ft_render_x11_state *state,
    ft_render_framebuffer *framebuffer, XImage *image)
{
    Drawable target_drawable;

    target_drawable = state->window;
    if (state->has_back_buffer == FT_TRUE)
    {
        target_drawable = state->back_buffer;
    }
    XPutImage(
        state->display,
        target_drawable,
        state->graphics_context,
        image,
        0,
        0,
        0,
        0,
        static_cast<uint32_t>(framebuffer->width),
        static_cast<uint32_t>(framebuffer->height)
    );
    if (state->has_back_buffer == FT_TRUE)
    {
        XdbeSwapInfo swap_info;

        swap_info.swap_window = state->window;
        swap_info.swap_action = XdbeUndefined;
        XdbeSwapBuffers(state->display, &swap_info, 1);
    }
    XFlush(state->display);
    return ;
}

ft_render_platform_result ft_render_platform_present(
    void *platform_state,
    ft_render_framebuffer *framebuffer,
    const ft_render_depth_buffer *depth_buffer,
    const uint32_t *source
)
{
    ft_render_x11_state      *state;

    (void)depth_buffer;

    if (platform_state == NULL || framebuffer == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_INVALID_ARGUMENT, 0 });
    }
    state = static_cast<ft_render_x11_state *>(platform_state);
    if (source == nullptr || state->image == nullptr || state->width != framebuffer->width
        || state->height != framebuffer->height)
        return (ft_render_platform_result{FT_ERR_INVALID_ARGUMENT, 0});
    if (source == framebuffer->pixels)
        ft_render_x11_present_software(state, framebuffer, state->image);
    else
    {
        // XPutImage consumes the pixels before returning. Only the local
        // descriptor borrows them, and Xlib declares its data field mutable.
        XImage borrowed = *state->image;

        borrowed.data = reinterpret_cast<char *>(const_cast<uint32_t *>(source));
        ft_render_x11_present_software(state, framebuffer, &borrowed);
    }
    return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
}

static void ft_render_x11_send_fullscreen_message(ft_render_x11_state *state,
    ft_bool enabled)
{
    XEvent event;

    memset(&event, 0, sizeof(event));
    event.xclient.type = ClientMessage;
    event.xclient.send_event = True;
    event.xclient.window = state->window;
    event.xclient.message_type = state->net_wm_state;
    event.xclient.format = 32;
    if (enabled == FT_TRUE)
    {
        event.xclient.data.l[0] = 1;
    }
    else
    {
        event.xclient.data.l[0] = 0;
    }
    event.xclient.data.l[1] = static_cast<int64_t>(
        state->net_wm_state_fullscreen);
    event.xclient.data.l[2] = 0;
    event.xclient.data.l[3] = 1;
    XSendEvent(
        state->display,
        DefaultRootWindow(state->display),
        False,
        SubstructureRedirectMask | SubstructureNotifyMask,
        &event
    );
    XFlush(state->display);
    return ;
}

ft_render_platform_result ft_render_platform_set_fullscreen(
    void *platform_state,
    ft_bool enabled
)
{
    ft_render_x11_state      *state;

    if (platform_state == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_INVALID_ARGUMENT, 0 });
    }
    state = static_cast<ft_render_x11_state *>(platform_state);
    if (enabled == FT_TRUE && state->is_fullscreen == FT_FALSE)
    {
        ft_render_x11_send_fullscreen_message(state, FT_TRUE);
        state->is_fullscreen = FT_TRUE;
    }
    else if (enabled == FT_FALSE && state->is_fullscreen == FT_TRUE)
    {
        ft_render_x11_send_fullscreen_message(state, FT_FALSE);
        state->is_fullscreen = FT_FALSE;
    }
    return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
}

#endif
