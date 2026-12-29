#if defined(__APPLE__)

#import <Cocoa/Cocoa.h>
#import <CoreGraphics/CoreGraphics.h>
#import <QuartzCore/QuartzCore.h>

#include "../../Backends/DUMB/dumb_render_internal.hpp"
#include <stdlib.h>
#ifdef LIBFT_TEST_BUILD
#include "render_macos_test.hpp"
static thread_local mac_render_log *render_log;
static thread_local CALayer *test_layer;

@interface FtRenderTestWindow : NSObject
- (void)close;
- (NSScreen *)screen;
@end
@implementation FtRenderTestWindow
- (void)close
{
    ++render_log->closes;
    [self release];
}
- (NSScreen *)screen
{
    ++render_log->screens;
    return (nil);
}
@end
#endif

struct ft_render_macos_state
{
    NSWindow        *window;
    NSObject        *window_delegate;
    NSRect          windowed_frame;
    NSUInteger      windowed_style_mask;

    int32_t         width;
    int32_t         height;

    uint32_t        *pixels;
    uint32_t        *display_pixels;
    size_t          bytes_per_row;
    size_t          frame_bytes;
    CGColorSpaceRef color_space;

    ft_bool         is_fullscreen;
    ft_bool         should_close;
};

static void ft_render_macos_release_storage(ft_render_macos_state *state)
{
    if (state->color_space != NULL)
    {
        CGColorSpaceRelease(state->color_space);
#ifdef LIBFT_TEST_BUILD
        if (render_log)
            ++render_log->colors;
#endif
    }
#ifdef LIBFT_TEST_BUILD
    const bool had_display = state->display_pixels != NULL;
    const bool had_pixels = state->pixels != NULL;
#endif
    free(state->display_pixels);
#ifdef LIBFT_TEST_BUILD
    if (render_log && had_display)
        ++render_log->display;
#endif
    free(state->pixels);
#ifdef LIBFT_TEST_BUILD
    if (render_log && had_pixels)
        ++render_log->pixels;
#endif
    free(state);
#ifdef LIBFT_TEST_BUILD
    if (render_log)
        ++render_log->states;
#endif
    return ;
}

@interface FtRenderMacOSWindowDelegate : NSObject <NSWindowDelegate>
{
    ft_render_macos_state *_state;
}
- (id)initWithRenderState:(ft_render_macos_state *)state;
- (BOOL)windowShouldClose:(id)sender;
@end

@implementation FtRenderMacOSWindowDelegate
- (id)initWithRenderState:(ft_render_macos_state *)state
{
    self = [super init];
    if (self != nil)
    {
        _state = state;
    }
    return (self);
}

- (BOOL)windowShouldClose:(id)sender
{
    (void)sender;
    if (_state != NULL)
    {
        _state->should_close = FT_TRUE;
    }
    return (NO);
}
@end

ft_render_platform_result ft_render_platform_get_primary_screen_size(ft_render_screen_size *out_size)
{
    NSScreen *screen;
    NSRect   frame;

    if (out_size == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_INVALID_ARGUMENT, 0 });
    }

    screen = [NSScreen mainScreen];
    if (screen == nil)
    {
        out_size->width = 0;
        out_size->height = 0;
        return ((ft_render_platform_result){ FT_ERR_INITIALIZATION_FAILED, 0 });
    }

    frame = [screen frame];

    out_size->width = static_cast<int32_t>(frame.size.width);
    out_size->height = static_cast<int32_t>(frame.size.height);

    if (out_size->width <= 0 || out_size->height <= 0)
    {
        return ((ft_render_platform_result){ FT_ERR_INITIALIZATION_FAILED, 0 });
    }

    return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
}

ft_render_platform_result ft_render_platform_create_window(
    void **out_platform_state,
    ft_render_framebuffer *out_framebuffer,
    const ft_render_window_desc &desc
)
{
    ft_render_macos_state *state;
    NSRect rect;

    if (out_platform_state == NULL || out_framebuffer == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_INVALID_ARGUMENT, 0 });
    }
    if (desc.width <= 0 || desc.height <= 0)
        return (ft_render_platform_result{FT_ERR_INVALID_ARGUMENT, 0});
    const size_t width = static_cast<size_t>(desc.width);
    const size_t height = static_cast<size_t>(desc.height);
    if (width > SIZE_MAX / sizeof(uint32_t) / height)
        return (ft_render_platform_result{FT_ERR_OUT_OF_RANGE, 0});

    state = (ft_render_macos_state *)calloc(1, sizeof(ft_render_macos_state));
    if (state == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_NO_MEMORY, 0 });
    }

#ifdef LIBFT_TEST_BUILD
    if (!render_log)
#endif
    {
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
    }

    state->width = desc.width;
    state->height = desc.height;
    state->is_fullscreen = FT_FALSE;
    state->should_close = FT_FALSE;

    state->bytes_per_row = width * sizeof(uint32_t);
    state->frame_bytes = state->bytes_per_row * height;
    state->pixels = static_cast<uint32_t *>(malloc(state->frame_bytes));
    if (state->pixels == NULL)
    {
        ft_render_macos_release_storage(state);
        return ((ft_render_platform_result){ FT_ERR_NO_MEMORY, 0 });
    }
#ifdef LIBFT_TEST_BUILD
    if (render_log && render_log->stage == 21)
        state->display_pixels = NULL;
    else
#endif
        state->display_pixels = static_cast<uint32_t *>(malloc(state->frame_bytes));
    if (state->display_pixels == NULL)
    {
        ft_render_macos_release_storage(state);
        return ((ft_render_platform_result){ FT_ERR_NO_MEMORY, 0 });
    }
#ifdef LIBFT_TEST_BUILD
    if (render_log && render_log->stage == 22)
        state->color_space = NULL;
    else
#endif
        state->color_space = CGColorSpaceCreateDeviceRGB();
    if (state->color_space == NULL)
    {
        ft_render_macos_release_storage(state);
        return (ft_render_platform_result{FT_ERR_INITIALIZATION_FAILED, 0});
    }

    rect = NSMakeRect(100, 100, desc.width, desc.height);
    state->windowed_frame = rect;
    state->windowed_style_mask = (NSWindowStyleMaskTitled
        | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable);
#ifdef LIBFT_TEST_BUILD
    if (render_log)
    {
        ++render_log->windows;
        state->window = nil;
        if (render_log->stage == 24)
            state->window = (NSWindow *)[[FtRenderTestWindow alloc] init];
    }
    else
#endif
        state->window = [[NSWindow alloc]
            initWithContentRect:rect
            styleMask:state->windowed_style_mask
            backing:NSBackingStoreBuffered
            defer:NO
        ];

    if (state->window == nil)
    {
        ft_render_macos_release_storage(state);
        return ((ft_render_platform_result){ FT_ERR_INITIALIZATION_FAILED, 0 });
    }

#ifdef LIBFT_TEST_BUILD
    if (render_log)
    {
        ++render_log->delegates;
        state->window_delegate = nil;
    }
    else
#endif
        state->window_delegate = [[FtRenderMacOSWindowDelegate alloc]
            initWithRenderState:state];
    if (state->window_delegate == nil)
    {
        [state->window close];
        ft_render_macos_release_storage(state);
        return ((ft_render_platform_result){ FT_ERR_INITIALIZATION_FAILED, 0 });
    }
    [state->window setDelegate:(id<NSWindowDelegate>)state->window_delegate];
    [state->window setTitle:[NSString stringWithUTF8String:desc.title]];
    [[state->window contentView] setWantsLayer:YES];
    [[[state->window contentView] layer] setContentsGravity:kCAGravityResize];
    [state->window makeKeyAndOrderFront:nil];
    [NSApp activateIgnoringOtherApps:YES];
    if ((desc.flags & FT_RENDER_WINDOW_FLAG_FULLSCREEN) != 0)
    {
        (void)ft_render_platform_set_fullscreen(state, FT_TRUE);
    }

    out_framebuffer->width = state->width;
    out_framebuffer->height = state->height;
    out_framebuffer->pixels = state->pixels;

    *out_platform_state = state;
    return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
}

ft_render_platform_result ft_render_platform_destroy_window(
    void **platform_state,
    ft_render_framebuffer *framebuffer
)
{
    ft_render_macos_state *state;

    if (platform_state == NULL || *platform_state == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
    }

    state = (ft_render_macos_state *)(*platform_state);

    if (state->window != nil)
    {
        [state->window setDelegate:nil];
        [state->window close];
        state->window = nil;
    }
    if (state->window_delegate != nil)
    {
        [state->window_delegate release];
        state->window_delegate = nil;
    }

    ft_render_macos_release_storage(state);
    *platform_state = NULL;

    if (framebuffer != NULL)
    {
        framebuffer->width = 0;
        framebuffer->height = 0;
        framebuffer->pixels = NULL;
    }

    return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
}

ft_render_platform_result ft_render_platform_poll_events(
    void *platform_state,
    ft_bool *out_should_close,
    ft_render_framebuffer *framebuffer,
    ft_render_depth_buffer *depth_buffer,
    ft_render_click &click
)
{
    ft_render_macos_state *state;
    NSEvent *event;

    (void)framebuffer;
    (void)depth_buffer;
    if (platform_state == NULL || out_should_close == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_INVALID_ARGUMENT, 0 });
    }

    state = (ft_render_macos_state *)platform_state;

    event = [NSApp nextEventMatchingMask:NSEventMaskAny
        untilDate:[NSDate distantPast]
        inMode:NSDefaultRunLoopMode
        dequeue:YES
    ];

    while (event != nil)
    {
        if ([event type] == NSEventTypeLeftMouseDown && [event window] == state->window
            && !click.pressed)
        {
            NSView *view = [state->window contentView];
            const NSRect bounds = [view bounds];
            const NSPoint point = [view convertPoint:[event locationInWindow] fromView:nil];
            const CGFloat column = point.x - NSMinX(bounds);
            CGFloat row = NSMaxY(bounds) - point.y;

            if ([view isFlipped])
                row = point.y - NSMinY(bounds);
            if (column >= 0 && column < NSWidth(bounds) && row >= 0 && row < NSHeight(bounds))
                click = {FT_TRUE, static_cast<int32_t>(column * state->width / NSWidth(bounds)),
                    static_cast<int32_t>(row * state->height / NSHeight(bounds))};
        }
        if ([event type] == NSEventTypeKeyDown
            || [event type] == NSEventTypeKeyUp
            || [event type] == NSEventTypeFlagsChanged)
        {
            /* Controls are polled through CGEventSourceKeyState. */
        }
        else if ([event type] == NSEventTypeApplicationDefined)
        {
            /* nothing */
        }
        else
        {
            [NSApp sendEvent:event];
        }
        event = [NSApp nextEventMatchingMask:NSEventMaskAny
            untilDate:[NSDate distantPast]
            inMode:NSDefaultRunLoopMode
            dequeue:YES
        ];
    }

    *out_should_close = state->should_close;
    return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
}

ft_render_platform_result ft_render_platform_present(
    void *platform_state,
    ft_render_framebuffer *framebuffer,
    const ft_render_depth_buffer *depth_buffer,
    const uint32_t *source
)
{
    ft_render_macos_state *state;
    CGContextRef context;
    CGImageRef image;

    (void)depth_buffer;

    if (platform_state == NULL || framebuffer == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_INVALID_ARGUMENT, 0 });
    }

    state = (ft_render_macos_state *)platform_state;

    if (source == nullptr || framebuffer->pixels == NULL
        || framebuffer->width != state->width
        || framebuffer->height != state->height
        || state->display_pixels == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_INVALID_STATE, 0 });
    }
    CALayer *layer;
#ifdef LIBFT_TEST_BUILD
    if (render_log)
        layer = test_layer;
    else
#endif
        layer = [[state->window contentView] layer];
    if (layer == nil)
        return (ft_render_platform_result{FT_ERR_INITIALIZATION_FAILED, 0});
    ft_memcpy(state->display_pixels, source, state->frame_bytes);

#ifdef LIBFT_TEST_BUILD
    if (render_log)
        ++render_log->contexts;
    if (render_log && render_log->stage == 26)
        context = NULL;
    else
#endif
        context = CGBitmapContextCreate(
            state->display_pixels,
            (size_t)framebuffer->width,
            (size_t)framebuffer->height,
            8,
            state->bytes_per_row,
            state->color_space,
            kCGImageAlphaNoneSkipFirst | kCGBitmapByteOrder32Little
        );

    if (context == NULL)
        return ((ft_render_platform_result){ FT_ERR_INITIALIZATION_FAILED, 0 });

#ifdef LIBFT_TEST_BUILD
    if (render_log)
        ++render_log->images;
    if (render_log && render_log->stage == 27)
        image = NULL;
    else
#endif
        image = CGBitmapContextCreateImage(context);
    CGContextRelease(context);
#ifdef LIBFT_TEST_BUILD
    if (render_log)
        ++render_log->released;
#endif
    if (image == NULL)
        return (ft_render_platform_result{FT_ERR_INITIALIZATION_FAILED, 0});
    [layer setContents:(id)image];
    CGImageRelease(image);

    return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
}

ft_render_platform_result ft_render_platform_set_fullscreen(
    void *platform_state,
    ft_bool enabled
)
{
    ft_render_macos_state *state;

    if (platform_state == NULL)
    {
        return ((ft_render_platform_result){ FT_ERR_INVALID_ARGUMENT, 0 });
    }

    state = (ft_render_macos_state *)platform_state;

    if (enabled == FT_TRUE && state->is_fullscreen == FT_FALSE)
    {
        NSScreen *screen;
        NSRect screen_frame;

        screen = [state->window screen];
        if (screen == nil)
        {
#ifdef LIBFT_TEST_BUILD
            if (render_log)
            {
                ++render_log->screens;
                screen = nil;
            }
            else
#endif
                screen = [NSScreen mainScreen];
        }
        if (screen == nil)
        {
            return ((ft_render_platform_result){ FT_ERR_INITIALIZATION_FAILED, 0 });
        }
#ifdef LIBFT_TEST_BUILD
        if (render_log)
        {
            ++render_log->changes;
            return (ft_render_platform_result{FT_ERR_INTERNAL, 0});
        }
#endif
        state->windowed_frame = [state->window frame];
        state->windowed_style_mask = [state->window styleMask];
        screen_frame = [screen frame];
        [state->window setStyleMask:NSWindowStyleMaskBorderless];
        [state->window setFrame:screen_frame display:YES animate:NO];
        [state->window setLevel:NSMainMenuWindowLevel + 1];
        [state->window makeKeyAndOrderFront:nil];
        state->is_fullscreen = FT_TRUE;
    }
    else if (enabled == FT_FALSE && state->is_fullscreen == FT_TRUE)
    {
        [state->window setLevel:NSNormalWindowLevel];
        [state->window setStyleMask:state->windowed_style_mask];
        [state->window setFrame:state->windowed_frame display:YES animate:NO];
        [state->window makeKeyAndOrderFront:nil];
        state->is_fullscreen = FT_FALSE;
    }

    return ((ft_render_platform_result){ FT_ERR_SUCCESS, 0 });
}

#ifdef LIBFT_TEST_BUILD
void mac_render_exercise(mac_render_log &log)
{
    @autoreleasepool
    {
        render_log = &log;
        uint32_t pixels[12]{};
        uint32_t display[12]{};
        ft_render_framebuffer frame = {4, 3, pixels};
        if (log.stage <= 24)
        {
            void *handle = &log;
            const ft_render_window_desc desc = {4, 3, "test", 0};
            log.error = ft_render_platform_create_window(&handle, &frame, desc).error_code;
            log.unchanged = handle == &log && frame.pixels == pixels;
        }
        else
        {
            ft_render_macos_state state{};
            state.width = 4;
            state.height = 3;
            state.display_pixels = display;
            state.bytes_per_row = 16;
            state.frame_bytes = sizeof(display);
            if (log.stage == 28)
            {
                state.window = (NSWindow *)[[FtRenderTestWindow alloc] init];
                log.error = ft_render_platform_set_fullscreen(&state, FT_TRUE).error_code;
                log.unchanged = !state.is_fullscreen;
                [state.window release];
            }
            else
            {
                state.color_space = CGColorSpaceCreateDeviceRGB();
                if (log.stage != 25)
                    test_layer = [CALayer layer];
                CGImageRef prior = NULL;
                if (test_layer)
                {
                    CGContextRef seed = CGBitmapContextCreate(display, 4, 3, 8, 16,
                        state.color_space, kCGImageAlphaNoneSkipFirst | kCGBitmapByteOrder32Little);
                    if (seed)
                    {
                        prior = CGBitmapContextCreateImage(seed);
                        CGContextRelease(seed);
                        [test_layer setContents:(id)prior];
                    }
                }
                log.error = ft_render_platform_present(&state, &frame, NULL, frame.pixels).error_code;
                log.unchanged = log.stage == 25 || (prior && [test_layer contents] == (id)prior);
                if (prior)
                    CGImageRelease(prior);
                test_layer = nil;
                if (state.color_space)
                    CGColorSpaceRelease(state.color_space);
            }
        }
        render_log = NULL;
    }
}
#endif

#endif
