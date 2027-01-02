#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/Platformer/platformer.hpp"
#include <limits>

FT_TEST(test_physics_platformer_jump)
{
    ft_platformer player = {{0, 0, 2, 2}};
    ft_collision_tile tile = {{-2, 2, 6, 2}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    ft_platformer_settings config = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_step(player, config, {1, 0, FT_TRUE, FT_FALSE}, &tile, 1U, motion));
    FT_ASSERT_DOUBLE_EQ(-7.0, player.body.y);
    FT_ASSERT_DOUBLE_EQ(0.5, player.vx);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_step(player, config, {0, 0, FT_TRUE, FT_FALSE}, &tile, 1U, motion));
    FT_ASSERT_DOUBLE_EQ(-6.6, player.vy);
    FT_ASSERT_DOUBLE_EQ(0.0, player.vx);
    return (1);
}

FT_TEST(test_physics_platformer_grace)
{
    ft_platformer player = {{0, 0, 2, 2}};
    ft_collision_tile tile = {{-2, 2, 6, 2}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    ft_platformer_settings config = {};
    config.speed = 6;
    config.acceleration = 6;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_step(player, config, {1, 0, 0, 0}, &tile, 1U, motion));
    FT_ASSERT(!player.grounded);
    FT_ASSERT_EQ(5U, player.grace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_step(player, config, {0, 0, 1, 0}, &tile, 1U, motion));
    FT_ASSERT_DOUBLE_EQ(-7.0, player.vy);
    FT_ASSERT_EQ(0U, player.grace);
    return (1);
}

FT_TEST(test_physics_platformer_expired)
{
    ft_platformer player = {{0, 0, 2, 2}};
    ft_collision_tile tile = {{-2, 2, 6, 2}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    ft_platformer_settings config = {};
    player.body.x = 20;
    player.grace = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_step(player, config, {}, &tile, 1U, motion));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_step(player, config, {0, 0, 1, 0}, &tile, 1U, motion));
    FT_ASSERT(player.vy > 0.0);
    return (1);
}

FT_TEST(test_physics_platformer_buffer)
{
    ft_platformer player = {{0, 0, 2, 2}};
    ft_collision_tile tile = {{-2, 2, 6, 2}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    ft_platformer_settings config = {};
    player.body.y = -1;
    player.vy = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_step(player, config, {0, 0, 1, 0}, &tile, 1U, motion));
    FT_ASSERT(player.grounded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_step(player, config, {}, &tile, 1U, motion));
    FT_ASSERT_DOUBLE_EQ(-7.0, player.vy);
    FT_ASSERT_EQ(0U, player.buffer);
    return (1);
}

FT_TEST(test_physics_platformer_climb)
{
    ft_platformer player = {{0, 0, 2, 2}};
    ft_collision_tile tile = {{-2, 2, 6, 2}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    ft_platformer_settings config = {};
    tile = {{0, -8, 3, 12}, FT_TILE_LADDER};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_step(player, config, {0, -1, 0, 0}, &tile, 1U, motion));
    FT_ASSERT(player.climbing);
    FT_ASSERT_DOUBLE_EQ(-2.0, player.body.y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_step(player, config, {}, &tile, 1U, motion));
    FT_ASSERT_DOUBLE_EQ(-2.0, player.body.y);
    return (1);
}

FT_TEST(test_physics_platformer_terminal)
{
    ft_platformer player = {{0, 0, 2, 2}};
    ft_collision_tile tile = {{-2, 2, 6, 2}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    ft_platformer_settings config = {};
    player.body.x = 10;
    player.vy = 99;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_step(player, config, {}, &tile, 1U, motion));
    FT_ASSERT_DOUBLE_EQ(10.0, player.vy);
    return (1);
}

FT_TEST(test_physics_platformer_invalid_speed)
{
    ft_platformer player = {{0, 0, 2, 2}};
    ft_collision_tile tile = {{-2, 2, 6, 2}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    ft_platformer_settings config = {};
    ft_platformer_input input = {};
    config.speed = -1;
    motion.box.x = 7;
    FT_ASSERT(platformer_step(player, config, input, &tile, 1U, motion) != FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(0.0, player.body.y);
    FT_ASSERT_DOUBLE_EQ(7.0, motion.box.x);
    return (1);
}

FT_TEST(test_physics_platformer_invalid_gravity)
{
    ft_platformer player = {{0, 0, 2, 2}};
    ft_collision_tile tile = {{-2, 2, 6, 2}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    ft_platformer_settings config = {};
    ft_platformer_input input = {};
    config.gravity = 0;
    motion.box.x = 7;
    FT_ASSERT(platformer_step(player, config, input, &tile, 1U, motion) != FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(0.0, player.body.y);
    FT_ASSERT_DOUBLE_EQ(7.0, motion.box.x);
    return (1);
}

FT_TEST(test_physics_platformer_bad_wall)
{
    ft_platformer player = {{0, 0, 2, 2}};
    ft_collision_tile tile = {{-2, 2, 6, 2}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    ft_platformer_settings config = {};
    ft_platformer_input input = {};
    tile.box.height = 0;
    motion.box.x = 7;
    FT_ASSERT(platformer_step(player, config, input, &tile, 1U, motion) != FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(0.0, player.body.y);
    FT_ASSERT_DOUBLE_EQ(7.0, motion.box.x);
    return (1);
}

FT_TEST(test_physics_platformer_invalid_axis)
{
    ft_platformer player = {{0, 0, 2, 2}};
    ft_collision_tile tile = {{-2, 2, 6, 2}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    ft_platformer_settings config = {};
    ft_platformer_input input = {};
    input.horizontal = 2;
    motion.box.x = 7;
    FT_ASSERT(platformer_step(player, config, input, &tile, 1U, motion) != FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(0.0, player.body.y);
    FT_ASSERT_DOUBLE_EQ(7.0, motion.box.x);
    return (1);
}

FT_TEST(test_physics_platformer_nan)
{
    ft_platformer player = {{0, 0, 2, 2}};
    ft_collision_tile tile = {{-2, 2, 6, 2}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    ft_platformer_settings config = {};
    ft_platformer_input input = {};
    config.jump = std::numeric_limits<double>::quiet_NaN();
    motion.box.x = 7;
    FT_ASSERT(platformer_step(player, config, input, &tile, 1U, motion) != FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(0.0, player.body.y);
    FT_ASSERT_DOUBLE_EQ(7.0, motion.box.x);
    return (1);
}

FT_TEST(test_physics_platformer_probe_jump)
{
    const ft_platformer player{{0, -1, 1, 1}};
    const ft_platformer_settings settings{1, 1, 1, 2, 5, 1};
    const ft_platformer_input inputs[5] = {{1, 0, 1, 0}, {1, 0, 0, 0},
        {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}};
    ft_collision_tile tiles[3] = {{{0, 0, 2, 1}, FT_TILE_ONE_WAY},
        {{5, 0, 3, 1}, FT_TILE_ONE_WAY}, {{0, -3, 4, 1}, FT_TILE_SOLID}};
    ft_platformer_landing landing{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_probe_transfer(player, settings,
            inputs, 5, tiles, 2, 0, 1, landing));
    FT_ASSERT_EQ(5U, landing.ticks);
    FT_ASSERT_DOUBLE_EQ(5.0, landing.player.body.x);
    FT_ASSERT(landing.player.grounded);
    FT_ASSERT_DOUBLE_EQ(0.0, player.body.x);
    landing.ticks = 99;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, platformer_probe_transfer(player, settings,
            inputs, 4, tiles, 2, 0, 1, landing));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, platformer_probe_transfer(player, settings,
            inputs, 5, tiles, 3, 0, 1, landing));
    tiles[2].box = {3, -6, 1, 6};
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, platformer_probe_transfer(player, settings,
            inputs, 5, tiles, 3, 0, 1, landing));
    tiles[2] = {{4, -2, 1, 1}, FT_TILE_ONE_WAY};
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, platformer_probe_transfer(player, settings,
            inputs, 5, tiles, 3, 0, 1, landing));
    FT_ASSERT_EQ(99U, landing.ticks);
    FT_ASSERT_DOUBLE_EQ(5.0, landing.player.body.x);
    return (1);
}

FT_TEST(test_physics_platformer_probe_drop_and_climb)
{
    const ft_platformer player{{0, -1, 1, 1}};
    const ft_platformer_settings settings{1, 1, 1, 2, 5, 1};
    const ft_collision_tile tiles[3] = {{{0, 0, 3, 1}, FT_TILE_ONE_WAY},
        {{0, 3, 3, 1}, FT_TILE_ONE_WAY}, {{0, 0, 1, 3}, FT_TILE_LADDER}};
    const ft_platformer_input drop[2] = {{0, 0, 0, 1}, {}};
    const ft_platformer_input climb[4] = {{0, -1, 0, 0}, {0, -1, 0, 0},
        {0, -1, 0, 0}, {}};
    ft_platformer_landing lower{};
    ft_platformer_landing upper{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_probe_transfer(player, settings,
            drop, 2, tiles, 3, 0, 1, lower));
    FT_ASSERT_EQ(2U, lower.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_probe_transfer(lower.player, settings,
            climb, 4, tiles, 3, 1, 0, upper));
    FT_ASSERT_EQ(4U, upper.ticks);
    FT_ASSERT_DOUBLE_EQ(-1.0, upper.player.body.y);
    return (1);
}

FT_TEST(test_physics_platformer_probe_invalid)
{
    const ft_platformer player{{0, -1, 1, 1}};
    ft_collision_tile tiles[2] = {{{0, 0, 2, 1}, FT_TILE_SOLID},
        {{3, 0, 3, 1}, FT_TILE_PLATFORM}};
    ft_platformer_input input{};
    ft_platformer_landing result{};
    result.ticks = 12;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, platformer_probe_transfer(player, {},
            nullptr, 1, tiles, 2, 0, 1, result));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, platformer_probe_transfer(player, {},
            &input, 1, tiles, 2, 0, 2, result));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, platformer_probe_transfer(player, {},
            &input, 1, tiles, 2, 1, 0, result));
    input.horizontal = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, platformer_probe_transfer(player, {},
            &input, 1, tiles, 2, 0, 1, result));
    tiles[1].dx = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, platformer_probe_transfer(player, {},
            &input, 1, tiles, 2, 0, 1, result));
    FT_ASSERT_EQ(12U, result.ticks);
    return (1);
}

FT_TEST(test_physics_platformer_timeline_ride_jump)
{
    const ft_platformer player{{0, -1, 1, 1}};
    const ft_platformer_settings settings{1, 1, 1, 2, 5, 1};
    ft_collision_tile tiles[7][2]{};
    ft_platformer_frame frames[7]{};
    const double offsets[7] = {1, 1, -1, -1, -1, -1, -1};
    double x = 10;
    uint32_t index = 0;
    while (index < 7)
    {
        tiles[index][0] = {{static_cast<double>(index), 0, 1, 1}, FT_TILE_PLATFORM, 1, 0};
        if (index >= 2)
        {
            tiles[index][0].box.x = 2;
            tiles[index][0].dx = 0;
        }
        tiles[index][1] = {{x, 0, 2, 1}, FT_TILE_PLATFORM, offsets[index], 0};
        x += offsets[index];
        frames[index].tiles = tiles[index];
        if (index >= 2)
            frames[index].input.horizontal = 1;
        if (index == 2)
            frames[index].input.jump_pressed = FT_TRUE;
        ++index;
    }
    ft_platformer_landing landing{};
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, platformer_probe_timeline(player, settings,
            frames, 6, 2, 0, 1, landing));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_probe_timeline(player, settings,
            frames, 7, 2, 0, 1, landing));
    FT_ASSERT_EQ(7U, landing.ticks);
    FT_ASSERT_DOUBLE_EQ(7.0, landing.player.body.x);
    FT_ASSERT_DOUBLE_EQ(0.0, player.body.x);
    FT_ASSERT_DOUBLE_EQ(10.0, tiles[0][1].box.x);
    return (1);
}

FT_TEST(test_physics_platformer_timeline_drop)
{
    const ft_platformer player{{0, -1, 1, 1}};
    const ft_platformer_settings settings{1, 1, 1, 2, 5, 1};
    const ft_collision_tile first[2] = {{{0, 0, 2, 1}, FT_TILE_ONE_WAY},
        {{0, 5, 2, 1}, FT_TILE_PLATFORM, 0, -1}};
    ft_collision_tile second[2] = {first[0], first[1]};
    ft_platformer_frame frames[3] = {{first, {0, 0, 0, 1}}, {second, {}}, {nullptr, {}}};
    ft_platformer_landing landing{};
    landing.ticks = 17;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, platformer_probe_timeline(player, settings,
            frames, 2, 2, 0, 1, landing));
    FT_ASSERT_EQ(17U, landing.ticks);
    second[1].box.y = 4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, platformer_probe_timeline(player, settings,
            frames, 3, 2, 0, 1, landing));
    FT_ASSERT_EQ(2U, landing.ticks);
    FT_ASSERT_DOUBLE_EQ(2.0, landing.player.body.y);
    frames[1].tiles = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, platformer_probe_timeline(player, settings,
            frames, 2, 2, 0, 1, landing));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, platformer_probe_timeline(player, settings,
            frames, 2, 2, 1, 0, landing));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, platformer_probe_timeline(player, settings,
            nullptr, 2, 2, 1, 0, landing));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, platformer_probe_timeline(player, settings,
            frames, 2, UINT64_MAX, 0, 1, landing));
    FT_ASSERT_EQ(2U, landing.ticks);
    return (1);
}
