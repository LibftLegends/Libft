#include "test_physics_helpers.hpp"
#include "../../Modules/Physics/Character/character.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"

FT_TEST(test_physics_character_three_successive_contacts_and_slide)
{
    geometry_aabb3 obstacles[3];
    ft_character_motion motion = {};
    const ft_physics_vector diagonal = {10.0, -10.0, 10.0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(obstacles[0], {2.5, -20.0, -20.0}, {3.0, 20.0, 20.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(obstacles[1], {-20.0, -6.0, -20.0}, {20.0, -5.0, 20.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(obstacles[2], {-20.0, -20.0, 6.5}, {20.0, 20.0, 7.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_move_character(PLAYER, diagonal, nullptr, 0U, motion));
    FT_ASSERT_DOUBLE_EQ(10.0, motion.center.x);
    FT_ASSERT_DOUBLE_EQ(-10.0, motion.center.y);
    FT_ASSERT_DOUBLE_EQ(10.0, motion.center.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_move_character(PLAYER, diagonal, obstacles, 1U, motion));
    FT_ASSERT_DOUBLE_EQ(2.0, motion.center.x);
    FT_ASSERT_DOUBLE_EQ(-10.0, motion.center.y);
    FT_ASSERT_DOUBLE_EQ(10.0, motion.center.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_move_character(PLAYER, diagonal, obstacles, 2U, motion));
    FT_ASSERT_DOUBLE_EQ(2.0, motion.center.x);
    FT_ASSERT_DOUBLE_EQ(-4.0, motion.center.y);
    FT_ASSERT_DOUBLE_EQ(10.0, motion.center.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = physics_move_character(PLAYER, diagonal, obstacles, 3U, motion);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_DOUBLE_EQ(2.0, motion.center.x);
    FT_ASSERT_DOUBLE_EQ(-4.0, motion.center.y);
    FT_ASSERT_DOUBLE_EQ(6.0, motion.center.z);
    FT_ASSERT_DOUBLE_EQ(-1.0, motion.normal.x);
    FT_ASSERT_DOUBLE_EQ(1.0, motion.normal.y);
    FT_ASSERT_DOUBLE_EQ(-1.0, motion.normal.z);
    ft_physics_body body = {motion.center, PLAYER.half_extent};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_move_character(body, {-1.0, 1.0, -1.0}, obstacles, 3U, motion));
    FT_ASSERT_DOUBLE_EQ(1.0, motion.center.x);
    FT_ASSERT_DOUBLE_EQ(-3.0, motion.center.y);
    FT_ASSERT_DOUBLE_EQ(5.0, motion.center.z);
    return (1);
}

FT_TEST(test_physics_character_corner_tie_order_and_unblocked_axis)
{
    geometry_aabb3 obstacles[3];
    ft_character_motion motion = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(obstacles[0], {3.5, -8.0, -8.0}, {4.0, 8.0, 8.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(obstacles[1], {-8.0, -8.0, 3.5}, {8.0, 8.0, 4.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(obstacles[2], {3.5, -8.0, -8.0}, {4.0, 8.0, 8.0}));
    uint32_t index = 0U;

    while (index < 2U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_move_character(PLAYER, {6.0, 4.0, 6.0},
            obstacles + index, 2U, motion));
        FT_ASSERT_DOUBLE_EQ(3.0, motion.center.x);
        FT_ASSERT_DOUBLE_EQ(4.0, motion.center.y);
        FT_ASSERT_DOUBLE_EQ(3.0, motion.center.z);
        FT_ASSERT_DOUBLE_EQ(-1.0, motion.normal.x);
        FT_ASSERT_DOUBLE_EQ(0.0, motion.normal.y);
        FT_ASSERT_DOUBLE_EQ(-1.0, motion.normal.z);
        ++index;
    }
    return (1);
}

FT_TEST(test_physics_character_error_and_repeated_pressure)
{
    geometry_aabb3 wall;
    ft_character_motion motion = {};
    ft_physics_body body = PLAYER;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(wall, {-10.0, -2.0, 5.0}, {10.0, 2.0, 5.1}));
    uint32_t tick = 0U;

    while (tick < 1000U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_move_character(body, {0.005, 0.0, 0.05}, &wall, 1U, motion));
        body.center = motion.center;
        FT_ASSERT(body.center.z <= 4.5);
        ++tick;
    }
    FT_ASSERT_DOUBLE_EQ(4.5, motion.center.z);
    FT_ASSERT_DOUBLE_EQ(5.0, motion.center.x);
    body.center.z = 5.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, physics_move_character(body, {}, &wall, 1U, motion));
    FT_ASSERT_DOUBLE_EQ(4.5, motion.center.z);
    FT_ASSERT_DOUBLE_EQ(-1.0, motion.normal.z);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_move_character(body, {}, nullptr, 1U, motion));
    FT_ASSERT_DOUBLE_EQ(5.0, motion.center.x);
    return (1);
}

FT_TEST(test_physics_character_nearly_simultaneous_corner_rounding)
{
    geometry_aabb3 walls[3];
    ft_physics_body body = PLAYER;
    ft_character_motion motion = {};
    const ft_physics_vector delta = {-20.0, -12.0, -60.0 / 7.0};

    body.center = {8.333333333333334, 2.4, 7.285714285714286};
    body.half_extent = {1.0, 2.0, 1.0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {-30.0, -30.0, -30.0}, {-10.0, 30.0, 30.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[1], {-30.0, -30.0, -30.0}, {30.0, -10.0, 30.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[2], {-30.0, -30.0, -30.0}, {-10.0, 30.0, 30.0}));
    uint32_t index = 0U;

    while (index < 2U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_move_character(body, delta, walls + index, 2U, motion));
        FT_ASSERT_DOUBLE_EQ(-9.0, motion.center.x);
        FT_ASSERT_DOUBLE_EQ(-8.0, motion.center.y);
        FT_ASSERT_DOUBLE_EQ(body.center.z + delta.z, motion.center.z);
        FT_ASSERT_DOUBLE_EQ(1.0, motion.normal.x);
        FT_ASSERT_DOUBLE_EQ(1.0, motion.normal.y);
        FT_ASSERT_DOUBLE_EQ(0.0, motion.normal.z);
        ++index;
    }
    return (1);
}
