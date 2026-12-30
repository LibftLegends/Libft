#ifndef FT_PHYSICS_WORLD_HPP
# define FT_PHYSICS_WORLD_HPP

#include "../Constraint/constraint.hpp"

struct ft_world_joint
{
    ft_size_t first;
    ft_size_t second;
    ft_physics_constraint constraint;
    ft_physics_vector anchor = {};
};

struct ft_physics_world
{
    ft_rigid_body *bodies = nullptr;
    ft_size_t count = 0U;
    const geometry_aabb3 *walls = nullptr;
    ft_size_t wall_count = 0U;
    const ft_world_joint *joints = nullptr;
    ft_size_t joint_count = 0U;
    ft_physics_vector gravity = {};
    uint64_t tick = 0U;
};

int32_t physics_world_step(ft_physics_world &world, double seconds,
    ft_rigid_body *scratch, ft_size_t capacity) noexcept;

#endif
