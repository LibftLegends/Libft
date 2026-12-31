#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Steering/steering.hpp"
#include <limits>

FT_TEST(test_ai_steering_avoid_slide)
{
    ft_physics_body body = {{}, {0.5, 0.5, 0.5}};
    ft_physics_vector output = {99, 99, 99};
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].minimum.initialize(2.5, -5, -5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].maximum.initialize(3, 5, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer_avoid(body, {4, 1, 0}, 1.0, walls, 1U, output));
    FT_ASSERT_DOUBLE_EQ(0, output.x);
    FT_ASSERT_DOUBLE_EQ(1, output.y);
    return (1);
}

FT_TEST(test_ai_steering_avoid_away)
{
    ft_physics_body body = {{}, {0.5, 0.5, 0.5}};
    ft_physics_vector output = {99, 99, 99};
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].minimum.initialize(2.5, -5, -5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].maximum.initialize(3, 5, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer_avoid(body, {-4, 1, 0}, 1.0, walls, 1U, output));
    FT_ASSERT_DOUBLE_EQ(-4, output.x);
    FT_ASSERT_DOUBLE_EQ(1, output.y);
    return (1);
}

FT_TEST(test_ai_steering_avoid_end)
{
    ft_physics_body body = {{}, {0.5, 0.5, 0.5}};
    ft_physics_vector output = {99, 99, 99};
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].minimum.initialize(2.5, -5, -5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].maximum.initialize(3, 5, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer_avoid(body, {4, 1, 0}, 0.5, walls, 1U, output));
    FT_ASSERT_DOUBLE_EQ(4, output.x);
    FT_ASSERT_DOUBLE_EQ(1, output.y);
    return (1);
}

FT_TEST(test_ai_steering_avoid_clear)
{
    ft_physics_body body = {{}, {0.5, 0.5, 0.5}};
    ft_physics_vector output = {99, 99, 99};
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].minimum.initialize(2.5, -5, -5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].maximum.initialize(3, 5, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer_avoid(body, {4, 1, 0}, 0.25, walls, 1U, output));
    FT_ASSERT_DOUBLE_EQ(4, output.x);
    FT_ASSERT_DOUBLE_EQ(1, output.y);
    return (1);
}

FT_TEST(test_ai_steering_avoid_empty)
{
    ft_physics_body body = {{}, {0.5, 0.5, 0.5}};
    ft_physics_vector output = {99, 99, 99};
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].minimum.initialize(2.5, -5, -5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].maximum.initialize(3, 5, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer_avoid(body, {4, 1, 0}, 1.0, nullptr, 0U, output));
    FT_ASSERT_DOUBLE_EQ(4, output.x);
    FT_ASSERT_DOUBLE_EQ(1, output.y);
    return (1);
}

FT_TEST(test_ai_steering_avoid_stop)
{
    ft_physics_body body = {{}, {0.5, 0.5, 0.5}};
    ft_physics_vector output = {99, 99, 99};
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].minimum.initialize(2.5, -5, -5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].maximum.initialize(3, 5, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer_avoid(body, {4, 0, 0}, 1.0, walls, 1U, output));
    FT_ASSERT_DOUBLE_EQ(0, output.x);
    FT_ASSERT_DOUBLE_EQ(0, output.y);
    return (1);
}

FT_TEST(test_ai_steering_redirect)
{
    ft_physics_body body = {{}, {0.5, 0.5, 0.5}};
    ft_physics_vector output = {99, 99, 99};
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].minimum.initialize(2.5, -5, -5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].maximum.initialize(3, 5, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[1].minimum.initialize(-1, 1.25, -5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[1].maximum.initialize(1, 2, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer_avoid(body, {4, 1, 0}, 1.0, walls, 2U, output));
    FT_ASSERT_DOUBLE_EQ(0, output.x);
    FT_ASSERT_DOUBLE_EQ(0, output.y);
    return (1);
}

FT_TEST(test_ai_steering_penetration)
{
    ft_physics_body body = {{}, {0.5, 0.5, 0.5}};
    ft_physics_vector output = {99, 99, 99};
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].minimum.initialize(2.5, -5, -5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].maximum.initialize(3, 5, 5));
    body.center.x = 2.5;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, ai_steer_avoid(body, {4, 1, 0}, 1.0, walls, 1U, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_horizon)
{
    ft_physics_body body = {{}, {0.5, 0.5, 0.5}};
    ft_physics_vector output = {99, 99, 99};
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].minimum.initialize(2.5, -5, -5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].maximum.initialize(3, 5, 5));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer_avoid(body, {4, 1, 0}, 0.0, walls, 1U, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_overflow)
{
    ft_physics_body body = {{}, {0.5, 0.5, 0.5}};
    ft_physics_vector output = {99, 99, 99};
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].minimum.initialize(2.5, -5, -5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].maximum.initialize(3, 5, 5));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_steer_avoid(body, {4, 1, 0}, std::numeric_limits<double>::max(), walls, 1U, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_retry)
{
    ft_physics_body body = {{}, {0.5, 0.5, 0.5}};
    ft_physics_vector output = {99, 99, 99};
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].minimum.initialize(2.5, -5, -5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].maximum.initialize(3, 5, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].maximum.enable_thread_safety());
    pt_recursive_mutex_fail_lock_for_test = walls[0].maximum._mutex;
    const int32_t status = ai_steer_avoid(body, {4, 1, 0}, 1.0, walls, 1U, output);
    pt_recursive_mutex_fail_lock_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer_avoid(body, {4, 1, 0}, 1.0, walls, 1U, output));
    return (1);
}
