#include "geometry.hpp"
#include "geometry_pair_lock.hpp"
#include "../Math/math_vector_norm.hpp"
#include <cmath>

template <ft_size_t Dimensions>
static ft_bool geometry_radii_overlap(const double (&first)[Dimensions],
    const double (&second)[Dimensions], double first_radius, double second_radius)
{
    double radius_sum = first_radius + second_radius;
    double delta[Dimensions];
    ft_size_t axis = 0;

    // Halve before subtracting when even the sum of two finite radii overflows.
    if (std::isinf(radius_sum) && std::isfinite(first_radius)
        && std::isfinite(second_radius))
    {
        radius_sum = first_radius * 0.5 + second_radius * 0.5;
        while (axis < Dimensions)
        {
            delta[axis] = first[axis] * 0.5 - second[axis] * 0.5;
            ++axis;
        }
    }
    else
    {
        while (axis < Dimensions)
        {
            delta[axis] = first[axis] - second[axis];
            ++axis;
        }
    }
    const double squared_radius = radius_sum * radius_sum;
    if (std::isnormal(squared_radius))
        return (!(math_vector_norm_squared(delta) > squared_radius));
    return (!(math_vector_length(delta) > std::fabs(radius_sum)));
}

ft_bool    intersect_aabb(const aabb &first, const aabb &second)
{
    const pt_recursive_mutex *lower = first._mutex;
    const pt_recursive_mutex *upper = second._mutex;
    if (geometry_lock_pair(lower, upper) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    const ft_bool separated = first._maximum_x < second._minimum_x
        || first._minimum_x > second._maximum_x
        || first._maximum_y < second._minimum_y
        || first._minimum_y > second._maximum_y;
    geometry_unlock_pair(lower, upper);
    return (!separated);
}

ft_bool    intersect_circle(const circle &first, const circle &second)
{
    const pt_recursive_mutex *lower = first._mutex;
    const pt_recursive_mutex *upper = second._mutex;
    if (geometry_lock_pair(lower, upper) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    const double first_center[2] = {first._center_x, first._center_y};
    const double second_center[2] = {second._center_x, second._center_y};
    const double first_radius = first._radius;
    const double second_radius = second._radius;
    geometry_unlock_pair(lower, upper);
    return (geometry_radii_overlap(first_center, second_center, first_radius, second_radius));
}

ft_bool    intersect_sphere(const sphere &first, const sphere &second)
{
    const pt_recursive_mutex *lower = first._mutex;
    const pt_recursive_mutex *upper = second._mutex;
    if (geometry_lock_pair(lower, upper) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    const double first_center[3] = {first._center_x, first._center_y, first._center_z};
    const double second_center[3] = {second._center_x, second._center_y, second._center_z};
    const double first_radius = first._radius;
    const double second_radius = second._radius;
    geometry_unlock_pair(lower, upper);
    return (geometry_radii_overlap(first_center, second_center, first_radius, second_radius));
}
