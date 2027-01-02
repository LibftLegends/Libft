#include "../../Modules/Physics/Platformer/platformer.hpp"
#include <cstdio>

static int32_t check_transfer(int32_t x, int32_t y, int32_t speed,
    uint32_t wait, uint32_t &landings)
{
    const ft_platformer_settings settings{1, 1, 1, 3, 5, 1};
    const ft_platformer start{{0, -1, 1, 1}};
    ft_collision_tile tiles[12][2]{};
    ft_platformer_frame frames[12]{};
    double position = x;
    uint32_t tick = 0;
    while (tick < 12)
    {
        if (tick == 6)
            speed = -speed;
        tiles[tick][0] = {{0, 0, 1, 1}, FT_TILE_ONE_WAY};
        tiles[tick][1] = {{position, static_cast<double>(y), 2, 1},
            FT_TILE_PLATFORM, speed * 0.25, 0};
        position += tiles[tick][1].dx;
        frames[tick].tiles = tiles[tick];
        if (tick >= wait)
            frames[tick].input.horizontal = 1;
        if (tick == wait)
            frames[tick].input.jump_pressed = FT_TRUE;
        ++tick;
    }
    ft_platformer live = start;
    ft_platformer_landing landing{};
    landing.ticks = 99;
    tick = 0;
    while (tick < 12)
    {
        ft_tile_motion motion{};
        if (platformer_step(live, settings, frames[tick].input, tiles[tick], 2, motion))
            return (1);
        ++tick;
        const int32_t status = platformer_probe_timeline(start, settings, frames,
            tick, 2, 0, 1, landing);
        if (motion.grounded && motion.support == 1)
        {
            if (status || landing.ticks != tick || landing.player.body.x != live.body.x
                || landing.player.body.y != live.body.y || landing.player.vx != live.vx
                || landing.player.vy != live.vy || landing.player.grounded != live.grounded
                || landing.player.grace != live.grace || landing.player.buffer != live.buffer
                || landing.player.climbing != live.climbing)
                return (2);
            ++landings;
            return (0);
        }
        if (status != FT_ERR_NOT_FOUND || landing.ticks != 99)
            return (3);
    }
    return (0);
}

int main()
{
    uint32_t landings = 0;
    uint32_t trial = 0;
    while (trial < 12U * 9U * 9U * 5U)
    {
        const int32_t x = static_cast<int32_t>(trial % 12) + 2;
        const int32_t y = static_cast<int32_t>(trial / 12 % 9) - 4;
        const int32_t speed = static_cast<int32_t>(trial / 108 % 9) - 4;
        const int32_t status = check_transfer(x, y, speed, trial / 972, landings);
        if (status)
        {
            std::printf("Trial %u failed with %d\n", trial, status);
            return (status);
        }
        ++trial;
    }
    std::printf("%u plans, %u landings and %u misses matched gameplay\n",
        trial, landings, trial - landings);
    if (!landings || landings == trial)
        return (4);
    return (0);
}
