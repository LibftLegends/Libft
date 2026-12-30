#ifndef FT_PHYSICS_RIGID_BODY_HPP
# define FT_PHYSICS_RIGID_BODY_HPP

#include "../Collision/collision.hpp"

struct ft_rigid_body
{
    ft_physics_body shape = {{}, {0.5, 0.5, 0.5}};
    ft_physics_vector velocity = {};
    ft_physics_vector force = {};
    double mass = 1.0;
    double restitution = 0.0;
};

ft_bool physics_body_valid(const ft_rigid_body &body) noexcept;
int32_t physics_apply_force(ft_rigid_body &body, ft_physics_vector force) noexcept;
int32_t physics_apply_impulse(ft_rigid_body &body, ft_physics_vector impulse) noexcept;
int32_t physics_integrate_velocity(ft_rigid_body &body, double seconds,
    ft_physics_vector gravity) noexcept;
int32_t physics_step_body(ft_rigid_body &body, double seconds, ft_physics_vector gravity,
    const geometry_aabb3 *obstacles, ft_size_t count) noexcept;
int32_t physics_resolve_contact(ft_rigid_body &first, ft_rigid_body &second,
    ft_physics_vector normal) noexcept;

#endif
