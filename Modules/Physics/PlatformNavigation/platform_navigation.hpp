#ifndef FT_PHYSICS_PLATFORM_NAVIGATION_HPP
# define FT_PHYSICS_PLATFORM_NAVIGATION_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Physics/TileCollision/tile_collision.hpp"

struct ft_platform_limits
{
    double walk_gap;
    double jump_gap;
    double rise;
    double drop;
    double climb;
};

struct ft_platform_connection
{
    ft_size_t from;
    ft_size_t to;
    uint32_t action;
};

int32_t platform_connections(const ft_box2d *surfaces, ft_size_t count,
    const ft_box2d *ladders, ft_size_t ladder_count, ft_platform_limits limits,
    ft_platform_connection *output, ft_size_t capacity, ft_size_t &written) noexcept;

int32_t platform_connection_options(const ft_box2d *surfaces, ft_size_t count,
    const ft_box2d *ladders, ft_size_t ladder_count, ft_platform_limits limits,
    ft_platform_connection *output, ft_size_t capacity, ft_size_t &written) noexcept;

#endif
