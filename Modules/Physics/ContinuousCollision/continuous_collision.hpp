#ifndef FT_PHYSICS_CONTINUOUS_COLLISION_HPP
# define FT_PHYSICS_CONTINUOUS_COLLISION_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Physics/TileCollision/tile_collision.hpp"

struct ft_sweep_hit
{
    ft_size_t index;
    double fraction;
    int32_t normal_x;
    int32_t normal_y;
};

int32_t sweep_tiles(ft_box2d body, double dx, double dy, const ft_collision_tile *tiles,
    ft_size_t count, ft_sweep_hit &hit) noexcept;

#endif
