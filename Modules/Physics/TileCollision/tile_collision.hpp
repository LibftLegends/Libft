#ifndef FT_PHYSICS_TILE_COLLISION_HPP
# define FT_PHYSICS_TILE_COLLISION_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_box2d
{
    double x;
    double y;
    double width;
    double height;
};

constexpr uint32_t FT_TILE_SOLID = 1U;
constexpr uint32_t FT_TILE_ONE_WAY = 2U;
constexpr uint32_t FT_TILE_LADDER = 3U;
constexpr uint32_t FT_TILE_RISE_RIGHT = 4U;
constexpr uint32_t FT_TILE_RISE_LEFT = 5U;
constexpr uint32_t FT_TILE_PLATFORM = 6U;

struct ft_collision_tile
{
    ft_box2d box;
    uint32_t type;
    double dx = 0.0;
    double dy = 0.0;
};

struct ft_tile_motion
{
    ft_box2d box;
    ft_bool wall = FT_FALSE;
    ft_bool ceiling = FT_FALSE;
    ft_bool grounded = FT_FALSE;
    ft_bool ladder = FT_FALSE;
    ft_size_t support = SIZE_MAX;
};

ft_bool box2d_valid(ft_box2d box) noexcept;
ft_bool box2d_overlap(ft_box2d a, ft_box2d b) noexcept;
int32_t tile_move(ft_box2d body, double dx, double dy, const ft_collision_tile *tiles,
    ft_size_t count, ft_bool drop, ft_tile_motion &result) noexcept;

#endif
