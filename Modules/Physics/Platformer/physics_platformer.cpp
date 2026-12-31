#include "platformer.hpp"
#include <algorithm>
#include <cmath>

static ft_bool valid_rate(double value) noexcept
{
    return (value > 0.0 && value <= 1e9);
}

int32_t platformer_step(ft_platformer &player, const ft_platformer_settings &settings,
    ft_platformer_input input, const ft_collision_tile *tiles, ft_size_t count,
    ft_tile_motion &motion) noexcept
{
    if (!valid_rate(settings.speed) || !valid_rate(settings.acceleration)
        || !valid_rate(settings.gravity) || !valid_rate(settings.jump)
        || !valid_rate(settings.fall_limit) || !valid_rate(settings.climb)
        || !std::isfinite(player.vx) || !std::isfinite(player.vy)
        || input.horizontal < -1 || input.horizontal > 1 || input.vertical < -1 || input.vertical > 1)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_tile_motion current = {};
    int32_t status = tile_move(player.body, 0.0, 0.0, tiles, count, input.drop, current);
    if (status)
        return (status);
    ft_platformer next = player;
    const double target = settings.speed * input.horizontal;
    next.vx += std::clamp(target - next.vx, -settings.acceleration, settings.acceleration);
    next.climbing = current.ladder && (input.vertical || next.climbing);
    const ft_bool grounded = player.grounded || (current.grounded && player.vy >= 0.0);
    if (grounded)
        next.grace = settings.coyote_ticks;
    if (input.jump_pressed)
        next.buffer = settings.buffer_ticks;
    const ft_bool jump = !input.drop && (input.jump_pressed || next.buffer)
        && (grounded || next.grace || next.climbing);
    if (jump)
    {
        next.vy = -settings.jump;
        next.grace = 0U;
        next.buffer = 0U;
        next.climbing = FT_FALSE;
    }
    else
    {
        if (input.drop || next.climbing)
            next.grace = 0U;
        else if (!grounded && next.grace)
            --next.grace;
        if (!input.jump_pressed && next.buffer)
            --next.buffer;
        if (next.climbing)
            next.vy = input.vertical * settings.climb;
        else
            next.vy = (std::min)(settings.fall_limit, next.vy + settings.gravity);
    }
    ft_tile_motion moved = {};
    status = tile_move(player.body, next.vx, next.vy, tiles, count,
        input.drop || next.climbing, moved);
    if (status)
        return (status);
    next.body = moved.box;
    next.grounded = moved.grounded;
    next.climbing = next.climbing && moved.ladder;
    if (moved.wall)
        next.vx = 0.0;
    if (moved.grounded || moved.ceiling)
        next.vy = 0.0;
    player = next;
    motion = moved;
    return (FT_ERR_SUCCESS);
}
