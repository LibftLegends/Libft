#include "test_physics_helpers.hpp"
#include <limits>

FT_TEST(test_physics_collision_sweep_box_high_speed_and_nearest_hit)
{
    geometry_aabb3 walls[2];
    ft_physics_contact hit = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {-5.0, -4.0, 10.0}, {5.0, 4.0, 11.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[1], {-5.0, -4.0, 5.0}, {5.0, 4.0, 5.001}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_sweep_box(PLAYER, {1.0, 0.0, 1000.0}, walls, 2U, hit));
    FT_ASSERT_DOUBLE_EQ(0.0045, hit.fraction);
    FT_ASSERT_DOUBLE_EQ(0.0045, hit.center.x);
    FT_ASSERT_DOUBLE_EQ(4.5, hit.center.z);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.normal.x);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.normal.y);
    FT_ASSERT_DOUBLE_EQ(-1.0, hit.normal.z);
    ft_physics_body player = PLAYER;

    player.center.z = 20.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_sweep_box(player, {}, walls, 2U, hit));
    FT_ASSERT_DOUBLE_EQ(1.0, hit.fraction);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.normal.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_sweep_box(player, {0.0, 0.0, -8.5}, walls, 2U, hit));
    FT_ASSERT_DOUBLE_EQ(1.0, hit.fraction);
    FT_ASSERT_DOUBLE_EQ(11.5, hit.center.z);
    FT_ASSERT_DOUBLE_EQ(1.0, hit.normal.z);
    return (1);
}

FT_TEST(test_physics_collision_sweep_box_contact_direction_and_grazing)
{
    geometry_aabb3 wall;
    ft_physics_body body = PLAYER;
    ft_physics_contact hit = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(wall, {0.5, -2.0, 0.5}, {1.5, 2.0, 1.5}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_sweep_box(body, {1.0, 0.0, 1.0}, &wall, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(0.0, hit.fraction);
    FT_ASSERT_DOUBLE_EQ(-1.0, hit.normal.x);
    FT_ASSERT_DOUBLE_EQ(-1.0, hit.normal.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_sweep_box(body, {0.0, 0.0, 1.0}, &wall, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(1.0, hit.center.z);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.normal.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_sweep_box(body, {-1.0, 0.0, 1.0}, &wall, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(-1.0, hit.center.x);
    body.center = {-1.0, 0.0, 1.0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_sweep_box(body, {2.0, 0.0, -2.0}, &wall, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(1.0, hit.fraction);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.normal.x);
    body.center = {-1e-10, 0.0, 1.0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_sweep_box(body, {2e-10, 0.0, 0.0}, &wall, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(0.5, hit.fraction);
    FT_ASSERT_DOUBLE_EQ(-1.0, hit.normal.x);
    return (1);
}

FT_TEST(test_physics_collision_sweep_box_invalid_inputs_preserve_output)
{
    geometry_aabb3 walls[3];
    ft_physics_body body = PLAYER;
    ft_physics_contact hit = {0.3, {7.0, 8.0, 9.0}, {0.0, -1.0, 0.0}};
    const double invalid = std::numeric_limits<double>::quiet_NaN();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {-2.0, -2.0, 0.5}, {2.0, 2.0, 1.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[1], {-2.0, -2.0, 4.0}, {2.0, 2.0, 3.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[2], {-2.0, invalid, 4.0}, {2.0, 2.0, 5.0}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_sweep_box(body, {}, nullptr, 1U, hit));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_sweep_box(body, {0.0, 0.0, 1.0}, walls, 2U, hit));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_sweep_box(body, {}, walls + 2, 1U, hit));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_sweep_box(body, {invalid, 0.0, 0.0}, walls, 1U, hit));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_sweep_box(body, {}, walls, UINT64_MAX, hit));
    body.center.z = 0.1;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, physics_sweep_box(body, {}, walls, 1U, hit));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, physics_sweep_box(body, {0.0, 0.0, -1.0}, walls, 1U, hit));
    body.center.z = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_sweep_box(body, body.center, nullptr, 0U, hit));
    body.center.z = invalid;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_sweep_box(body, {}, nullptr, 0U, hit));
    body = PLAYER;
    body.half_extent.x = 0.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_sweep_box(body, {}, nullptr, 0U, hit));
    body.half_extent.x = -1.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_sweep_box(body, {}, nullptr, 0U, hit));
    FT_ASSERT_DOUBLE_EQ(0.3, hit.fraction);
    FT_ASSERT_DOUBLE_EQ(7.0, hit.center.x);
    FT_ASSERT_DOUBLE_EQ(-1.0, hit.normal.y);
    return (1);
}

FT_TEST(test_physics_collision_sweep_box_geometry_lock_failure_and_retry)
{
    geometry_aabb3 wall;
    ft_physics_contact hit = {0.25, {1.0, 2.0, 3.0}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(wall, {-5.0, -4.0, 5.0}, {5.0, 4.0, 5.1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.enable_thread_safety());
    const ft_physics_vector delta = {0.0, 0.0, 9.0};

    pt_recursive_mutex_fail_lock_for_test = wall.minimum._mutex;
    const int32_t first = physics_sweep_box(PLAYER, delta, &wall, 1U, hit);
    pt_recursive_mutex_fail_lock_for_test = wall.maximum._mutex;
    const int32_t second = physics_sweep_box(PLAYER, delta, &wall, 1U, hit);
    pt_recursive_mutex_fail_lock_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, first);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, second);
    FT_ASSERT_DOUBLE_EQ(0.25, hit.fraction);
    FT_ASSERT_DOUBLE_EQ(3.0, hit.center.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_sweep_box(PLAYER, delta, &wall, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(0.5, hit.fraction);
    FT_ASSERT_DOUBLE_EQ(4.5, hit.center.z);
    return (1);
}
