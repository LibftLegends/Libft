#ifndef FT_PHYSICS_PLATFORMER_HPP
# define FT_PHYSICS_PLATFORMER_HPP

#include "../TileCollision/tile_collision.hpp"

struct ft_platformer_settings
{
    double speed = 3.0;
    double acceleration = 0.5;
    double gravity = 0.4;
    double jump = 7.0;
    double fall_limit = 10.0;
    double climb = 2.0;
    uint32_t coyote_ticks = 5U;
    uint32_t buffer_ticks = 5U;
};

struct ft_platformer_input
{
    int32_t horizontal;
    int32_t vertical;
    ft_bool jump_pressed;
    ft_bool drop;
};

struct ft_platformer
{
    ft_box2d body;
    double vx = 0.0;
    double vy = 0.0;
    uint32_t grace = 0U;
    uint32_t buffer = 0U;
    ft_bool grounded = FT_FALSE;
    ft_bool climbing = FT_FALSE;
};

int32_t platformer_step(ft_platformer &player, const ft_platformer_settings &settings,
    ft_platformer_input input, const ft_collision_tile *tiles, ft_size_t count,
    ft_tile_motion &motion) noexcept;

struct ft_platformer_landing
{
    ft_platformer player;
    uint32_t ticks;
};

int32_t platformer_probe_transfer(const ft_platformer &player,
    const ft_platformer_settings &settings, const ft_platformer_input *inputs,
    uint32_t ticks, const ft_collision_tile *tiles, ft_size_t count,
    ft_size_t source, ft_size_t destination, ft_platformer_landing &landing) noexcept;

struct ft_platformer_frame
{
    const ft_collision_tile *tiles;
    ft_platformer_input input;
};

int32_t platformer_probe_timeline(const ft_platformer &player,
    const ft_platformer_settings &settings, const ft_platformer_frame *frames,
    uint32_t ticks, ft_size_t count, ft_size_t source, ft_size_t destination,
    ft_platformer_landing &landing) noexcept;

#endif
