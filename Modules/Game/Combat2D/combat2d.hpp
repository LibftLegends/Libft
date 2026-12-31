#ifndef FT_GAME_COMBAT2D_HPP
# define FT_GAME_COMBAT2D_HPP

#include "../../Physics/TileCollision/tile_collision.hpp"

struct ft_fighter
{
    ft_box2d hurtbox;
    uint32_t health;
    uint32_t invulnerable = 0U;
    uint64_t last_attack = 0U;
    double vx = 0.0;
    double vy = 0.0;
};

struct ft_strike
{
    ft_box2d hitbox;
    uint64_t id;
    uint32_t damage;
    uint32_t immunity;
    double knockback_x;
    double knockback_y;
};

struct ft_hit_result
{
    uint32_t damage;
    ft_bool defeated;
};

int32_t combat2d_hit(ft_fighter &target, const ft_strike &attack, ft_hit_result &hit) noexcept;
void combat2d_tick(ft_fighter &target) noexcept;

#endif
