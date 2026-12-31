#include "../../../Modules/Graphics/Shadow/shadow.hpp"
#include <algorithm>
#include <chrono>
#include <cstdio>

static constexpr int32_t WIDTH = 320;
static constexpr int32_t HEIGHT = 180;
static constexpr ft_size_t CELLS = WIDTH * HEIGHT;
static constexpr ft_size_t FRAMES = 500U;
static double blockers[CELLS];
static double surfaces[CELLS];
static uint32_t mask[CELLS];

static int32_t sample(uint32_t radius)
{
    using clock_type = std::chrono::steady_clock;
    const ft_render_triangle face = {{{-10, -5, -1}, {10, -5, -1}, {0, 10, -1}}, 0xff000000U};
    ft_shadow_view sun = {{}, {WIDTH, HEIGHT}, {blockers, CELLS}};
    ft_shadow_view scene = {{}, {WIDTH, HEIGHT}, {surfaces, CELLS}};
    double times[FRAMES] = {};
    ft_size_t index = 0U;
    while (index < CELLS)
    {
        surfaces[index] = 2.0;
        if (index % WIDTH >= WIDTH / 2)
            surfaces[index] = 0.5;
        ++index;
    }
    if (render3d_depth(sun.camera, sun.size, sun.depth, &face, 1U))
        return (1);
    index = 0U;
    while (index < FRAMES + 50U)
    {
        scene.camera.pose.position_x = static_cast<double>(index % 10U) * 0.01;
        const auto start = clock_type::now();
        if (shadow_project(sun, scene, 0.001, radius, mask, CELLS))
            return (2);
        const auto end = clock_type::now();
        if (mask[WIDTH / 4] != 0xff000000U || mask[WIDTH * 3 / 4] != 0xffffffffU)
            return (3);
        if (index >= 50U)
            times[index - 50U] = std::chrono::duration<double, std::milli>(end - start).count();
        ++index;
    }
    std::sort(times, times + FRAMES);
    std::printf("320x180 projection radius %u, 500 frames ms p50 %.4f p95 %.4f p99 %.4f max %.4f\n",
        radius, times[249], times[474], times[494], times[499]);
    return (0);
}

int main()
{
    const int32_t status = sample(0U);
    if (status)
        return (status);
    return (sample(1U));
}
