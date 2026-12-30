#include "constraint.hpp"
#include <algorithm>
#include <cmath>

static ft_bool finite_vector(ft_physics_vector value) noexcept
{
    return (std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z));
}

static ft_physics_vector difference(ft_physics_vector first, ft_physics_vector second) noexcept
{
    return (ft_physics_vector{first.x - second.x, first.y - second.y, first.z - second.z});
}

static ft_physics_vector shift(ft_physics_vector point, ft_physics_vector axis, double amount) noexcept
{
    return (ft_physics_vector{std::fma(axis.x, amount, point.x), std::fma(axis.y, amount, point.y),
        std::fma(axis.z, amount, point.z)});
}

static int32_t solve(ft_rigid_body &first, ft_rigid_body &second, ft_bool fixed,
    const ft_physics_constraint &constraint) noexcept
{
    if (constraint.kind > FT_SPRING || !std::isfinite(constraint.length) || constraint.length < 0.0
        || !std::isfinite(constraint.stiffness) || constraint.stiffness < 0.0
        || !std::isfinite(constraint.damping) || constraint.damping < 0.0
        || !physics_body_valid(first)
        || !physics_body_valid(second))
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_physics_vector delta = difference(second.shape.center, first.shape.center);
    const ft_physics_vector relative = difference(second.velocity, first.velocity);
    const double length = std::hypot(delta.x, delta.y, delta.z);
    const double error = length - constraint.length;

    if (!std::isfinite(length) || !finite_vector(relative))
        return (FT_ERR_OUT_OF_RANGE);
    if (constraint.kind == FT_ROPE && error < 0.0)
        return (FT_ERR_SUCCESS);
    ft_physics_vector axis = {1.0, 0.0, 0.0};
    if (length > 0.0)
        axis = {delta.x / length, delta.y / length, delta.z / length};
    double speed = relative.x * axis.x + relative.y * axis.y + relative.z * axis.z;
    if (!std::isfinite(speed))
        return (FT_ERR_OUT_OF_RANGE);
    if (constraint.kind == FT_SPRING)
    {
        const double magnitude = constraint.stiffness * error + constraint.damping * speed;
        if (!std::isfinite(magnitude))
            return (FT_ERR_OUT_OF_RANGE);
        first.force = shift(first.force, axis, magnitude);
        if (!fixed)
            second.force = shift(second.force, axis, -magnitude);
        if (!finite_vector(first.force) || !finite_vector(second.force))
            return (FT_ERR_OUT_OF_RANGE);
        return (FT_ERR_SUCCESS);
    }
    double weight = 1.0;
    double other = 0.0;
    if (!fixed)
    {
        const double scale = std::max(first.mass, second.mass);
        const double sum = first.mass / scale + second.mass / scale;
        weight = (second.mass / scale) / sum;
        other = (first.mass / scale) / sum;
    }
    if (constraint.kind == FT_ROPE && speed < 0.0)
        speed = 0.0;
    first.shape.center = shift(first.shape.center, axis, error * weight);
    second.shape.center = shift(second.shape.center, axis, -error * other);
    if (constraint.length <= 0.0)
    {
        first.velocity = shift(first.velocity, relative, weight);
        second.velocity = shift(second.velocity, relative, -other);
    }
    else
    {
        first.velocity = shift(first.velocity, axis, speed * weight);
        second.velocity = shift(second.velocity, axis, -speed * other);
    }
    if (!finite_vector(first.velocity) || !finite_vector(second.velocity)
        || !finite_vector(first.shape.center) || !finite_vector(second.shape.center))
        return (FT_ERR_OUT_OF_RANGE);
    return (FT_ERR_SUCCESS);
}

int32_t physics_constrain_pair(ft_rigid_body &first, ft_rigid_body &second,
    const ft_physics_constraint &constraint) noexcept
{
    if (&first == &second)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_rigid_body left = first;
    ft_rigid_body right = second;
    const int32_t status = solve(left, right, FT_FALSE, constraint);
    if (status == FT_ERR_SUCCESS)
    {
        first = left;
        second = right;
    }
    return (status);
}

int32_t physics_constrain_anchor(ft_rigid_body &body, ft_physics_vector anchor,
    const ft_physics_constraint &constraint) noexcept
{
    ft_rigid_body moving = body;
    ft_rigid_body fixed;
    fixed.shape.center = anchor;
    const int32_t status = solve(moving, fixed, FT_TRUE, constraint);
    if (status == FT_ERR_SUCCESS)
        body = moving;
    return (status);
}

static void limit_axis(double &position, double &speed, double low, double high) noexcept
{
    position = std::clamp(position, low, high);
    if ((position <= low && speed < 0.0) || (position >= high && speed > 0.0))
        speed = 0.0;
    return ;
}

int32_t physics_limit_motion(ft_rigid_body &body, ft_physics_vector minimum,
    ft_physics_vector maximum) noexcept
{
    if (!finite_vector(minimum) || !finite_vector(maximum)
        || minimum.x > maximum.x || minimum.y > maximum.y || minimum.z > maximum.z
        || !physics_body_valid(body))
        return (FT_ERR_INVALID_ARGUMENT);
    limit_axis(body.shape.center.x, body.velocity.x, minimum.x, maximum.x);
    limit_axis(body.shape.center.y, body.velocity.y, minimum.y, maximum.y);
    limit_axis(body.shape.center.z, body.velocity.z, minimum.z, maximum.z);
    return (FT_ERR_SUCCESS);
}
