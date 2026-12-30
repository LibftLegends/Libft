#ifndef FT_PHYSICS_CONSTRAINT_HPP
# define FT_PHYSICS_CONSTRAINT_HPP

#include "../RigidBody/rigid_body.hpp"

enum ft_constraint_kind : uint8_t
{
    FT_DISTANCE_JOINT,
    FT_ROPE,
    FT_SPRING
};

struct ft_physics_constraint
{
    ft_constraint_kind kind = FT_DISTANCE_JOINT;
    double length = 0.0;
    double stiffness = 0.0;
    double damping = 0.0;
};

int32_t physics_constrain_pair(ft_rigid_body &first, ft_rigid_body &second,
    const ft_physics_constraint &constraint) noexcept;
int32_t physics_constrain_anchor(ft_rigid_body &body, ft_physics_vector anchor,
    const ft_physics_constraint &constraint) noexcept;
int32_t physics_limit_motion(ft_rigid_body &body, ft_physics_vector minimum,
    ft_physics_vector maximum) noexcept;

#endif
