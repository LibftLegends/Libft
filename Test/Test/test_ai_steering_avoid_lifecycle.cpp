#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Steering/steering.hpp"

FT_TEST(test_ai_steering_avoid_propagate_minimum)
{
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(3, 1, 1));
    ft_physics_vector output = {8, 7, 6};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.enable_thread_safety());
    pt_recursive_mutex_fail_lock_for_test = wall.minimum._mutex;
    const int32_t result = ai_steer_avoid({{}, {0.5, 0.5, 0.5}}, {5, 1, 0}, 1, &wall, 1U, output);
    pt_recursive_mutex_fail_lock_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_DOUBLE_EQ(8, output.x);
    FT_ASSERT_DOUBLE_EQ(7, output.y);
    FT_ASSERT_DOUBLE_EQ(6, output.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer_avoid({{}, {0.5, 0.5, 0.5}}, {5, 1, 0}, 1, &wall, 1U, output));
    FT_ASSERT_DOUBLE_EQ(0, output.x);
    FT_ASSERT_DOUBLE_EQ(1, output.y);
    return (1);
}

FT_TEST(test_ai_steering_avoid_propagate_maximum)
{
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(3, 1, 1));
    ft_physics_vector output = {8, 7, 6};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.enable_thread_safety());
    pt_recursive_mutex_fail_lock_for_test = wall.maximum._mutex;
    const int32_t result = ai_steer_avoid({{}, {0.5, 0.5, 0.5}}, {5, 1, 0}, 1, &wall, 1U, output);
    pt_recursive_mutex_fail_lock_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_DOUBLE_EQ(8, output.x);
    FT_ASSERT_DOUBLE_EQ(7, output.y);
    FT_ASSERT_DOUBLE_EQ(6, output.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer_avoid({{}, {0.5, 0.5, 0.5}}, {5, 1, 0}, 1, &wall, 1U, output));
    FT_ASSERT_DOUBLE_EQ(0, output.x);
    FT_ASSERT_DOUBLE_EQ(1, output.y);
    return (1);
}

FT_TEST(test_ai_steering_avoid_reinitialize)
{
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(3, 1, 1));
    ft_physics_vector output = {8, 7, 6};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer_avoid({{}, {0.5, 0.5, 0.5}}, {5, 1, 0}, 1, &wall, 1U, output));
    FT_ASSERT_DOUBLE_EQ(0, output.x);
    FT_ASSERT_DOUBLE_EQ(1, output.y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(7, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(8, 1, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer_avoid({{}, {0.5, 0.5, 0.5}}, {5, 1, 0}, 1, &wall, 1U, output));
    FT_ASSERT_DOUBLE_EQ(5, output.x);
    FT_ASSERT_DOUBLE_EQ(1, output.y);
    return (1);
}

FT_TEST(test_ai_steering_avoid_bad_wall)
{
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(3, 1, 1));
    ft_physics_vector output = {8, 7, 6};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2, 1, 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer_avoid({{}, {0.5, 0.5, 0.5}}, {5, 1, 0}, 1, &wall, 1U, output));
    FT_ASSERT_DOUBLE_EQ(8, output.x);
    FT_ASSERT_DOUBLE_EQ(7, output.y);
    FT_ASSERT_DOUBLE_EQ(6, output.z);
    return (1);
}
