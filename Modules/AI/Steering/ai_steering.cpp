#include "steering.hpp"
#include <algorithm>
#include <cmath>

static ft_bool finite_vector(ft_physics_vector value) noexcept
{
    return (std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z));
}

static ft_physics_vector scaled(ft_physics_vector value, double length, double magnitude) noexcept
{
    if (length <= 0.0)
        return (ft_physics_vector{});
    return (ft_physics_vector{value.x / length * magnitude,
        value.y / length * magnitude, value.z / length * magnitude});
}

int32_t ai_steer(const ft_steering &limits, ft_steering_mode mode, ft_physics_vector position,
    ft_physics_vector velocity, ft_physics_vector target, double seconds,
    ft_physics_vector &output) noexcept
{
    if (!finite_vector(position) || !finite_vector(velocity) || !finite_vector(target)
        || !std::isfinite(seconds) || seconds <= 0.0 || mode > FT_STEER_ARRIVE
        || !std::isfinite(limits.speed) || limits.speed < 0.0
        || !std::isfinite(limits.acceleration) || limits.acceleration < 0.0
        || !std::isfinite(limits.slow_radius) || limits.slow_radius < 0.0
        || (mode == FT_STEER_ARRIVE && limits.slow_radius <= 0.0))
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_physics_vector direction = {target.x - position.x, target.y - position.y,
        target.z - position.z};
    const double distance = std::hypot(direction.x, direction.y, direction.z);
    const double change = limits.acceleration * seconds;
    if (!std::isfinite(distance) || !std::isfinite(change))
        return (FT_ERR_OUT_OF_RANGE);
    double speed = limits.speed;
    if (mode == FT_STEER_FLEE)
        speed = -speed;
    if (mode == FT_STEER_ARRIVE)
        speed = std::min(speed * std::min(1.0, distance / limits.slow_radius), distance / seconds);
    const ft_physics_vector desired = scaled(direction, distance, speed);
    const ft_physics_vector delta = {desired.x - velocity.x, desired.y - velocity.y,
        desired.z - velocity.z};
    const double length = std::hypot(delta.x, delta.y, delta.z);
    if (!std::isfinite(length))
        return (FT_ERR_OUT_OF_RANGE);
    if (length <= change)
        output = desired;
    else
    {
        const ft_physics_vector adjustment = scaled(delta, length, change);
        output = {velocity.x + adjustment.x, velocity.y + adjustment.y, velocity.z + adjustment.z};
    }
    return (FT_ERR_SUCCESS);
}

int32_t ai_steer_avoid(const ft_physics_body &body, ft_physics_vector velocity,
    double horizon, const geometry_aabb3 *walls, ft_size_t count,
    ft_physics_vector &output) noexcept
{
    if (!finite_vector(velocity) || !std::isfinite(horizon) || horizon <= 0.0)
        return (FT_ERR_INVALID_ARGUMENT);
    // Each prediction removes at least one blocked component. Recheck
    // from the original position because the redirected path can hit another wall.
    uint32_t pass = 0U;
    while (pass++ < 3U)
    {
        const ft_physics_vector delta = {velocity.x * horizon, velocity.y * horizon,
            velocity.z * horizon};
        if (!finite_vector(delta))
            return (FT_ERR_OUT_OF_RANGE);
        ft_physics_contact contact;
        const int32_t status = physics_sweep_box(body, delta, walls, count, contact);
        if (status != FT_ERR_SUCCESS)
            return (status);
        if (contact.fraction >= 1.0)
            break ;
        if (std::abs(contact.normal.x) > 0.0)
            velocity.x = 0.0;
        if (std::abs(contact.normal.y) > 0.0)
            velocity.y = 0.0;
        if (std::abs(contact.normal.z) > 0.0)
            velocity.z = 0.0;
    }
    output = velocity;
    return (FT_ERR_SUCCESS);
}
