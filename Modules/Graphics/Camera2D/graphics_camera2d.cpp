#include "camera2d.hpp"
#include <algorithm>
#include <cmath>

static int32_t offset(ft_camera2d &camera) noexcept
{
    if (!camera.shake_ticks)
        return (0);
    camera.seed = camera.seed * 1664525U + 1013904223U;
    return (static_cast<int32_t>(camera.seed % (2U * camera.amplitude + 1U))
        - static_cast<int32_t>(camera.amplitude));
}

static int32_t follow_axis(double &origin, double focus, int32_t low,
    int32_t extent, int32_t span, ft_camera2d &camera) noexcept
{
    const double high = static_cast<double>(low) + extent - span;
    const double goal = std::clamp(focus - span * 0.5, static_cast<double>(low), high);
    origin = std::clamp(origin, static_cast<double>(low), high);
    origin += (goal - origin) * camera.follow;
    return (static_cast<int32_t>(std::clamp(std::round(origin) + offset(camera),
        static_cast<double>(low), high)));
}

int32_t camera2d_step(ft_camera2d &camera, double focus_x, double focus_y,
    ft_render_rect &visible) noexcept
{
    const ft_render_rect world = camera.world;
    const ft_render_size size = camera.viewport;
    if (!std::isfinite(camera.x) || !std::isfinite(camera.y) || !std::isfinite(focus_x)
        || !std::isfinite(focus_y) || !std::isfinite(camera.follow)
        || camera.follow < 0.0 || camera.follow > 1.0 || size.width <= 0 || size.height <= 0
        || world.width < size.width || world.height < size.height)
        return (FT_ERR_INVALID_ARGUMENT);
    if (world.x > INT32_MAX - world.width || world.y > INT32_MAX - world.height
        || camera.amplitude > 65535U)
        return (FT_ERR_OUT_OF_RANGE);
    const int32_t visible_x = follow_axis(camera.x, focus_x, world.x, world.width, size.width, camera);
    const int32_t visible_y = follow_axis(camera.y, focus_y, world.y, world.height, size.height, camera);
    visible = {visible_x, visible_y, size.width, size.height};
    if (camera.shake_ticks)
        --camera.shake_ticks;
    return (FT_ERR_SUCCESS);
}
