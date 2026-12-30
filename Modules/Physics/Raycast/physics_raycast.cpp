#include "raycast.hpp"
#include <algorithm>
#include <cmath>

static ft_bool finite_vector(ft_physics_vector vector) noexcept
{
    return (std::isfinite(vector.x) && std::isfinite(vector.y) && std::isfinite(vector.z));
}

struct ray_interval
{
    double entry;
    double exit;
    ft_physics_vector normal;
};

static ft_bool intersect_axis(double origin, double direction, double lower,
    double upper, ray_interval &span, double &normal) noexcept
{
    if (std::abs(direction) <= 0.0)
        return (lower <= origin && origin <= upper);
    double sign = -1.0;
    if (direction < 0.0)
    {
        std::swap(lower, upper);
        sign = 1.0;
    }
    const double entry = (lower - origin) / direction;
    const double exit = (upper - origin) / direction;

    if (entry > span.entry)
    {
        span.entry = entry;
        span.normal = {};
    }
    if (entry >= span.entry)
        normal = sign;
    span.exit = std::min(span.exit, exit);
    return (span.entry <= span.exit);
}

static int32_t trace(ft_physics_vector origin, ft_physics_vector direction,
    double range, const geometry_aabb3 *boxes, ft_size_t count, ft_physics_hit &hit) noexcept
{
    if (count && !boxes)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(geometry_aabb3))
        return (FT_ERR_OUT_OF_RANGE);
    ft_physics_hit best = {count, range, {}, {}};
    ft_size_t index = 0U;

    while (index < count)
    {
        ft_physics_vector low;
        ft_physics_vector high;
        int32_t status = boxes[index].minimum.get_components(low.x, low.y, low.z);
        if (status == FT_ERR_SUCCESS)
            status = boxes[index].maximum.get_components(high.x, high.y, high.z);
        if (status != FT_ERR_SUCCESS)
            return (status);
        if (!finite_vector(low) || !finite_vector(high)
            || low.x >= high.x || low.y >= high.y || low.z >= high.z)
            return (FT_ERR_INVALID_ARGUMENT);
        ray_interval span = {0.0, best.distance, {}};
        if (intersect_axis(origin.x, direction.x, low.x, high.x, span, span.normal.x)
            && intersect_axis(origin.y, direction.y, low.y, high.y, span, span.normal.y)
            && intersect_axis(origin.z, direction.z, low.z, high.z, span, span.normal.z)
            && (best.index == count || span.entry < best.distance))
            best = {index, span.entry, {}, span.normal};
        ++index;
    }
    if (best.index == count)
        return (FT_ERR_NOT_FOUND);
    best.point = {std::fma(direction.x, best.distance, origin.x),
        std::fma(direction.y, best.distance, origin.y),
        std::fma(direction.z, best.distance, origin.z)};
    if (!finite_vector(best.point))
        return (FT_ERR_OUT_OF_RANGE);
    hit = best;
    return (FT_ERR_SUCCESS);
}

int32_t physics_raycast(ft_physics_vector origin, ft_physics_vector direction,
    double range, const geometry_aabb3 *boxes, ft_size_t count, ft_physics_hit &hit) noexcept
{
    if (!finite_vector(origin) || !finite_vector(direction) || !std::isfinite(range) || range < 0.0)
        return (FT_ERR_INVALID_ARGUMENT);
    const double scale = std::max({std::abs(direction.x), std::abs(direction.y), std::abs(direction.z)});
    if (scale <= 0.0)
        return (FT_ERR_INVALID_ARGUMENT);
    direction = {direction.x / scale, direction.y / scale, direction.z / scale};
    const double length = std::hypot(direction.x, direction.y, direction.z);
    direction = {direction.x / length, direction.y / length, direction.z / length};
    return (trace(origin, direction, range, boxes, count, hit));
}

int32_t physics_visible(ft_physics_vector origin, ft_physics_vector target,
    const geometry_aabb3 *boxes, ft_size_t count, ft_bool &visible) noexcept
{
    if (!finite_vector(origin) || !finite_vector(target))
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_physics_vector delta = {target.x - origin.x, target.y - origin.y, target.z - origin.z};
    if (!finite_vector(delta))
        return (FT_ERR_OUT_OF_RANGE);
    ft_physics_hit hit;
    const int32_t status = trace(origin, delta, 1.0, boxes, count, hit);

    if (status != FT_ERR_SUCCESS && status != FT_ERR_NOT_FOUND)
        return (status);
    visible = status == FT_ERR_NOT_FOUND;
    return (FT_ERR_SUCCESS);
}
