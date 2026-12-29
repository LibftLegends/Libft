#ifndef FT_PHYSICS_CHARACTER_HPP
# define FT_PHYSICS_CHARACTER_HPP

#include "../Collision/collision.hpp"

struct ft_character_motion
{
    ft_physics_vector center;
    ft_physics_vector normal;
};

int32_t physics_move_character(const ft_physics_body &body, ft_physics_vector displacement,
    const geometry_aabb3 *obstacles, ft_size_t count, ft_character_motion &output) noexcept;

#endif
