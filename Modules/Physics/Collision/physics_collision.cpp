#include "collision.hpp"
#include <cmath>

struct sweep_interval
{
    double entry;
    double exit;
    ft_physics_vector normal;
    ft_physics_vector face;
};

static ft_bool finite_vector(ft_physics_vector value) noexcept
{
    return (std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z));
}

static int32_t expanded_box(const geometry_aabb3 &box, ft_physics_vector extent,
    ft_physics_vector &lower, ft_physics_vector &upper) noexcept
{
    int32_t status = box.minimum.get_components(lower.x, lower.y, lower.z);

    if (status == FT_ERR_SUCCESS)
        status = box.maximum.get_components(upper.x, upper.y, upper.z);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (!finite_vector(lower) || !finite_vector(upper)
        || lower.x >= upper.x || lower.y >= upper.y || lower.z >= upper.z)
        return (FT_ERR_INVALID_ARGUMENT);
    lower = {lower.x - extent.x, lower.y - extent.y, lower.z - extent.z};
    upper = {upper.x + extent.x, upper.y + extent.y, upper.z + extent.z};
    if (!finite_vector(lower) || !finite_vector(upper))
        return (FT_ERR_OUT_OF_RANGE);
    return (FT_ERR_SUCCESS);
}

// Intersect open slab interiors. Motion parallel to a touching face and
// instantaneous edge grazes cannot penetrate the obstacle.
static ft_bool enter_axis(double origin, double delta, double lower, double upper,
    sweep_interval &interval, double &normal, double &face) noexcept
{
    if ((origin <= lower && delta <= 0.0) || (origin >= upper && delta >= 0.0))
        return (FT_FALSE);
    const double speed = std::abs(delta);

    if (speed <= 0.0)
        return (FT_TRUE);
    double distance = lower - origin;
    double departure = upper - origin;
    double sign = -1.0;

    face = lower;
    if (delta < 0.0)
    {
        distance = origin - upper;
        departure = origin - lower;
        sign = 1.0;
        face = upper;
    }
    if (distance > speed)
        return (FT_FALSE);
    if (distance >= 0.0)
    {
        const double entry = distance / speed;

        if (entry > interval.entry)
        {
            interval.entry = entry;
            interval.normal = {};
        }
        if (entry >= interval.entry)
            normal = sign;
    }
    if (departure <= speed)
    {
        const double exit_time = departure / speed;

        if (exit_time < interval.exit)
            interval.exit = exit_time;
    }
    return (interval.entry < interval.exit);
}

static void merge_face(double sign, double face, double &normal, double &center) noexcept
{
    if (std::abs(sign) > 0.0)
    {
        normal = sign;
        center = face;
    }
    return ;
}

static int32_t sweep_bounds(const ft_physics_body &body, ft_physics_vector delta,
    ft_physics_vector lower, ft_physics_vector upper, ft_physics_contact &best) noexcept
{
    const ft_physics_vector origin = body.center;
    sweep_interval interval = {-1.0, 2.0, {}, {}};

    if (!enter_axis(origin.x, delta.x, lower.x, upper.x, interval, interval.normal.x, interval.face.x)
        || !enter_axis(origin.y, delta.y, lower.y, upper.y, interval, interval.normal.y, interval.face.y)
        || !enter_axis(origin.z, delta.z, lower.z, upper.z, interval, interval.normal.z, interval.face.z))
        return (FT_ERR_SUCCESS);
    if (interval.entry < 0.0)
        return (FT_ERR_INVALID_STATE);
    if (interval.entry > best.fraction)
        return (FT_ERR_SUCCESS);
    if (interval.entry < best.fraction)
    {
        best.fraction = interval.entry;
        best.normal = {};
        best.center = {std::fma(delta.x, interval.entry, origin.x),
            std::fma(delta.y, interval.entry, origin.y),
            std::fma(delta.z, interval.entry, origin.z)};
    }
    // Snap to exact faces so a second sweep starts on the boundary.
    merge_face(interval.normal.x, interval.face.x, best.normal.x, best.center.x);
    merge_face(interval.normal.y, interval.face.y, best.normal.y, best.center.y);
    merge_face(interval.normal.z, interval.face.z, best.normal.z, best.center.z);
    return (FT_ERR_SUCCESS);
}

int32_t physics_sweep_box(const ft_physics_body &body, ft_physics_vector displacement,
    const geometry_aabb3 *obstacles, ft_size_t count, ft_physics_contact &output) noexcept
{
    if ((count != 0U && obstacles == nullptr) || !finite_vector(body.center)
        || !finite_vector(body.half_extent) || !finite_vector(displacement)
        || body.half_extent.x <= 0.0 || body.half_extent.y <= 0.0 || body.half_extent.z <= 0.0)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_physics_vector end = {body.center.x + displacement.x,
        body.center.y + displacement.y, body.center.z + displacement.z};

    if (!finite_vector(end) || count > PTRDIFF_MAX / sizeof(geometry_aabb3))
        return (FT_ERR_OUT_OF_RANGE);
    ft_physics_contact best = {1.0, end, {}};
    ft_size_t index = 0U;

    while (index < count)
    {
        ft_physics_vector lower;
        ft_physics_vector upper;
        int32_t status = expanded_box(obstacles[index++], body.half_extent, lower, upper);
        if (status == FT_ERR_SUCCESS)
            status = sweep_bounds(body, displacement, lower, upper, best);

        if (status != FT_ERR_SUCCESS)
            return (status);
    }
    output = best;
    return (FT_ERR_SUCCESS);
}

int32_t physics_sweep_pair(const ft_physics_body &first, ft_physics_vector relative_motion,
    const ft_physics_body &second, ft_physics_contact &output) noexcept
{
    ft_physics_contact hit;
    int32_t status = physics_sweep_box(second, {}, nullptr, 0U, hit);
    if (status == FT_ERR_SUCCESS)
        status = physics_sweep_box(first, relative_motion, nullptr, 0U, hit);
    if (status != FT_ERR_SUCCESS)
        return (status);
    const ft_physics_vector extent = {first.half_extent.x + second.half_extent.x,
        first.half_extent.y + second.half_extent.y, first.half_extent.z + second.half_extent.z};
    const ft_physics_vector center = second.center;
    const ft_physics_vector low = {center.x - extent.x, center.y - extent.y, center.z - extent.z};
    const ft_physics_vector high = {center.x + extent.x, center.y + extent.y, center.z + extent.z};

    if (!finite_vector(low) || !finite_vector(high))
        return (FT_ERR_OUT_OF_RANGE);
    status = sweep_bounds(first, relative_motion, low, high, hit);
    if (status == FT_ERR_SUCCESS)
        output = hit;
    return (status);
}
