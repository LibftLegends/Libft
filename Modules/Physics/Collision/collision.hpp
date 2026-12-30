#ifndef FT_PHYSICS_COLLISION_HPP
# define FT_PHYSICS_COLLISION_HPP

#include "../../Numerics/Geometry/geometry_3d.hpp"

struct ft_physics_vector
{
    double x;
    double y;
    double z;
};

struct ft_physics_body
{
    ft_physics_vector center;
    ft_physics_vector half_extent;
};

// Each blocked axis carries the outward face sign. Zero on all axes
// means that the entire displacement was clear.
struct ft_physics_contact
{
    double fraction;
    ft_physics_vector center;
    ft_physics_vector normal;
};

int32_t physics_sweep_box(const ft_physics_body &body, ft_physics_vector displacement,
    const geometry_aabb3 *obstacles, ft_size_t count, ft_physics_contact &output) noexcept;
int32_t physics_sweep_pair(const ft_physics_body &first, ft_physics_vector relative_motion,
    const ft_physics_body &second, ft_physics_contact &output) noexcept;

#endif
