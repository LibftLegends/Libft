#ifndef FT_PHYSICS_RAYCAST_HPP
# define FT_PHYSICS_RAYCAST_HPP

#include "../Collision/collision.hpp"

struct ft_physics_hit
{
    ft_size_t index;
    double distance;
    ft_physics_vector point;
    ft_physics_vector normal;
};

int32_t physics_raycast(ft_physics_vector origin, ft_physics_vector direction,
    double range, const geometry_aabb3 *boxes, ft_size_t count, ft_physics_hit &hit) noexcept;
int32_t physics_visible(ft_physics_vector origin, ft_physics_vector target,
    const geometry_aabb3 *boxes, ft_size_t count, ft_bool &visible) noexcept;

#endif
