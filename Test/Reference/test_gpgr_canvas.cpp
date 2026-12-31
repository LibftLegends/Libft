#include "../../Examples/gpu_canvas/scene.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_window.hpp"
#include <cstdio>
#include <memory>
#include <chrono>
#include "test_gpgr_program.hpp"
#include "test_gpgr_texture.hpp"
#include "test_gpgr_material.hpp"
#include <cstring>
#include "test_gpgr_resolve.hpp"
#include "test_gpgr_lighting.hpp"
#ifdef _WIN32
# include "../../Modules/Backends/GPGR/gpgr_window_test_hooks.hpp"
# include "../Visual/stages.hpp"
# include "test_gpgr_canvas_window.hpp"
# ifdef FT_REQUEST_DISCRETE
extern "C"
{
    __declspec(dllexport) DWORD NvOptimusEnablement = 1U;
    __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
# endif
#elif defined(__linux__)
extern "C" int __wrap_XMapWindow(Display *, Window)
{
    return (1);
}
#endif

static int32_t check_pixels(ft_gpu_canvas &canvas)
{
    uint32_t image[6] = {0xffff0000U, 0xff00ff00U, 0U, 0xff0000ffU, 0xffffffffU, 0U};
    const ft_sprite_view sheet = {image, 5U, {2, 2}, 3U};
    ft_sprite_instance pair[2] = {{{0, 0, 2, 2}, {0, 0, 8, 8}}, {{1, 0, 1, 1}, {-2, -2, 4, 4}}};
    uint32_t output[65] = {};
    output[64] = 123U;
    if (canvas.draw(pair, 1U) != FT_ERR_INVALID_STATE
        || canvas.draw(nullptr, 0U) || canvas.draw(nullptr, 1U) != FT_ERR_INVALID_ARGUMENT
        || canvas.draw(pair, SIZE_MAX) != FT_ERR_OUT_OF_RANGE
        || canvas.capture(nullptr, 64U) != FT_ERR_INVALID_ARGUMENT
        || canvas.capture(output, 63U) != FT_ERR_OUT_OF_RANGE
        || canvas.clear(0x123456U) || canvas.upload(sheet))
        return (10);
    if (canvas.upload({image, 4U, {2, 2}, 3U}) != FT_ERR_OUT_OF_RANGE
        || canvas.upload({nullptr, 4U, {2, 2}, 2U}) != FT_ERR_INVALID_ARGUMENT
        || canvas.upload({image, 1U, {1, 1}, UINT32_MAX}) != FT_ERR_OUT_OF_RANGE)
        return (11);
    pair[1].source.x = 2;
    if (canvas.draw(pair, 2U) != FT_ERR_OUT_OF_RANGE || canvas.capture(output, 64U)
        || output[0] != 0xff123456U || output[63] != 0xff123456U)
        return (12);
    pair[1].source.x = 1;
    if (canvas.draw(pair, 2U) || canvas.resize({8, 8})
        || canvas.resize({0, 1}) != FT_ERR_INVALID_ARGUMENT
        || canvas.resize({INT32_MAX, 1}) != FT_ERR_OUT_OF_RANGE
        || canvas.capture(output, 64U) || output[64] != 123U)
        return (13);
    int32_t i = 0;
    while (i < 64)
    {
        const int32_t x = i % 8;
        const int32_t y = i / 8;
        uint32_t expected = image[(y / 4) * 3 + x / 4];
        if (x < 2 && y < 2)
            expected = image[1];
        if (expected != output[i])
        {
            std::printf("pixel %d expected %08x got %08x\n", i, expected, output[i]);
            return (14);
        }
        ++i;
    }
    if (canvas.present({0, 8}) != FT_ERR_INVALID_ARGUMENT || canvas.present({8, 8}))
        return (15);
    uint32_t back[64] = {};
    glReadPixels(0, 0, 8, 8, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, back);
    i = 0;
    while (i < 64)
    {
        if ((back[i] & 0xffffffU) != (output[(7 - i / 8) * 8 + i % 8] & 0xffffffU))
            return (16);
        ++i;
    }
    image[0] = 0x80ff0000U;
    image[1] = 0U;
    if (canvas.clear(0x0000ffU) || canvas.upload(sheet) || canvas.draw(pair, 1U)
        || canvas.capture(output, 64U) || output[0] != 0xff80007fU || output[7] != 0xff0000ffU)
        return (17);
    return (0);
}

static int32_t check_lifetime()
{
    ft_gpu_canvas source;
    ft_gpu_canvas destination;
    if (source.initialize({INT32_MAX, 1}) != FT_ERR_OUT_OF_RANGE
        || source.initialize({8, 8}) || destination.initialize({16, 16}))
        return (20);
    const int32_t result = check_pixels(source);
    if (result)
        return (result);
    const GLuint texture = source._target;
    const GLuint prior = destination._target;
    if (source.move(source) || destination.move(source) || glIsTexture(prior)
        || !glIsTexture(texture) || source.destroy() || source.destroy())
        return (21);
    uint32_t output[64] = {};
    if (destination.capture(output, 64U) || output[0] != 0xff80007fU
        || destination.resize({4, 4}) || glIsTexture(texture)
        || destination.capture(output, 16U) || output[0] != 0xff000000U)
        return (22);
    if (destination.move(source) || destination.destroy() || source.initialize({4, 4})
        || source.destroy() || glGetError() != GL_NO_ERROR)
        return (23);
    return (0);
}

static int32_t check_batches()
{
    ft_gpu_canvas canvas;
    const uint32_t colors[2] = {0xff123456U, 0xfffedcbaU};
    ft_sprite_instance sprites[513];
    uint32_t result[513] = {};
    int32_t index = 0;

    if (canvas.initialize({513, 1}) || canvas.upload({colors, 2U, {2, 1}, 2U}))
        return (30);
    while (index < 513)
    {
        sprites[index] = {{index % 2, 0, 1, 1}, {index, 0, 1, 1}};
        ++index;
    }
    sprites[512].destination.width = 0;
    if (canvas.draw(sprites, 513U) != FT_ERR_INVALID_ARGUMENT || canvas.capture(result, 513U)
        || result[0] != 0xff000000U)
        return (31);
    sprites[512].destination.width = 1;
    if (canvas.draw(sprites, 513U) || canvas.capture(result, 513U))
        return (32);
    index = 0;
    while (index < 513)
    {
        if (result[index] != colors[index % 2])
            return (33);
        ++index;
    }
    return (0);
}

static int32_t check_scaling()
{
    ft_gpu_canvas canvas;
    uint32_t colors[15];
    uint32_t pixels[17 * 13];
    uint32_t index = 0U;
    while (index < 15U)
    {
        colors[index] = 0xff000001U + index;
        ++index;
    }
    if (canvas.initialize({17, 13}) || canvas.upload({colors, 15U, {5, 3}, 5U}))
        return (50);
    ft_sprite_instance sprite = {{0, 0, 5, 3}, {-1, -1, 1, 1}};
    int32_t width = 1;
    while (width <= 21)
    {
        int32_t height = 1;
        while (height <= 15)
        {
            sprite.destination = {-1, -1, width, height};
            if (canvas.clear(0U) || canvas.draw(&sprite, 1U) || canvas.capture(pixels, 17U * 13U))
                return (51);
            int32_t i = 0;
            while (i < 17 * 13)
            {
                const int32_t x = i % 17 + 1;
                const int32_t y = i / 17 + 1;
                uint32_t expected = 0xff000000U;
                if (x < width && y < height)
                    expected = colors[(y * 3 / height) * 5 + x * 5 / width];
                if (pixels[i++] != expected)
                    return (52);
            }
            ++height;
        }
        ++width;
    }
    return (0);
}

static int32_t prepare(ft_gpu_canvas &canvas, int32_t state)
{
    if (state == 0)
        return (0);
    if (state == 1)
        return (canvas.destroy());
    if (state == 2)
        return (canvas.initialize({-1, 1}) != FT_ERR_INVALID_ARGUMENT);
    if (canvas.initialize({4, 4}) || canvas.clear(0x123456U))
        return (1);
    if (state == 3)
    {
        ft_gpu_canvas owner;
        return (owner.move(canvas));
    }
    if (state == 4)
    {
        if (canvas.destroy() || canvas.initialize({4, 4}) || canvas.clear(0x123456U))
            return (1);
    }
    if (state == 5)
    {
        const uint32_t white = 0xffffffffU;
        return (canvas.upload({&white, 1U, {1, 1}, 1U}));
    }
    return (0);
}

static int32_t check_moves()
{
    int32_t from = 1;
    while (from <= 6)
    {
        int32_t to = 0;
        while (to <= 6)
        {
            ft_gpu_canvas source;
            ft_gpu_canvas destination;
            if (prepare(source, from) || prepare(destination, to))
                return (60);
            const GLuint old_target = destination._target;
            const GLuint old_image = destination._image;
            const GLuint target = source._target;
            const GLuint image = source._image;
            if (destination.move(source) || source._initialised_state != FT_CLASS_STATE_DESTROYED
                || source._target || source._image || destination._target != target
                || destination._image != image || glIsTexture(old_target) || glIsTexture(old_image))
                return (61);
            if (from >= 4)
            {
                uint32_t output[16] = {};
                if (destination.capture(output, 16U) || output[0] != 0xff123456U)
                    return (62);
            }
            else if (destination._initialised_state != FT_CLASS_STATE_DESTROYED)
                return (63);
            if (source.initialize({1, 1}) || destination.destroy()
                || glIsTexture(target) || glIsTexture(image))
                return (64);
            ++to;
        }
        ++from;
    }
    return (0);
}

static int32_t exercise_frames()
{
    ft_gpu_canvas canvas;
    const uint32_t colors[] = {0xff404080U, 0xff20d060U};
    ft_sprite_instance sprites[512];
    int32_t index = 0;

    if (canvas.initialize({1280, 720}) || canvas.upload({colors, 2U, {2, 1}, 2U}))
        return (40);
    while (index < 512)
    {
        sprites[index] = {{index % 2, 0, 1, 1}, {(index % 32) * 40, (index / 32) * 45, 32, 32}};
        ++index;
    }
    if (canvas.draw(sprites, 512U))
        return (41);
    glFinish();
    const auto start = std::chrono::steady_clock::now();
    int32_t frame = 0;
    while (frame < 600)
    {
        sprites[0].destination.x = frame % 8;
        if (canvas.clear(0x102030U) || canvas.draw(sprites, 512U))
            return (42);
        ++frame;
    }
    glFinish();
    const auto elapsed = std::chrono::steady_clock::now() - start;
    std::printf("600 offscreen frames at 1280x720 with 512 sprites in %.2f ms\n",
        std::chrono::duration<double, std::milli>(elapsed).count());
    std::unique_ptr<uint32_t[]> pixels(new uint32_t[1280 * 720]);
    if (canvas.capture(pixels.get(), 1280U * 720U))
        return (43);
    int32_t y = 0;
    while (y < 720)
    {
        int32_t x = 0;
        while (x < 1280)
        {
            int32_t local = x % 40;
            if (x < 40 && y < 45)
                local -= 7;
            uint32_t expected = 0xff102030U;
            if (local >= 0 && local < 32 && y % 45 < 32)
                expected = colors[(x / 40) % 2];
            if (pixels[y * 1280 + x] != expected)
                return (44);
            ++x;
        }
        ++y;
    }
    return (0);
}

static int32_t check_window_sizes(ft_gpu_window &window)
{
    const ft_render_size sizes[] = {{320, 180}, {641, 359}, {1280, 720},
        {1920, 1080}, {2560, 1600}, {320, 180}};
    const uint32_t colors[] = {0xffff0000U, 0xff00ff00U, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_instance quad = {{0, 0, 2, 2}, {0, 0, 2, 2}};
    ft_gpu_canvas canvas;
    if (canvas.initialize({2, 2}) || canvas.upload({colors, 4U, {2, 2}, 2U})
        || canvas.draw(&quad, 1U))
        return (70);
    ft_size_t index = 0U;
    while (index < sizeof(sizes) / sizeof(sizes[0]))
    {
        ft_render_size size = sizes[index++];
#ifdef _WIN32
        const HWND handle = gpgr_window_inspect(window).window;
        RECT client = {};
        RECT outer = {};
        if (IsWindowVisible(handle) || !GetClientRect(handle, &client) || !GetWindowRect(handle, &outer))
            return (71);
        const int32_t width = size.width + outer.right - outer.left - client.right;
        const int32_t height = size.height + outer.bottom - outer.top - client.bottom;
        if (!SetWindowPos(handle, nullptr, 0, 0, width, height,
                SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOMOVE))
            return (72);
        if (!GetClientRect(handle, &client))
            return (77);
        if (client.right != size.width || client.bottom != size.height)
        {
            if (size.width < 1920 || client.right < 320 || client.bottom < 180)
                return (78);
            std::printf("Window manager capped %dx%d to %ldx%ld\n", size.width, size.height,
                client.right, client.bottom);
            size = {static_cast<int32_t>(client.right), static_cast<int32_t>(client.bottom)};
        }
#elif defined(__linux__)
        Display *display = glXGetCurrentDisplay();
        XSetWindowAttributes attributes = {};
        attributes.override_redirect = True;
        XChangeWindowAttributes(display, glXGetCurrentDrawable(), CWOverrideRedirect, &attributes);
        XResizeWindow(display, glXGetCurrentDrawable(), static_cast<unsigned int>(size.width),
            static_cast<unsigned int>(size.height));
        XSync(display, False);
#endif
        window.poll_events();
        if (window.get_width() != size.width || window.get_height() != size.height)
        {
            std::printf("Size %dx%d expected, received %dx%d\n", size.width, size.height,
                window.get_width(), window.get_height());
            return (73);
        }
        if (canvas.present(size))
            return (74);
        const int32_t xs[] = {0, size.width / 2 - 1, size.width / 2, size.width - 1};
        const int32_t ys[] = {0, size.height / 2 - 1, size.height / 2, size.height - 1};
        uint32_t sample = 0U;
        while (sample < 16U)
        {
            const int32_t x = xs[sample % 4U];
            const int32_t y = ys[sample / 4U];
            const uint32_t expected = colors[(1 - y * 2 / size.height) * 2 + x * 2 / size.width];
            uint32_t pixel = 0U;
            glReadPixels(x, y, 1, 1, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, &pixel);
            if ((pixel & 0xffffffU) != (expected & 0xffffffU))
            {
                std::printf("%dx%d sample %d,%d expected %08x got %08x\n",
                    size.width, size.height, x, y, expected, pixel);
                return (75);
            }
            ++sample;
        }
        window.swap_buffers();
        if (glGetError() != GL_NO_ERROR)
            return (76);
    }
    std::puts("Six hidden window sizes and back buffer swaps passed");
    return (0);
}

static int32_t compare_animation()
{
    ft_gpu_canvas canvas;
    ft_renderer reference;
    ft_sprite_animation player;

    if (canvas.initialize({WIDTH, HEIGHT}) || player.initialize(RUN)
        || reference.initialize({{WIDTH, HEIGHT}, {WIDTH, HEIGHT}, {WIDTH, HEIGHT}}))
        return (100);
    int32_t tick = 0;
    while (tick < 120)
    {
        const int32_t result = draw_fox(canvas, player, tick, &reference);
        if (result)
        {
            std::printf("Fox comparison failed at tick %d with status %d\n", tick, result);
            return (101);
        }
        ++tick;
    }
    std::puts("120 fox animation frames matched the software renderer");
    return (0);
}

static int32_t check_large_target()
{
    const ft_render_size size = {2560, 1600};
    const ft_size_t area = 2560U * 1600U;
    ft_gpu_canvas canvas;
    const uint32_t colors[] = {0xff010203U, 0xffc08040U};
    const ft_sprite_instance pair[] = {
        {{0, 0, 1, 1}, {0, 0, 1280, 1600}},
        {{1, 0, 1, 1}, {1280, 0, 1280, 1600}}};
    std::unique_ptr<uint32_t[]> pixels(new uint32_t[area]);

    if (canvas.initialize(size) || canvas.upload({colors, 2U, {2, 1}, 2U})
        || canvas.draw(pair, 2U) || canvas.capture(pixels.get(), area))
        return (80);
    ft_size_t index = 0U;
    while (index < area)
    {
        if (pixels[index] != colors[(index % 2560U) / 1280U])
            return (81);
        ++index;
    }
    std::puts("2560x1600 offscreen target passed");
    return (0);
}

#ifdef _WIN32
static int32_t black_frames;
static int32_t frame_attempts;

static int32_t inject_black_frame(const ft_renderer &reference, ft_render_size size)
{
    ++frame_attempts;
    if (frame_attempts <= black_frames)
    {
        glClearColor(0.0F, 0.0F, 0.0F, 1.0F);
        glClear(GL_COLOR_BUFFER_BIT);
    }
    return (check_back_buffer(reference, size));
}

static int32_t check_transient_readback()
{
    ft_renderer reference;
    ft_gpu_canvas canvas;
    const ft_render_size size = {WIDTH, HEIGHT};

    if (reference.initialize({size, size, size}) || reference.begin(0xff17142dU)
        || reference.finish() || canvas.initialize(size) || canvas.clear(0xff17142dU))
        return (120);
    black_frames = 0;
    while (black_frames <= 4)
    {
        frame_attempts = 0;
        const int32_t result = present_checked(canvas, reference, size, 48, FT_TRUE, inject_black_frame);
        if (black_frames < 4 && (result || frame_attempts != black_frames + 1))
            return (121);
        if (black_frames == 4 && (result != 11 || frame_attempts != 4))
            return (122);
        ++black_frames;
    }
    frame_attempts = 0;
    if (present_checked(canvas, reference, size, 48, FT_FALSE, inject_black_frame) != 11
        || frame_attempts != 1)
        return (123);
    std::puts("Injected black frame recovery and retry limits passed");
    return (0);
}

static int32_t check_fullscreen(ft_gpu_window &window)
{
    if (!window.initialize("GPGR fullscreen validation", 320, 180, FT_TRUE))
        return (90);
    const HWND handle = gpgr_window_inspect(window).window;
    RECT client = {};
    if (IsWindowVisible(handle) || !GetClientRect(handle, &client)
        || client.right != GetSystemMetrics(SM_CXSCREEN)
        || client.bottom != GetSystemMetrics(SM_CYSCREEN)
        || client.right != window.get_width() || client.bottom != window.get_height())
        return (91);
    const ft_render_size size = {window.get_width(), window.get_height()};
    ft_gpu_canvas canvas;
    if (canvas.initialize({1, 1}) || canvas.clear(0x009966U) || canvas.present(size))
        return (92);
    uint32_t pixel = 0U;
    glReadPixels(size.width - 1, size.height - 1, 1, 1, GL_BGRA,
        GL_UNSIGNED_INT_8_8_8_8_REV, &pixel);
    if ((pixel & 0xffffffU) != 0x009966U)
        return (93);
    window.swap_buffers();
    std::printf("Hidden fullscreen %dx%d passed\n", size.width, size.height);
    return (canvas.destroy());
}
#endif

#ifdef FT_GPU_TRACE
# include "gpgr_canvas_trace.hpp"
#endif

int main()
{
#ifdef _WIN32
    SetProcessDPIAware();
    g_gpgr_window_calls.hidden = FT_TRUE;
#endif
    std::unique_ptr<ft_gpu_window> window(ft_gpu_window::create());
    if (!window || !window->initialize("GPGR validation", 320, 180, FT_FALSE))
        return (1);
    std::printf("Vendor %s, renderer %s, OpenGL %s\n", glGetString(GL_VENDOR),
        glGetString(GL_RENDERER), glGetString(GL_VERSION));
    int32_t iteration = 0;
    while (iteration < 32)
    {
        const int32_t result = check_lifetime();
        if (result)
        {
            std::printf("Failed check %d in cycle %d\n", result, iteration);
            return (result);
        }
        ++iteration;
    }
    std::puts("32 GPU resource and pixel cycles passed");
    int32_t status = check_gpu_program();
    if (!status)
        status = check_texture_cache();
    if (!status)
        status = check_gpu_material();
    if (!status)
        status = check_render_target();
    if (!status)
        status = check_gpu_lighting();
    if (!status)
        status = check_batches();
    if (!status)
        status = check_scaling();
    if (!status)
        status = check_moves();
    if (!status)
        status = check_window_sizes(*window);
    if (!status)
        status = check_large_target();
    if (!status)
        status = compare_animation();
    if (!status)
        status = exercise_frames();
    if (status)
    {
        std::printf("Failed GPU workload check %d\n", status);
        return (status);
    }
    std::puts("Batch boundaries and all 921600 final pixels passed");
    if (window->destroy())
        return (94);
#ifdef _WIN32
# ifdef FT_GPU_TRACE
    if (!window->initialize("GPGR trace", 1280, 720, FT_FALSE))
        return (109);
    status = measure_device(*window);
    if (status || window->destroy())
        return (118);
# endif
    status = check_fullscreen(*window);
    if (status)
        return (status);
    if (window->destroy() || !window->initialize("GPGR return", 320, 180, FT_FALSE))
        return (95);
    if (window->get_width() != 320 || window->get_height() != 180 || check_lifetime())
        return (96);
    if (window->destroy() || !window->initialize("GPGR transitions", 960, 540, FT_FALSE))
        return (97);
    if (IsWindowVisible(gpgr_window_inspect(*window).window))
        return (98);
    status = check_transient_readback();
    if (!status)
        status = play_stage(*window, 0, 120);
    if (status)
        return (status);
    if (IsWindowVisible(gpgr_window_inspect(*window).window))
        return (99);
    if (window->destroy())
        return (100);
    return (check_canvas_window());
#else
    return (0);
#endif
}
