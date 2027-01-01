#ifndef FT_PHYSICS_FLUID_HPP
# define FT_PHYSICS_FLUID_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Physics/TileCollision/tile_collision.hpp"

struct ft_fluid
{
    ft_box2d bounds;
    double current_x;
    double current_y;
    double drag;
    double lift;
};

int32_t fluid_step(ft_box2d body, ft_fluid fluid, double &vx, double &vy) noexcept;

#endif
