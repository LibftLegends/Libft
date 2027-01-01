#include "lighting2d.hpp"

static ft_bool ray_axis(double origin, double direction, double low, double high,
    double &near_hit, double &far_hit) noexcept
{
    if (!(direction > 0.0 || direction < 0.0))
        return (origin >= low && origin <= high);
    double entry = (low - origin) / direction;
    double exit = (high - origin) / direction;
    if (entry > exit)
    {
        double previous = entry;
        entry = exit;
        exit = previous;
    }
    if (entry > near_hit)
        near_hit = entry;
    if (exit < far_hit)
        far_hit = exit;
    return (near_hit <= far_hit);
}

static ft_bool occluded(ft_render_point source, ft_render_point point,
    const ft_render_rect *walls, ft_size_t count) noexcept
{
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_render_rect &wall = walls[index++];
        double near_hit = 0.0;
        double far_hit = 1.0;
        if (ray_axis(source.x, static_cast<double>(point.x) - source.x,
                wall.x, static_cast<double>(wall.x) + wall.width, near_hit, far_hit)
            && ray_axis(source.y, static_cast<double>(point.y) - source.y,
                wall.y, static_cast<double>(wall.y) + wall.height, near_hit, far_hit))
            return (FT_TRUE);
    }
    return (FT_FALSE);
}

int32_t light_sample(ft_render_point point, uint8_t ambient,
    const ft_point_light *lights, ft_size_t count, const ft_render_rect *walls,
    ft_size_t wall_count, uint8_t &brightness) noexcept
{
    if ((!lights && count) || (!walls && wall_count))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    while (index < wall_count)
    {
        if (walls[index].width <= 0 || walls[index].height <= 0)
            return (FT_ERR_INVALID_ARGUMENT);
        index++;
    }
    uint32_t total = ambient;
    index = 0;
    while (index < count)
    {
        const ft_point_light &light = lights[index++];
        if (!light.radius)
            return (FT_ERR_INVALID_ARGUMENT);
        double horizontal = static_cast<double>(point.x) - light.position.x;
        double vertical = static_cast<double>(point.y) - light.position.y;
        double distance = horizontal * horizontal + vertical * vertical;
        double range = static_cast<double>(light.radius) * light.radius;
        if (total < 255 && distance < range && !occluded(light.position, point, walls, wall_count))
            total += static_cast<uint32_t>(light.strength * (1.0 - distance / range) + 0.5);
    }
    if (total > 255)
        total = 255;
    brightness = static_cast<uint8_t>(total);
    return (FT_ERR_SUCCESS);
}
