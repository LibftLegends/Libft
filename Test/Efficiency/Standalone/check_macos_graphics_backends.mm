#import <Cocoa/Cocoa.h>
#import <CoreGraphics/CoreGraphics.h>
#import <QuartzCore/QuartzCore.h>

#include "../../../Modules/DUMB/render_window.hpp"
#include "../../../Modules/GPGR/ft_gpu_window.hpp"
#include "../../../Modules/Compatebility/compatebility_dumb_controls_internal.hpp"
#include <chrono>
#include <cstdio>
#include <memory>
#include <thread>

static NSWindow *find_window(const char *title)
{
    NSString *expected_title = [NSString stringWithUTF8String:title];
    NSArray<NSWindow *> *windows = [NSApp windows];
    NSUInteger index = 0U;
    while (index < [windows count])
    {
        NSWindow *window = [windows objectAtIndex:index];
        if ([[window title] isEqualToString:expected_title])
            return (window);
        ++index;
    }
    return (nil);
}

static ft_bool layer_has_color(NSWindow *window, uint32_t expected)
{
    CALayer *layer = [[window contentView] layer];
    id contents = [layer contents];
    if (contents == nil || CFGetTypeID(reinterpret_cast<CFTypeRef>(contents)) != CGImageGetTypeID())
        return (FT_FALSE);
    CGImageRef image = reinterpret_cast<CGImageRef>(contents);
    if (CGImageGetWidth(image) != 32U || CGImageGetHeight(image) != 24U
        || CGImageGetBitsPerPixel(image) != 32U
        || CGImageGetAlphaInfo(image) != kCGImageAlphaNoneSkipFirst)
        return (FT_FALSE);
    CFDataRef data = CGDataProviderCopyData(CGImageGetDataProvider(image));
    if (data == ft_nullptr)
        return (FT_FALSE);
    const uint8_t *pixels = CFDataGetBytePtr(data);
    const ft_bool matches = CFDataGetLength(data) >= 4
        && pixels[0] == (expected & 0xffU)
        && pixels[1] == ((expected >> 8U) & 0xffU)
        && pixels[2] == ((expected >> 16U) & 0xffU);
    CFRelease(data);
    return (matches);
}

static int32_t check_software()
{
    constexpr uint32_t FIRST_COLOR = 0xa5336699U;
    constexpr uint32_t SECOND_COLOR = 0x27601840U;
    const ft_render_window_desc description{32, 24, "Libft Cocoa software audit",
        FT_RENDER_WINDOW_FLAG_NONE};
    ft_render_window window;
    if (window.initialize() != FT_ERR_SUCCESS || window.initialize(description) != FT_ERR_SUCCESS
        || window.clear(FIRST_COLOR) != FT_ERR_SUCCESS || window.present() != FT_ERR_SUCCESS)
        return (1);
    NSWindow *native_window = find_window(description.title);
    if (native_window == nil || !layer_has_color(native_window, FIRST_COLOR))
        return (2);
    if (window.clear(SECOND_COLOR) != FT_ERR_SUCCESS || window.present() != FT_ERR_SUCCESS
        || !layer_has_color(native_window, SECOND_COLOR))
        return (3);
    [native_window performClose:nil];
    if (window.poll_events() != FT_ERR_SUCCESS || !window.should_close())
        return (4);
    return (0);
}

static int32_t check_opengl()
{
    constexpr char FIRST_TITLE[] = "Libft Cocoa GL audit first";
    constexpr char SECOND_TITLE[] = "Libft Cocoa GL audit second";
    std::unique_ptr<ft_gpu_window> first(ft_gpu_window::create());
    std::unique_ptr<ft_gpu_window> second(ft_gpu_window::create());
    if (!first || !second || !first->initialize(FIRST_TITLE, 96, 64, FT_FALSE))
        return (5);
    NSOpenGLContext *first_context = [NSOpenGLContext currentContext];
    if (first_context == nil || !second->initialize(SECOND_TITLE, 96, 64, FT_FALSE))
        return (6);
    NSOpenGLContext *second_context = [NSOpenGLContext currentContext];
    if (second_context == nil || second_context == first_context)
        return (7);
    first->poll_events();
    if ([NSOpenGLContext currentContext] != first_context)
        return (8);
    first->swap_buffers();
    second->poll_events();
    if ([NSOpenGLContext currentContext] != second_context || first->destroy() != FT_ERR_SUCCESS
        || [NSOpenGLContext currentContext] != second_context)
        return (9);
    NSWindow *native_window = find_window(SECOND_TITLE);
    if (native_window == nil)
        return (10);
    [native_window performClose:nil];
    second->poll_events();
    if (!second->should_close() || second->destroy() != FT_ERR_SUCCESS
        || [NSOpenGLContext currentContext] != nil)
        return (11);
    return (0);
}

static ft_bool read_cursor_position(CGPoint &position)
{
    CGEventRef event = CGEventCreate(nullptr);
    if (event == nullptr)
        return (FT_FALSE);
    position = CGEventGetLocation(event);
    CFRelease(event);
    return (FT_TRUE);
}

static ft_bool wait_for_cursor_position(CGPoint expected)
{
    uint32_t attempt = 0;
    while (attempt < 50U)
    {
        CGPoint observed;
        if (read_cursor_position(observed) && CGPointEqualToPoint(observed, expected))
            return (FT_TRUE);
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        ++attempt;
    }
    return (FT_FALSE);
}

static int32_t check_captured_cursor(CGPoint center)
{
    constexpr int32_t OFFSET_X = 24;
    constexpr int32_t OFFSET_Y = 16;
    const CGPoint displaced = CGPointMake(center.x + OFFSET_X, center.y + OFFSET_Y);
    if (CGWarpMouseCursorPosition(displaced) != kCGErrorSuccess
        || !wait_for_cursor_position(displaced))
        return (14);
    const ft_dumb_mouse_delta movement = ft_dumb_platform_mouse_delta();
    if (movement.x != OFFSET_X || movement.y != OFFSET_Y || !wait_for_cursor_position(center))
        return (15);
    const ft_dumb_mouse_delta idle = ft_dumb_platform_mouse_delta();
    if (idle.x != 0 || idle.y != 0)
        return (16);
    return (0);
}

static int32_t check_input()
{
    CGPoint previous_position;
    const CGRect bounds = CGDisplayBounds(CGMainDisplayID());
    if (CGRectGetWidth(bounds) < 64 || CGRectGetHeight(bounds) < 64
        || !read_cursor_position(previous_position))
        return (13);
    const CGPoint center = CGPointMake(CGRectGetMidX(bounds), CGRectGetMidY(bounds));
    const ft_bool previous_capture = ft_dumb_controls_get_mouse_captured();
    ft_dumb_controls_set_mouse_captured(FT_FALSE);
    (void)ft_dumb_platform_mouse_delta();
    ft_dumb_controls_set_mouse_captured(FT_TRUE);
    const int32_t status = check_captured_cursor(center);
    ft_dumb_controls_set_mouse_captured(previous_capture);
    (void)CGWarpMouseCursorPosition(previous_position);
    return (status);
}

int main(int argument_count, char **arguments)
{
    @autoreleasepool
    {
        int32_t result = 12;
        if (argument_count == 2 && ft_strcmp(arguments[1], "software") == 0)
            result = check_software();
        else if (argument_count == 2 && ft_strcmp(arguments[1], "opengl") == 0)
            result = check_opengl();
        else if (argument_count == 2 && ft_strcmp(arguments[1], "input") == 0)
            result = check_input();
        if (result != 0)
            std::fprintf(stderr, "macOS graphics check failed at stage %d\n", result);
        else
            std::printf("Native macOS graphics check passed (%s)\n", arguments[1]);
        return (result);
    }
}
