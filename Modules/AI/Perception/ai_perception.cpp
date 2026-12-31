#include "perception.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

static ft_bool finite_vector(ft_physics_vector value) noexcept
{
    return (std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z));
}

static ft_physics_vector normalize(ft_physics_vector direction, double length) noexcept
{
    return (ft_physics_vector{direction.x / length, direction.y / length, direction.z / length});
}

static ft_bool in_view(ft_physics_vector forward, ft_physics_vector delta,
    double distance, double minimum) noexcept
{
    if (distance <= 0.0 || minimum <= -1.0)
        return (FT_TRUE);
    const ft_physics_vector unit = normalize(delta, distance);
    const double cosine = forward.x * unit.x + forward.y * unit.y + forward.z * unit.z;
    return (cosine >= minimum - 4.0 * std::numeric_limits<double>::epsilon());
}

int32_t ai_perceive(const ft_ai_sensor &sensor, uint64_t mask,
    const ft_ai_target *targets, ft_size_t count, const geometry_aabb3 *walls,
    ft_size_t wall_count, ft_ai_observation &nearest) noexcept
{
    if ((!targets && count) || (!walls && wall_count) || !finite_vector(sensor.origin)
        || !finite_vector(sensor.forward) || !std::isfinite(sensor.range) || sensor.range < 0.0
        || !std::isfinite(sensor.minimum_cosine) || sensor.minimum_cosine < -1.0
        || sensor.minimum_cosine > 1.0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_ai_target) || wall_count > PTRDIFF_MAX / sizeof(geometry_aabb3))
        return (FT_ERR_OUT_OF_RANGE);
    const ft_physics_vector facing = sensor.forward;
    const double scale = std::max({std::abs(facing.x), std::abs(facing.y), std::abs(facing.z)});
    if (scale <= 0.0)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_physics_vector scaled = normalize(facing, scale);
    const ft_physics_vector forward = normalize(scaled, std::hypot(scaled.x, scaled.y, scaled.z));
    ft_ai_observation best = {};
    ft_bool found = FT_FALSE;
    ft_size_t index = 0U;
    while (index < count)
    {
        const ft_ai_target &target = targets[index++];
        if (!(mask & target.layers))
            continue ;
        if (!finite_vector(target.position))
            return (FT_ERR_INVALID_ARGUMENT);
        const ft_physics_vector delta = {target.position.x - sensor.origin.x,
            target.position.y - sensor.origin.y, target.position.z - sensor.origin.z};
        const double distance = std::hypot(delta.x, delta.y, delta.z);
        if (!std::isfinite(distance))
            return (FT_ERR_OUT_OF_RANGE);
        if (distance > sensor.range || !in_view(forward, delta, distance, sensor.minimum_cosine))
            continue ;
        if (found && (distance > best.distance || (distance >= best.distance && target.id >= best.id)))
            continue ;
        ft_bool visible;
        const int32_t status = physics_visible(sensor.origin, target.position, walls, wall_count, visible);
        if (status != FT_ERR_SUCCESS)
            return (status);
        if (visible)
        {
            best = {target.id, distance, target.position};
            found = FT_TRUE;
        }
    }
    if (!found)
        return (FT_ERR_NOT_FOUND);
    nearest = best;
    return (FT_ERR_SUCCESS);
}
