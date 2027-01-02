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

static ft_bool continuous_tiles(const ft_collision_tile *before,
    const ft_collision_tile *after, ft_size_t count) noexcept
{
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_collision_tile &previous = before[index];
        const ft_collision_tile &current = after[index];
        if (previous.type != current.type || std::abs(previous.box.width - current.box.width) > 0.0
            || std::abs(previous.box.height - current.box.height) > 0.0
            || std::abs(previous.box.x + previous.dx - current.box.x) > 0.0
            || std::abs(previous.box.y + previous.dy - current.box.y) > 0.0)
            return (FT_FALSE);
        ++index;
    }
    return (FT_TRUE);
}

static int32_t replay_transfer(ft_platformer trial, const ft_platformer_settings &settings,
    const ft_platformer_input *inputs, const ft_collision_tile *tiles,
    const ft_platformer_frame *frames, uint32_t ticks, ft_size_t count,
    ft_size_t source, ft_size_t destination, ft_platformer_landing &landing) noexcept
{
    ft_bool departed = FT_FALSE;
    uint32_t elapsed = 0;
    while (elapsed < ticks)
    {
        ft_platformer_input input{};
        if (frames)
        {
            const ft_platformer_frame &frame = frames[elapsed];
            if (!frame.tiles || (elapsed && !continuous_tiles(tiles, frame.tiles, count)))
                return (FT_ERR_INVALID_ARGUMENT);
            tiles = frame.tiles;
            input = frame.input;
        }
        else
            input = inputs[elapsed];
        ft_tile_motion motion{};
        const int32_t status = platformer_step(trial, settings, input, tiles, count, motion);
        if (status != FT_ERR_SUCCESS)
            return (status);
        ++elapsed;
        if (motion.wall || motion.ceiling)
            return (FT_ERR_NOT_FOUND);
        if (!motion.grounded)
            departed = FT_TRUE;
        else if (motion.support == destination)
        {
            landing = {trial, elapsed};
            return (FT_ERR_SUCCESS);
        }
        else if (departed || motion.support != source)
            return (FT_ERR_NOT_FOUND);
    }
    return (FT_ERR_NOT_FOUND);
}

int32_t platformer_probe_transfer(const ft_platformer &player,
    const ft_platformer_settings &settings, const ft_platformer_input *inputs,
    uint32_t ticks, const ft_collision_tile *tiles, ft_size_t count,
    ft_size_t source, ft_size_t destination, ft_platformer_landing &landing) noexcept
{
    if (!tiles || !inputs || !ticks || source >= count || destination >= count
        || source == destination)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_tile_motion motion{};
    int32_t status = tile_move(player.body, 0, 0, tiles, count, FT_FALSE, motion);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_size_t index = 0;
    while (index < count)
    {
        if (std::abs(tiles[index].dx) > 0.0 || std::abs(tiles[index].dy) > 0.0)
            return (FT_ERR_INVALID_OPERATION);
        ++index;
    }
    if (!motion.grounded || motion.support != source)
        return (FT_ERR_INVALID_STATE);
    return (replay_transfer(player, settings, inputs, tiles, nullptr, ticks, count,
        source, destination, landing));
}

int32_t platformer_probe_timeline(const ft_platformer &player,
    const ft_platformer_settings &settings, const ft_platformer_frame *frames,
    uint32_t ticks, ft_size_t count, ft_size_t source, ft_size_t destination,
    ft_platformer_landing &landing) noexcept
{
    if (!frames || !ticks || !frames[0].tiles || source >= count
        || destination >= count || source == destination)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_collision_tile))
        return (FT_ERR_OUT_OF_RANGE);
    // Inspect the starting support before any platform carries the player.
    ft_collision_tile support = frames[0].tiles[source];
    support.dx = 0;
    support.dy = 0;
    ft_tile_motion motion{};
    const int32_t status = tile_move(player.body, 0, 0, &support, 1, FT_FALSE, motion);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (!motion.grounded)
        return (FT_ERR_INVALID_STATE);
    return (replay_transfer(player, settings, nullptr, frames[0].tiles, frames, ticks,
        count, source, destination, landing));
}
