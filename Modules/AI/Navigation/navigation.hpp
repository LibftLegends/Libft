#ifndef FT_AI_NAVIGATION_HPP
# define FT_AI_NAVIGATION_HPP

#include "../../Physics/Collision/collision.hpp"

struct ft_navigation
{
    ft_physics_body body;
    ft_size_t next = 0U;
    ft_bool blocked = FT_FALSE;
};

int32_t ai_navigation_step(ft_navigation &agent, const ft_physics_vector *route,
    ft_size_t count, double distance, const geometry_aabb3 *walls, ft_size_t wall_count) noexcept;
int32_t ai_navigation_shortcut(ft_navigation &agent, const ft_physics_vector *route,
    ft_size_t count, const geometry_aabb3 *walls, ft_size_t wall_count) noexcept;

#endif
