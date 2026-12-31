#ifndef FT_AI_STEERING_HPP
# define FT_AI_STEERING_HPP

#include "../../Physics/Collision/collision.hpp"

enum ft_steering_mode : uint8_t
{
    FT_STEER_SEEK,
    FT_STEER_FLEE,
    FT_STEER_ARRIVE
};

struct ft_steering
{
    double speed;
    double acceleration;
    double slow_radius;
};

int32_t ai_steer(const ft_steering &limits, ft_steering_mode mode, ft_physics_vector position,
    ft_physics_vector velocity, ft_physics_vector target, double seconds,
    ft_physics_vector &output) noexcept;
int32_t ai_steer_avoid(const ft_physics_body &body, ft_physics_vector velocity,
    double horizon, const geometry_aabb3 *walls, ft_size_t count,
    ft_physics_vector &output) noexcept;

#endif
