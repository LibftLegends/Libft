#include "shadow.hpp"
#include "../Camera/graphics_camera_internal.hpp"
#include <cmath>
#include <algorithm>

int32_t shadow_visibility(ft_depth_buffer map, ft_render_size size,
    ft_camera_sample receiver, double bias, uint32_t radius, double &visibility) noexcept
{
    if (!map.values || size.width <= 0 || size.height <= 0
        || !std::isfinite(receiver.x) || !std::isfinite(receiver.y)
        || !std::isfinite(receiver.depth) || receiver.depth <= 0.0
        || !std::isfinite(bias) || bias < 0.0)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_size_t width = static_cast<ft_size_t>(size.width);
    if (map.count > PTRDIFF_MAX / sizeof(double)
        || static_cast<ft_size_t>(size.height) > map.count / width
        || receiver.x < 0.0 || receiver.y < 0.0
        || receiver.x >= size.width || receiver.y >= size.height)
        return (FT_ERR_OUT_OF_RANGE);
    const int64_t x = static_cast<int64_t>(receiver.x);
    const int64_t y = static_cast<int64_t>(receiver.y);
    const int64_t left = (std::max<int64_t>)(0, x - radius);
    const int64_t right = (std::min<int64_t>)(size.width - 1, x + radius);
    const int64_t bottom = (std::min<int64_t>)(size.height - 1, y + radius);
    int64_t row = (std::max<int64_t>)(0, y - radius);
    ft_size_t lit = 0U;
    ft_size_t samples = 0U;
    while (row <= bottom)
    {
        int64_t column = left;
        while (column <= right)
        {
            const double depth = map.values[static_cast<ft_size_t>(row) * width
                + static_cast<ft_size_t>(column)];
            if (!std::isfinite(depth) || depth < 0.0)
                return (FT_ERR_INVALID_ARGUMENT);
            if (depth <= 0.0 || receiver.depth - depth <= bias)
                ++lit;
            ++samples;
            ++column;
        }
        ++row;
    }
    visibility = static_cast<double>(lit) / static_cast<double>(samples);
    return (FT_ERR_SUCCESS);
}

static int32_t shadow_prepare(const ft_shadow_view &view, ft_camera_view &camera,
    uint32_t *pixels, ft_size_t count) noexcept
{
    const int32_t status = camera_prepare(view.camera, view.size, camera);
    if (status)
        return (status);
    if (!view.depth.values)
        return (FT_ERR_INVALID_ARGUMENT);
    if (view.depth.count > PTRDIFF_MAX / sizeof(double)
        || view.depth.count / static_cast<ft_size_t>(view.size.width)
            < static_cast<ft_size_t>(view.size.height))
        return (FT_ERR_OUT_OF_RANGE);
    const uintptr_t input = reinterpret_cast<uintptr_t>(view.depth.values);
    const uintptr_t output = reinterpret_cast<uintptr_t>(pixels);
    if ((input <= output && output - input < view.depth.count * sizeof(double))
        || (input > output && input - output < count * sizeof(uint32_t)))
        return (FT_ERR_INVALID_ARGUMENT);
    return (FT_ERR_SUCCESS);
}

static int32_t shadow_receiver(const ft_camera_view &eye, const ft_camera_view &sun,
    ft_camera_sample sample, ft_camera_sample &projected, ft_bool &inside) noexcept
{
    inside = FT_FALSE;
    if (std::fpclassify(sample.depth) == FP_ZERO)
        return (FT_ERR_SUCCESS);
    ft_render_position world;
    ft_render_position local;
    int32_t status = camera_from_canvas(eye, sample, world);
    if (!status)
        status = camera_to_view(sun, world, local);
    if (status)
        return (status);
    if (local.z < sun.camera.near_plane || local.z > sun.camera.far_plane)
        return (FT_ERR_SUCCESS);
    status = camera_to_canvas(sun, local, projected);
    if (status)
        return (status);
    inside = projected.x >= 0.0 && projected.x < sun.center_x * 2.0
        && projected.y >= 0.0 && projected.y < sun.center_y * 2.0;
    return (FT_ERR_SUCCESS);
}

int32_t shadow_project(const ft_shadow_view &light, const ft_shadow_view &scene,
    double bias, uint32_t radius, uint32_t *pixels, ft_size_t count) noexcept
{
    if (!pixels || !std::isfinite(bias) || bias < 0.0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(uint32_t))
        return (FT_ERR_OUT_OF_RANGE);
    ft_camera_view eye;
    ft_camera_view sun;
    int32_t status = shadow_prepare(scene, eye, pixels, count);
    if (!status)
        status = shadow_prepare(light, sun, pixels, count);
    if (status)
        return (status);
    const ft_size_t length = static_cast<ft_size_t>(scene.size.width)
        * static_cast<ft_size_t>(scene.size.height);
    if (count < length)
        return (FT_ERR_OUT_OF_RANGE);
    const ft_size_t cells = static_cast<ft_size_t>(light.size.width)
        * static_cast<ft_size_t>(light.size.height);
    ft_size_t index = 0U;
    while (index < cells)
    {
        const double depth = light.depth.values[index++];
        if (!std::isfinite(depth) || depth < 0.0)
            return (FT_ERR_INVALID_ARGUMENT);
    }
    // Validate every projection before writing. Filter only on the second pass.
    uint32_t pass = 0U;
    while (pass < 2U)
    {
        index = 0U;
        int32_t y = 0;
        while (y < scene.size.height)
        {
            int32_t x = 0;
            while (x < scene.size.width)
            {
                ft_camera_sample projected = {};
                ft_bool inside = FT_FALSE;
                status = shadow_receiver(eye, sun, {x + 0.5, y + 0.5, scene.depth.values[index]},
                    projected, inside);
                if (status)
                    return (status);
                if (pass)
                {
                    double visibility = 1.0;
                    if (inside)
                    {
                        status = shadow_visibility(light.depth, light.size, projected,
                            bias, radius, visibility);
                        if (status)
                            return (status);
                    }
                    const uint32_t value = static_cast<uint32_t>(visibility * 255.0 + 0.5);
                    pixels[index] = 0xff000000U | (value * 0x010101U);
                }
                ++x;
                ++index;
            }
            ++y;
        }
        ++pass;
    }
    return (FT_ERR_SUCCESS);
}
