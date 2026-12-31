#if !defined(_WIN32) || !defined(LIBFT_TEST_BUILD)
# error This probe requires the Windows hidden-window hook.
#endif
#include "../../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"
#include "../../../Modules/Backends/GPGR/gpgr_window_test_hooks.hpp"
#include "../../../Modules/System/Compatebility/compatebility_gpu_surface.hpp"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <memory>
#include <psapi.h>

#ifdef FT_REQUEST_DISCRETE
extern "C"
{
    __declspec(dllexport) DWORD NvOptimusEnablement = 1U;
    __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif

using pipeline_clock = std::chrono::steady_clock;
constexpr int32_t FRAME_COUNT = 10000;
constexpr int32_t PIXEL_COUNT = 320 * 180;

struct pipeline_sample
{
    int64_t render;
    int64_t present;
    int64_t total;
    int64_t scale;
    int64_t submit;
    SIZE_T memory;
    DWORD handles;
};

static SIZE_T pipeline_memory()
{
    PROCESS_MEMORY_COUNTERS_EX counters = {};
    if (!GetProcessMemoryInfo(GetCurrentProcess(),
            reinterpret_cast<PROCESS_MEMORY_COUNTERS *>(&counters), sizeof(counters)))
        return (0U);
    return (counters.PrivateUsage);
}

static int64_t elapsed(pipeline_clock::time_point start, pipeline_clock::time_point end)
{
    return (std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count());
}

static int64_t scale_time = 0;
static int64_t submit_time = 0;

static int WINAPI measure_scale(HDC dc, int x, int y, int width, int height,
    int source_x, int source_y, int source_width, int source_height, const void *pixels,
    const BITMAPINFO *info, UINT usage, DWORD operation)
{
    const auto start = pipeline_clock::now();
    const int result = StretchDIBits(dc, x, y, width, height, source_x, source_y,
        source_width, source_height, pixels, info, usage, operation);
    scale_time = elapsed(start, pipeline_clock::now());
    return (result);
}

static BOOL WINAPI measure_submit(HWND window, HDC dest, POINT *position, SIZE *size,
    HDC source, POINT *origin, COLORREF key, BLENDFUNCTION *blend, DWORD flags)
{
    const auto start = pipeline_clock::now();
    const BOOL result = UpdateLayeredWindow(window, dest, position, size, source,
        origin, key, blend, flags);
    submit_time = elapsed(start, pipeline_clock::now());
    return (result);
}

static int32_t texture_comparison(ft_gpu_texture &texture, const ft_sprite_view &view)
{
    int32_t round = 0;
    while (round < 6)
    {
        const ft_bool cached = round % 2 == 1;
        ft_texture_key key = {9U, 1U};
        if (!cached)
            key = {};
        if (texture.refresh(view, key))
            return (1);
        glFinish();
        const auto start = pipeline_clock::now();
        int32_t iteration = 0;
        while (iteration++ < 1000)
        {
            if (texture.refresh(view, key))
                return (2);
        }
        glFinish();
        std::printf("Texture cached=%u calls=1000 ns=%lld\n",
            static_cast<uint32_t>(cached), elapsed(start, pipeline_clock::now()));
        ++round;
    }
    return (0);
}

static int32_t pipeline(ft_gpu_window &window, const char *path)
{
    static uint32_t pixels[PIXEL_COUNT] = {};
    static uint32_t shadow_pixels[PIXEL_COUNT] = {};
    static pipeline_sample samples[FRAME_COUNT] = {};
    ft_gpu_canvas scene;
    ft_gpu_canvas lit;
    ft_gpu_canvas result;
    ft_gpu_texture atlas;
    ft_gpu_texture shadow;
    const ft_render_size size = {320, 180};
    const ft_sprite_view image = {pixels, PIXEL_COUNT, size, 320U};
    const ft_directional_light light = {{0.0, 0.0, 1.0}, 0xffffffU, 1.0};
    ft_gpu_lighting lighting = {&light, 1U, 0U, nullptr, &shadow, 128U, 0U, 1U};
    ft_gpu_material material = {&atlas};
    ft_sprite_instance sprites[512];
    int32_t index = 0;
    while (index < PIXEL_COUNT)
    {
        pixels[index] = 0xff20d060U;
        if (index % 320 >= 160)
            shadow_pixels[index] = 0xff400000U;
        ++index;
    }
    if (scene.initialize(size) || lit.initialize(size) || result.initialize(size)
        || atlas.initialize(image) || shadow.initialize({shadow_pixels, PIXEL_COUNT, size, 320U})
        || texture_comparison(atlas, image))
        return (3);
    std::printf("Presentation composed=%u\n", static_cast<uint32_t>(window.uses_composition()));
    const auto warm = pipeline_clock::now() + std::chrono::seconds(30);
    int32_t frame = 0;
    ft_bool recording = FT_FALSE;
    uint32_t phase = 0U;
    while (frame < FRAME_COUNT)
    {
        if (!recording && pipeline_clock::now() >= warm)
        {
            std::memset(samples, 0, sizeof(samples));
            recording = FT_TRUE;
            phase = 0U;
        }
        const auto start = pipeline_clock::now();
        window.poll_events();
        index = 0;
        while (index < 512)
        {
            const int32_t offset = static_cast<int32_t>(phase % 2U);
            sprites[index] = {{0, 0, 8, 8}, {(index % 32) * 10 + offset,
                (index / 32) * 11, 8, 8}};
            ++index;
        }
        if (window.should_close() || atlas.refresh(image, {9U, 1U})
            || scene.clear(0x102030U) || scene.draw_material(material, sprites, 512U)
            || lit.illuminate(scene, lighting) || result.resolve(lit))
            return (4);
        const auto submitted = pipeline_clock::now();
        if (window.present_canvas(result))
            return (5);
        const auto end = pipeline_clock::now();
        if (recording)
        {
            pipeline_sample &sample = samples[frame];
            sample.render = elapsed(start, submitted);
            sample.present = elapsed(submitted, end);
            sample.total = elapsed(start, end);
            sample.scale = scale_time;
            sample.submit = submit_time;
            if (frame % 100 == 0 || frame == FRAME_COUNT - 1)
            {
                sample.memory = pipeline_memory();
                sample.handles = GetGuiResources(GetCurrentProcess(), GR_GDIOBJECTS);
                if (!sample.memory || !sample.handles)
                    return (6);
            }
            ++frame;
        }
        ++phase;
    }
    glFinish();
    if (result.capture(pixels, PIXEL_COUNT) || pixels[2] != 0xff20d060U
        || pixels[9] != 0xff102030U || pixels[319] != 0xff000000U
        || glGetError() != GL_NO_ERROR || IsWindowVisible(gpgr_window_inspect(window).window))
        return (7);
    std::FILE *output = std::fopen(path, "wb");
    if (!output)
        return (8);
    std::fprintf(output, "frame,render_ns,present_ns,total_ns,scale_ns,submit_ns,private_bytes,gdi_handles\n");
    index = 0;
    while (index < FRAME_COUNT)
    {
        const pipeline_sample &sample = samples[index];
        std::fprintf(output, "%d,%lld,%lld,%lld,%lld,%lld,%zu,%lu\n", index, sample.render,
            sample.present, sample.total, sample.scale, sample.submit, sample.memory, sample.handles);
        ++index;
    }
    return (std::fclose(output) != 0);
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return (11);
    SetProcessDPIAware();
    g_gpgr_window_calls.hidden = FT_TRUE;
    g_cmp_gpu_surface_calls.scale = measure_scale;
    g_cmp_gpu_surface_calls.submit = measure_submit;
    std::unique_ptr<ft_gpu_window> window(ft_gpu_window::create_for_canvas());
    if (!window || !window->initialize("Hidden pipeline", 1280, 720, FT_FALSE)
        || IsWindowVisible(gpgr_window_inspect(*window).window))
        return (9);
    std::printf("Renderer %s\n", glGetString(GL_RENDERER));
    const int32_t status = pipeline(*window, argv[1]);
    if (window->destroy())
        return (10);
    return (status);
}
