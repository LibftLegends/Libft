#pragma once

#include <psapi.h>
#include <thread>

struct gpu_frame_measurement
{
    int64_t submit;
    int64_t swap;
    int64_t interval;
    GLuint64 gpu;
    SIZE_T private_bytes;
    GLint ready;
};

static SIZE_T private_memory()
{
    PROCESS_MEMORY_COUNTERS_EX counters = {};
    if (!GetProcessMemoryInfo(GetCurrentProcess(),
            reinterpret_cast<PROCESS_MEMORY_COUNTERS *>(&counters), sizeof(counters)))
        return (0U);
    return (counters.PrivateUsage);
}

static int32_t measure_device(ft_gpu_window &window)
{
    const auto generate = reinterpret_cast<PFNGLGENQUERIESPROC>(
        reinterpret_cast<void *>(wglGetProcAddress("glGenQueries")));
    const auto begin = reinterpret_cast<PFNGLBEGINQUERYPROC>(
        reinterpret_cast<void *>(wglGetProcAddress("glBeginQuery")));
    const auto end = reinterpret_cast<PFNGLENDQUERYPROC>(
        reinterpret_cast<void *>(wglGetProcAddress("glEndQuery")));
    const auto fetch = reinterpret_cast<PFNGLGETQUERYOBJECTUI64VPROC>(
        reinterpret_cast<void *>(wglGetProcAddress("glGetQueryObjectui64v")));
    const auto inspect = reinterpret_cast<PFNGLGETQUERYOBJECTIVPROC>(
        reinterpret_cast<void *>(wglGetProcAddress("glGetQueryObjectiv")));
    const auto release = reinterpret_cast<PFNGLDELETEQUERIESPROC>(
        reinterpret_cast<void *>(wglGetProcAddress("glDeleteQueries")));
    if (!generate || !begin || !end || !fetch || !inspect || !release)
        return (110);
    const ft_render_size size = {window.get_width(), window.get_height()};
    if (size.width != 1280 || size.height != 720)
        return (111);
    ft_gpu_canvas canvas;
    const uint32_t colors[] = {0xff404080U, 0xff20d060U};
    ft_sprite_instance sprites[512];
    int32_t index = 0;

    if (canvas.initialize(size) || canvas.upload({colors, 2U, {2, 1}, 2U}))
        return (112);
    while (index < 512)
    {
        sprites[index] = {{index % 2, 0, 1, 1}, {(index % 32) * 40, (index / 32) * 45, 32, 32}};
        ++index;
    }
    using clock_type = std::chrono::steady_clock;
    const auto deadline = clock_type::now() + std::chrono::seconds(30);
    while (clock_type::now() < deadline)
    {
        const auto start = clock_type::now();
        if (canvas.clear(0x102030U) || canvas.draw(sprites, 512U) || canvas.present(size))
            return (113);
        window.swap_buffers();
        window.poll_events();
        std::this_thread::sleep_until(start + std::chrono::milliseconds(16));
    }
    constexpr int32_t frames = 10000;
    constexpr int32_t slots = 128;
    static gpu_frame_measurement rows[frames] = {};
    GLuint queries[slots] = {};
    generate(slots, queries);
    glFinish();
    auto previous = clock_type::now();
    index = 0;
    while (index < frames)
    {
        window.poll_events();
        const GLuint query = queries[index % slots];
        if (index >= slots)
        {
            inspect(query, GL_QUERY_RESULT_AVAILABLE, &rows[index - slots].ready);
            fetch(query, GL_QUERY_RESULT, &rows[index - slots].gpu);
        }
        if (index % 100 == 0 || index == frames - 1)
            rows[index].private_bytes = private_memory();
        sprites[0].destination.x = index % 8;
        const auto start = clock_type::now();
        begin(GL_TIME_ELAPSED, query);
        if (canvas.clear(0x102030U) || canvas.draw(sprites, 512U) || canvas.present(size))
            return (114);
        end(GL_TIME_ELAPSED);
        const auto submitted = clock_type::now();
        window.swap_buffers();
        const auto swapped = clock_type::now();
        rows[index].submit = std::chrono::duration_cast<std::chrono::nanoseconds>(submitted - start).count();
        rows[index].swap = std::chrono::duration_cast<std::chrono::nanoseconds>(swapped - submitted).count();
        rows[index].interval = std::chrono::duration_cast<std::chrono::nanoseconds>(swapped - previous).count();
        previous = swapped;
        ++index;
    }
    glFinish();
    index = frames - slots;
    while (index < frames)
    {
        const GLuint query = queries[index % slots];
        inspect(query, GL_QUERY_RESULT_AVAILABLE, &rows[index].ready);
        fetch(query, GL_QUERY_RESULT, &rows[index].gpu);
        ++index;
    }
    release(slots, queries);
    if (glGetError() != GL_NO_ERROR)
        return (115);
    std::unique_ptr<uint32_t[]> pixels(new uint32_t[1280 * 720]);
    if (canvas.capture(pixels.get(), 1280U * 720U) || pixels[6] != 0xff102030U
        || pixels[7] != colors[0] || pixels[40] != colors[1])
        return (116);
    std::FILE *output = std::fopen("trace.csv", "wb");
    if (!output)
        return (117);
    std::fprintf(output, "frame,submit_ns,swap_ns,interval_ns,gpu_ns,private_bytes,ready\n");
    index = 0;
    while (index < frames)
    {
        const gpu_frame_measurement &row = rows[index];
        std::fprintf(output, "%d,%lld,%lld,%lld,%llu,%zu,%d\n", index, row.submit,
            row.swap, row.interval, row.gpu, row.private_bytes, row.ready);
        ++index;
    }
    return (std::fclose(output) != 0);
}
