#ifndef FT_GAME_PROJECTILE_HPP
# define FT_GAME_PROJECTILE_HPP

#include "../../Physics/TileCollision/tile_collision.hpp"

struct ft_projectile
{
    ft_box2d body;
    double vx;
    double vy;
    double gravity;
    uint32_t ticks;
};

struct ft_projectile_impact
{
    ft_size_t target = SIZE_MAX;
    double fraction = 1.0;
    int32_t normal_x = 0;
    int32_t normal_y = 0;
};

int32_t projectile_step(ft_projectile &shot, const ft_box2d *targets,
    ft_size_t count, ft_projectile_impact &impact) noexcept;

#endif
