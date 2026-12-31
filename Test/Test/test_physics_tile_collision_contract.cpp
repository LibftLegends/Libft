#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/TileCollision/tile_collision.hpp"
#include <limits>

FT_TEST(test_physics_tile_collision_floor)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tile_move(body, 0, 100, &tile, 1U, FT_FALSE, motion));
    FT_ASSERT(motion.grounded);
    FT_ASSERT_EQ(0U, motion.support);
    FT_ASSERT_DOUBLE_EQ(2.0, motion.box.y);
    return (1);
}

FT_TEST(test_physics_tile_collision_ceiling)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    body.y = 6;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tile_move(body, 0, -100, &tile, 1U, FT_FALSE, motion));
    FT_ASSERT(motion.ceiling);
    FT_ASSERT_DOUBLE_EQ(5.0, motion.box.y);
    return (1);
}

FT_TEST(test_physics_tile_collision_right)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    tile.box = {5, 0, 1, 4};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tile_move(body, 100, 2, &tile, 1U, FT_FALSE, motion));
    FT_ASSERT(motion.wall);
    FT_ASSERT_DOUBLE_EQ(3.0, motion.box.x);
    FT_ASSERT_DOUBLE_EQ(2.0, motion.box.y);
    return (1);
}

FT_TEST(test_physics_tile_collision_left)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    tile.box = {-4, 0, 1, 4};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tile_move(body, -100, 2, &tile, 1U, FT_FALSE, motion));
    FT_ASSERT(motion.wall);
    FT_ASSERT_DOUBLE_EQ(-3.0, motion.box.x);
    FT_ASSERT_DOUBLE_EQ(2.0, motion.box.y);
    return (1);
}

FT_TEST(test_physics_tile_collision_oneway)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    tile.type = FT_TILE_ONE_WAY;
    body.y = 6;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tile_move(body, 0, -6, &tile, 1U, FT_FALSE, motion));
    FT_ASSERT_DOUBLE_EQ(0.0, motion.box.y);
    body.y = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tile_move(body, 0, 6, &tile, 1U, FT_TRUE, motion));
    FT_ASSERT(!motion.grounded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tile_move(body, 0, 6, &tile, 1U, FT_FALSE, motion));
    FT_ASSERT(motion.grounded);
    return (1);
}

FT_TEST(test_physics_tile_collision_carry)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    tile.type = FT_TILE_PLATFORM;
    tile.dx = -3;
    tile.dy = -1;
    body.y = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tile_move(body, 1, 0, &tile, 1U, FT_FALSE, motion));
    FT_ASSERT_DOUBLE_EQ(-2.0, motion.box.x);
    FT_ASSERT_DOUBLE_EQ(1.0, motion.box.y);
    FT_ASSERT(motion.grounded);
    return (1);
}

FT_TEST(test_physics_tile_collision_slope)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    tile = {{0, 0, 8, 8}, FT_TILE_RISE_RIGHT};
    body.y = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tile_move(body, 3, 0, &tile, 1U, FT_FALSE, motion));
    FT_ASSERT_DOUBLE_EQ(2.0, motion.box.y);
    FT_ASSERT(motion.grounded);
    tile.type = FT_TILE_RISE_LEFT;
    body.y = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tile_move(body, 3, 0, &tile, 1U, FT_FALSE, motion));
    FT_ASSERT_DOUBLE_EQ(2.0, motion.box.y);
    return (1);
}

FT_TEST(test_physics_tile_collision_ladder)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    tile.type = FT_TILE_LADDER;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tile_move(body, 0, 3, &tile, 1U, FT_FALSE, motion));
    FT_ASSERT(motion.ladder);
    FT_ASSERT(!motion.grounded);
    return (1);
}

FT_TEST(test_physics_tile_collision_bad_box)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    body.width = 0;
    motion.box.y = 88;
    FT_ASSERT(tile_move(body, 1, 0, &tile, 1U, FT_FALSE, motion) != FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(88.0, motion.box.y);
    return (1);
}

FT_TEST(test_physics_tile_collision_bad_kind)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    tile.type = 99U;
    motion.box.y = 88;
    FT_ASSERT(tile_move(body, 1, 0, &tile, 1U, FT_FALSE, motion) != FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(88.0, motion.box.y);
    return (1);
}

FT_TEST(test_physics_tile_collision_nan)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    tile.dx = std::numeric_limits<double>::quiet_NaN();
    motion.box.y = 88;
    FT_ASSERT(tile_move(body, 1, 0, &tile, 1U, FT_FALSE, motion) != FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(88.0, motion.box.y);
    return (1);
}

FT_TEST(test_physics_tile_collision_moving_wall)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    tile.dx = 1;
    motion.box.y = 88;
    FT_ASSERT(tile_move(body, 1, 0, &tile, 1U, FT_FALSE, motion) != FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(88.0, motion.box.y);
    return (1);
}

FT_TEST(test_physics_tile_collision_overlap)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    body.y = 3;
    motion.box.y = 88;
    FT_ASSERT(tile_move(body, 1, 0, &tile, 1U, FT_FALSE, motion) != FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(88.0, motion.box.y);
    return (1);
}

FT_TEST(test_physics_tile_collision_bad_tile)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    tile.box.height = -1;
    motion.box.y = 88;
    FT_ASSERT(tile_move(body, 1, 0, &tile, 1U, FT_FALSE, motion) != FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(88.0, motion.box.y);
    return (1);
}

FT_TEST(test_physics_tile_collision_outside)
{
    ft_box2d body = {0, 0, 2, 2};
    ft_collision_tile tile = {{-10, 4, 20, 1}, FT_TILE_SOLID};
    ft_tile_motion motion = {};
    body.x = 1e9;
    motion.box.y = 88;
    FT_ASSERT(tile_move(body, 1, 0, &tile, 1U, FT_FALSE, motion) != FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(88.0, motion.box.y);
    return (1);
}
