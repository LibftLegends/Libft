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
