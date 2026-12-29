#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/DUMB/dumb_render_internal.hpp"
#include <cstring>
#if !defined(_WIN32) && !defined(__APPLE__)
# include <X11/Xlib.h>
# include <X11/Xutil.h>
# include <X11/extensions/Xdbe.h>
# include <cstdlib>
# include <stdlib.h>

namespace
{
struct x_script
{
    int32_t id = 0;
    void *state = ft_nullptr;
    void *pixels = ft_nullptr;
    XImage image{};
    XImage resized{};
    void *previous = nullptr;
    const XEvent *queued = nullptr;
    const uint32_t *external = nullptr;
    int32_t pending = 0;
    int32_t consumed = 0;
    int32_t polls = 0;
    ft_bool valid = FT_TRUE;
    char events[64]{};
    uint32_t count = 0;

    void record(char event, ft_bool correct = FT_TRUE)
    {
        if (!correct || count >= sizeof(events) - 1U)
            valid = FT_FALSE;
        else
            events[count++] = event;
    }
};
// The trace pairs acquisitions (upper case) with releases (lower case).
// A state, D display, W window, G context, B back buffer, P pixels, I image,
// R input registration, T image transfer, S swap, F flush.
static x_script x11;
static Display *display_id = reinterpret_cast<Display *>(&x11);
static GC graphics_id = reinterpret_cast<GC>(&x11.image);

static void *fake_state(ft_size_t count, ft_size_t size)
{
    x11.record('A');
    x11.state = std::calloc(count, size);
    return (x11.state);
}

static void *fake_pixels(ft_size_t size)
{
    x11.record('P', size == 48U);
    if (x11.id == 16)
        return (ft_nullptr);
    x11.previous = x11.pixels;
    x11.pixels = std::malloc(size);
    return (x11.pixels);
}

static void free_resource(void *ptr)
{
    if (ptr && ptr == x11.state)
    {
        x11.record('a');
        x11.state = ft_nullptr;
    }
    else if (ptr && ptr == x11.previous)
    {
        x11.record('p');
        x11.previous = nullptr;
    }
    else if (ptr && ptr == x11.pixels)
    {
        x11.record('p');
        x11.pixels = ft_nullptr;
    }
    else
    {
        x11.valid = FT_FALSE;
        return ;
    }
    std::free(ptr);
}

static Display *fake_display(const char *)
{
    x11.record('D');
    if (x11.id == 13)
        return (ft_nullptr);
    return (display_id);
}

static Window fake_window(Display *display, Window, int, int, unsigned int width,
    unsigned int height, unsigned int, unsigned long, unsigned long)
{
    x11.record('W', display == display_id && width == 4 && height == 3);
    if (x11.id == 14)
        return (0);
    return (42);
}

static int fake_atoms(Display *, char **names, int count, Bool, Atom *out)
{
    if (count != 3 || std::strcmp(names[0], "WM_DELETE_WINDOW") != 0)
        x11.valid = FT_FALSE;
    out[0] = 77;
    return (1);
}

static GC fake_gc(Display *display, Drawable window, unsigned long, XGCValues *)
{
    x11.record('G', display == display_id && window == 42);
    if (x11.id == 15)
        return (ft_nullptr);
    return (graphics_id);
}

static XdbeBackBuffer fake_back(Display *display, Window window, XdbeSwapAction)
{
    x11.record('B', display == display_id && window == 42);
    if (x11.id == 18)
        return (0);
    return (61);
}

static XImage *fake_image(Display *display, Visual *, unsigned int, int, int, char *pixels,
    unsigned int width, unsigned int height, int, int stride)
{
    if (x11.id == 21 && x11.previous != nullptr)
    {
        x11.record('I', width == 3 && height == 4 && stride == 12);
        x11.resized.data = pixels;
        return (&x11.resized);
    }
    x11.record('I', display == display_id && pixels == x11.pixels
        && width == 4 && height == 3 && stride == 16);
    if (x11.id == 17)
        return (ft_nullptr);
    x11.image.data = pixels;
    return (&x11.image);
}

static void fake_put(Display *display, Drawable target, GC gc, XImage *image,
    int, int, int, int, unsigned int width, unsigned int height)
{
    Drawable expected = 61;
    if (x11.id == 18)
        expected = 42;
    if (x11.external != nullptr)
    {
        x11.record('T', image != &x11.image && image->data == reinterpret_cast<const char *>(x11.external)
            && x11.image.data == x11.pixels && width == 4 && height == 3);
        return ;
    }
    x11.record('T', display == display_id && target == expected && gc == graphics_id
        && image == &x11.image && width == 4 && height == 3);
}

static int fake_pending(Display *display)
{
    ++x11.polls;
    if (display != display_id || x11.polls > 6)
    {
        x11.valid = FT_FALSE;
        return (0);
    }
    return (x11.pending);
}

static void fake_next(Display *display, XEvent *event)
{
    if (display != display_id || x11.pending <= 0)
        x11.valid = FT_FALSE;
    --x11.pending;
    if (x11.queued != nullptr)
    {
        *event = x11.queued[x11.consumed++];
        return ;
    }
    *event = XEvent{};
    event->xclient.window = 42;
    event->type = ClientMessage;
    event->xclient.data.l[0] = 76;
    if (x11.consumed == 1)
        event->type = Expose;
    if (x11.consumed == 2)
        event->xclient.data.l[0] = 77;
    if (x11.id == 21 || x11.id == 16)
    {
        event->type = ConfigureNotify;
        event->xconfigure.window = 42;
        event->xconfigure.width = 3;
        event->xconfigure.height = 4;
        if (x11.consumed == 0)
            event->xconfigure.width = 7;
    }
    ++x11.consumed;
}
}

void fixture_x_register(void *display, unsigned long window)
{
    x11.record('R', display == display_id && window == 42);
}

void fixture_x_unregister(unsigned long window)
{
    x11.record('r', window == 42);
}

# define calloc fake_state
# define malloc fake_pixels
# define free free_resource
# undef DefaultScreen
# define DefaultScreen(display) 0
# undef DefaultVisual
# define DefaultVisual(d, s) ft_nullptr
# undef RootWindow
# define RootWindow(d, s) 1UL
# undef BlackPixel
# define BlackPixel(d, s) 0UL
# undef WhitePixel
# define WhitePixel(d, s) 1UL
# define XOpenDisplay fake_display
# define XCreateSimpleWindow fake_window
# define XSelectInput(d, w, mask) ((void)(mask))
# define XInternAtoms fake_atoms
# define XInternAtom(...) 0UL
# define XSetWMProtocols(...) ((void)0)
# define XStoreName(d, w, title) ((void)(title))
# define XMapWindow(...) ((void)0)
# define XCreateGC fake_gc
# define XdbeQueryExtension(d, ma, mi) ((void)(ma), (void)(mi), 1)
# define XdbeAllocateBackBufferName fake_back
# define XCreateImage fake_image
# define XdbeDeallocateBackBufferName(d, b) x11.record('b', d == display_id && b == 61)
# define XFreeGC(d, gc) x11.record('g', d == display_id && gc == graphics_id)
# define XDestroyWindow(d, w) x11.record('w', d == display_id && w == 42)
# define XCloseDisplay(d) x11.record('d', d == display_id)
# undef XDestroyImage
# define XDestroyImage(im) x11.record('i', (im == &x11.image || im == &x11.resized) && !(im)->data)
# define ft_dumb_controls_linux_register_window fixture_x_register
# define ft_dumb_controls_linux_unregister_window fixture_x_unregister
# define XPutImage fake_put
# define XdbeSwapBuffers(d, info, n) x11.record('S', d == display_id && (info)->swap_window == 42 && n == 1)
# define XFlush(d) x11.record('F', d == display_id)
# define XPending fake_pending
# define XNextEvent fake_next
# define XSendEvent(d, w, prop, mask, ev) ((void)(ev))
# define ft_render_platform_create_window fixture_render_create_window
# define ft_render_platform_destroy_window fixture_render_destroy_window
# define ft_render_platform_get_primary_screen_size fixture_render_get_primary_screen_size
# define ft_render_platform_set_fullscreen fixture_render_set_fullscreen
# define ft_render_platform_poll_events fixture_render_poll_events
# define ft_render_platform_present fixture_render_present
# include "../../Modules/System/Compatebility/system_Compatebility_dumb_render_linux_x11.cpp"
# undef calloc
# undef malloc
# undef free
# undef DefaultScreen
# undef DefaultVisual
# undef RootWindow
# undef BlackPixel
# undef WhitePixel
# undef XOpenDisplay
# undef XCreateSimpleWindow
# undef XSelectInput
# undef XInternAtoms
# undef XInternAtom
# undef XSetWMProtocols
# undef XStoreName
# undef XMapWindow
# undef XCreateGC
# undef XdbeQueryExtension
# undef XdbeAllocateBackBufferName
# undef XCreateImage
# undef XdbeDeallocateBackBufferName
# undef XFreeGC
# undef XDestroyWindow
# undef XCloseDisplay
# undef XDestroyImage
# undef ft_dumb_controls_linux_register_window
# undef ft_dumb_controls_linux_unregister_window
# undef XPutImage
# undef XdbeSwapBuffers
# undef XFlush
# undef XPending
# undef XNextEvent
# undef XSendEvent
# undef ft_render_platform_create_window
# undef ft_render_platform_destroy_window
# undef ft_render_platform_get_primary_screen_size
# undef ft_render_platform_set_fullscreen
# undef ft_render_platform_poll_events
# undef ft_render_platform_present

// CRW-12
FT_TEST(test_cmp_render_x11_stride)
{
    x11 = x_script{};
    x11.id = 12;
    const ft_render_window_desc desc = {FT_INT32_MAX, 3, "fixture", 0};
    void *state = &x11;
    uint32_t sentinel = 0;
    ft_render_framebuffer frame = {91, 73, &sentinel};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, result.error_code);
    FT_ASSERT(state == &x11);
    FT_ASSERT(frame.pixels == &sentinel && frame.width == 91 && frame.height == 73);
    FT_ASSERT_EQ(0, std::strcmp("", x11.events));
    FT_ASSERT(x11.valid && !x11.state && !x11.pixels);
    return (1);
}

// CRW-13
FT_TEST(test_cmp_render_x11_display_failure)
{
    x11 = x_script{};
    x11.id = 13;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &x11;
    uint32_t sentinel = 0;
    ft_render_framebuffer frame = {91, 73, &sentinel};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, result.error_code);
    FT_ASSERT(state == &x11);
    FT_ASSERT(frame.pixels == &sentinel && frame.width == 91 && frame.height == 73);
    FT_ASSERT_EQ(0, std::strcmp("ADa", x11.events));
    FT_ASSERT(x11.valid && !x11.state && !x11.pixels);
    return (1);
}

// CRW-14
FT_TEST(test_cmp_render_x11_window_failure)
{
    x11 = x_script{};
    x11.id = 14;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &x11;
    uint32_t sentinel = 0;
    ft_render_framebuffer frame = {91, 73, &sentinel};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, result.error_code);
    FT_ASSERT(state == &x11);
    FT_ASSERT(frame.pixels == &sentinel && frame.width == 91 && frame.height == 73);
    FT_ASSERT_EQ(0, std::strcmp("ADWda", x11.events));
    FT_ASSERT(x11.valid && !x11.state && !x11.pixels);
    return (1);
}

// CRW-15
FT_TEST(test_cmp_render_x11_gc_failure)
{
    x11 = x_script{};
    x11.id = 15;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &x11;
    uint32_t sentinel = 0;
    ft_render_framebuffer frame = {91, 73, &sentinel};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, result.error_code);
    FT_ASSERT(state == &x11);
    FT_ASSERT(frame.pixels == &sentinel && frame.width == 91 && frame.height == 73);
    FT_ASSERT_EQ(0, std::strcmp("ADWGwda", x11.events));
    FT_ASSERT(x11.valid && !x11.state && !x11.pixels);
    return (1);
}

// CRW-16
FT_TEST(test_cmp_render_x11_pixel_failure)
{
    x11 = x_script{};
    x11.id = 16;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &x11;
    uint32_t sentinel = 0;
    ft_render_framebuffer frame = {91, 73, &sentinel};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result.error_code);
    FT_ASSERT(state == &x11);
    FT_ASSERT(frame.pixels == &sentinel && frame.width == 91 && frame.height == 73);
    FT_ASSERT_EQ(0, std::strcmp("ADWGBPbgwda", x11.events));
    FT_ASSERT(x11.valid && !x11.state && !x11.pixels);
    return (1);
}

// CRW-17
FT_TEST(test_cmp_render_x11_image_failure)
{
    x11 = x_script{};
    x11.id = 17;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &x11;
    uint32_t sentinel = 0;
    ft_render_framebuffer frame = {91, 73, &sentinel};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, result.error_code);
    FT_ASSERT(state == &x11);
    FT_ASSERT(frame.pixels == &sentinel && frame.width == 91 && frame.height == 73);
    FT_ASSERT_EQ(0, std::strcmp("ADWGBPIpbgwda", x11.events));
    FT_ASSERT(x11.valid && !x11.state && !x11.pixels);
    return (1);
}

// CRW-18
FT_TEST(test_cmp_render_x11_direct_present)
{
    x11 = x_script{};
    x11.id = 18;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &x11;
    uint32_t sentinel = 0;
    ft_render_framebuffer frame = {91, 73, &sentinel};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.error_code);
    FT_ASSERT(state && state == x11.state);
    FT_ASSERT(frame.pixels == x11.pixels && frame.width == 4 && frame.height == 3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_present(state, &frame, ft_nullptr, frame.pixels).error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_destroy_window(&state, &frame).error_code);
    FT_ASSERT_EQ(0, std::strcmp("ADWGBPIRTFpigrwda", x11.events));
    FT_ASSERT(x11.valid && !x11.state && !x11.pixels);
    return (1);
}

// CRW-19
FT_TEST(test_cmp_render_x11_buffered_present)
{
    x11 = x_script{};
    x11.id = 19;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &x11;
    uint32_t sentinel = 0;
    ft_render_framebuffer frame = {91, 73, &sentinel};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.error_code);
    FT_ASSERT(state && state == x11.state);
    FT_ASSERT(frame.pixels == x11.pixels && frame.width == 4 && frame.height == 3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_present(state, &frame, ft_nullptr, frame.pixels).error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_destroy_window(&state, &frame).error_code);
    FT_ASSERT_EQ(0, std::strcmp("ADWGBPIRTSFpibgrwda", x11.events));
    FT_ASSERT(x11.valid && !x11.state && !x11.pixels);
    return (1);
}

// CRW-20
FT_TEST(test_cmp_render_x11_close_events)
{
    x11 = x_script{};
    x11.id = 20;
    const ft_render_window_desc desc = {4, 3, "fixture", 0};
    void *state = &x11;
    uint32_t sentinel = 0;
    ft_render_framebuffer frame = {91, 73, &sentinel};
    const auto result = fixture_render_create_window(&state, &frame, desc);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.error_code);
    FT_ASSERT(state && state == x11.state);
    FT_ASSERT(frame.pixels == x11.pixels && frame.width == 4 && frame.height == 3);
    ft_render_depth_buffer depth = {};
    ft_render_click click = {};
    ft_bool close = FT_TRUE;
    x11.pending = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_poll_events(state, &close, &frame, &depth, click).error_code);
    FT_ASSERT_EQ(FT_FALSE, close);
    x11.pending = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_poll_events(state, &close, &frame, &depth, click).error_code);
    FT_ASSERT_EQ(FT_TRUE, close);
    FT_ASSERT_EQ(4, x11.consumed);
    FT_ASSERT_EQ(0, x11.pending);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_destroy_window(&state, &frame).error_code);
    FT_ASSERT_EQ(0, std::strcmp("ADWGBPIRpibgrwda", x11.events));
    FT_ASSERT(x11.valid && !x11.state && !x11.pixels);
    return (1);
}

FT_TEST(test_cmp_render_x11_resize_coalesces_retries_and_clears)
{
    x11 = x_script{};
    const ft_render_window_desc desc = {4, 3, "resize", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    void *state = nullptr;
    ft_render_framebuffer frame = {};
    ft_render_depth_buffer depth = {};
    ft_render_click click = {};
    ft_bool close = FT_FALSE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_create_window(&state, &frame, desc).error_code);
    depth = {4, 3, new (std::nothrow) uint8_t[12]()};
    FT_ASSERT(depth.values != nullptr);
    depth.values[0] = 45U;
    frame.pixels[0] = 123U;
    x11.id = 16;
    x11.pending = 2;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, fixture_render_poll_events(state, &close, &frame, &depth, click).error_code);
    FT_ASSERT_EQ(4, frame.width);
    FT_ASSERT_EQ(3, depth.height);
    FT_ASSERT_EQ(123U, frame.pixels[0]);
    FT_ASSERT_EQ(45U, depth.values[0]);
    FT_ASSERT_EQ(2, x11.consumed);
    x11.id = 21;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_poll_events(state, &close, &frame, &depth, click).error_code);
    FT_ASSERT_EQ(3, frame.width);
    FT_ASSERT_EQ(4, frame.height);
    FT_ASSERT_EQ(3, depth.width);
    FT_ASSERT_EQ(4, depth.height);
    ft_size_t index = 0U;

    while (index < 12U)
    {
        FT_ASSERT_EQ(0U, frame.pixels[index]);
        FT_ASSERT_EQ(0U, depth.values[index]);
        ++index;
    }
    frame.pixels[0] = 99U;
    depth.values[0] = 27U;
    x11.pending = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_poll_events(state, &close, &frame, &depth, click).error_code);
    FT_ASSERT_EQ(99U, frame.pixels[0]);
    FT_ASSERT_EQ(27U, depth.values[0]);
    delete[] depth.values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_destroy_window(&state, &frame).error_code);
    FT_ASSERT(x11.valid && !x11.state && !x11.pixels && !x11.previous);
    return (1);
}

static XEvent pointer_event(int32_t column, int32_t row)
{
    XEvent event = {};

    event.type = ButtonPress;
    event.xbutton.window = 42;
    event.xbutton.button = Button1;
    event.xbutton.x = column;
    event.xbutton.y = row;
    return (event);
}

FT_TEST(test_cmp_render_x11_first_primary_press_within_own_window)
{
    x11 = x_script{};
    const ft_render_window_desc desc = {4, 3, "pointer", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    void *state = nullptr;
    ft_render_framebuffer frame = {};
    ft_render_depth_buffer depth = {};
    ft_render_click click = {};
    ft_bool close = FT_FALSE;
    XEvent events[] = {pointer_event(0, 0), pointer_event(0, 1), pointer_event(2, 1),
        pointer_event(-1, 0), pointer_event(0, -1), pointer_event(4, 0), pointer_event(0, 3),
        pointer_event(3, 2), pointer_event(0, 1)};

    events[0].xbutton.window = 43;
    events[1].xbutton.button = Button3;
    events[2].type = ButtonRelease;
    x11.queued = events;
    x11.pending = 9;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_create_window(&state, &frame, desc).error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_poll_events(state, &close, &frame, &depth, click).error_code);
    FT_ASSERT_EQ(FT_FALSE, close);
    FT_ASSERT_EQ(FT_TRUE, click.pressed);
    FT_ASSERT_EQ(3, click.x);
    FT_ASSERT_EQ(2, click.y);
    FT_ASSERT_EQ(9, x11.consumed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_destroy_window(&state, &frame).error_code);
    FT_ASSERT(x11.valid && !x11.state && !x11.pixels);
    return (1);
}

FT_TEST(test_cmp_render_x11_press_tracks_last_geometry)
{
    x11 = x_script{};
    x11.id = 21;
    const ft_render_window_desc desc = {4, 3, "geometry", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    void *state = nullptr;
    ft_render_framebuffer frame = {};
    ft_render_depth_buffer depth = {};
    ft_render_click click = {};
    ft_bool close = FT_FALSE;
    XEvent events[] = {pointer_event(1, 1), {}, pointer_event(0, 3), {}};

    events[1].type = ConfigureNotify;
    events[1].xconfigure.window = 42;
    events[1].xconfigure.width = 3;
    events[1].xconfigure.height = 4;
    events[3] = events[1];
    x11.queued = events;
    x11.pending = 4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_create_window(&state, &frame, desc).error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_poll_events(state, &close, &frame, &depth, click).error_code);
    FT_ASSERT_EQ(FT_TRUE, click.pressed);
    FT_ASSERT_EQ(0, click.x);
    FT_ASSERT_EQ(3, click.y);
    FT_ASSERT_EQ(4, frame.height);
    FT_ASSERT_EQ(4, depth.height);
    delete[] depth.values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_destroy_window(&state, &frame).error_code);
    FT_ASSERT(x11.valid && !x11.state && !x11.pixels && !x11.previous);
    return (1);
}

FT_TEST(test_cmp_render_x11_borrowed_image_does_not_replace_storage)
{
    x11 = x_script{};
    const ft_render_window_desc desc = {4, 3, "borrow", 0};
    void *state = nullptr;
    ft_render_framebuffer frame = {};
    const uint32_t external[12] = {321U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_create_window(&state, &frame, desc).error_code);
    frame.pixels[0] = 123U;
    x11.external = external;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_present(state, &frame, nullptr, external).error_code);
    FT_ASSERT(frame.pixels == x11.pixels);
    FT_ASSERT_EQ(123U, frame.pixels[0]);
    x11.external = nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_present(state, &frame, nullptr, frame.pixels).error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_render_destroy_window(&state, &frame).error_code);
    FT_ASSERT_EQ(0, std::strcmp("ADWGBPIRTSFTSFpibgrwda", x11.events));
    FT_ASSERT(x11.valid && !x11.state && !x11.pixels);
    return (1);
}
#endif
