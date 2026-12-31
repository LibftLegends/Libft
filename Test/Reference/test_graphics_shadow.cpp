#include "../../Modules/Graphics/Shadow/shadow.hpp"
#include <cmath>
#include <cstdio>

// The scene and light have parallel axes and one world unit per pixel.
static uint32_t reference_pixel(const double *map, int32_t x, int32_t y,
    double depth, int32_t radius)
{
    if (depth <= 0.0 || x < 0 || x >= 64 || y < 0 || y >= 64)
        return (0xffffffffU);
    uint32_t samples = 0U;
    uint32_t lit = 0U;
    int32_t row = y - radius;
    while (row <= y + radius)
    {
        int32_t column = x - radius;
        while (column <= x + radius)
        {
            if (column >= 0 && column < 64 && row >= 0 && row < 64)
            {
                const double blocker = map[row * 64 + column];
                if (blocker <= 0.0 || blocker + 0.5 >= depth)
                    ++lit;
                ++samples;
            }
            ++column;
        }
        ++row;
    }
    const uint32_t value = (510U * lit + samples) / (2U * samples);
    return (0xff000000U | (value * 0x010101U));
}

static int32_t projected_frames()
{
    double depths[4096] = {};
    double surfaces[4096] = {};
    uint32_t pixels[4096] = {};
    ft_camera camera = {};
    camera.projection = FT_CAMERA_ORTHOGRAPHIC;
    camera.vertical_span = 64.0;
    ft_shadow_view sun = {camera, {64, 64}, {depths, 4096U}};
    ft_shadow_view scene = {camera, {64, 64}, {surfaces, 4096U}};
    int32_t index = 0;
    while (index < 4096)
    {
        depths[index] = (index * 17 % 23) * 0.5;
        surfaces[index] = (index * 13 % 29) * 0.5;
        ++index;
    }
    int32_t frame = 0;
    while (frame < 64)
    {
        const int32_t dx = frame % 8 - 4;
        const int32_t dy = frame / 8 - 4;
        const int32_t radius = frame % 5;
        sun.camera.pose.position_x = dx;
        sun.camera.pose.position_y = dy;
        if (shadow_project(sun, scene, 0.5, static_cast<uint32_t>(radius), pixels, 4096U))
            return (2);
        index = 0;
        while (index < 4096)
        {
            if (pixels[index] != reference_pixel(depths, index % 64 - dx,
                    index / 64 + dy, surfaces[index], radius))
            {
                std::printf("Shadow mismatch at frame %d cell %d\n", frame, index);
                return (3);
            }
            ++index;
        }
        ++frame;
    }
    std::puts("262144 projected shadow pixels verified");
    return (0);
}

int main()
{
    double depths[9] = {};
    int32_t test = 0;
    while (test < 13824)
    {
        const int32_t mask = test / 27;
        const int32_t center = test / 3 % 9;
        const int32_t radius = test % 3;
        int32_t cell = 0;
        int32_t lit = 0;
        int32_t total = 0;
        while (cell < 9)
        {
            depths[cell] = (mask >> cell) & 1;
            if (std::abs(cell / 3 - center / 3) <= radius && std::abs(cell % 3 - center % 3) <= radius)
            {
                ++total;
                if (!(mask & (1 << cell)))
                    ++lit;
            }
            ++cell;
        }
        const ft_camera_sample sample = {center % 3 + 0.5, center / 3 + 0.5, 2};
        double visibility = -1;
        if (shadow_visibility({depths, 9U}, {3, 3}, sample, 0,
            static_cast<uint32_t>(radius), visibility) != FT_ERR_SUCCESS
            || !(std::abs(visibility * total - lit) < 1e-10))
            return (1);
        ++test;
    }
    std::printf("13824 shadow comparisons verified\n");
    return (projected_frames());
}
