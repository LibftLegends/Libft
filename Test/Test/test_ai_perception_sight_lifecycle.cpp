#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Perception/perception.hpp"

FT_TEST(test_ai_perception_sight_propagate_minimum)
{
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(3, 1, 1));
    ft_ai_observation output = {44U, 12, {1, 2, 3}};
    const ft_ai_target targets[2] = {{8U, {0, 5, 0}}, {7U, {4, 0, 0}}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.enable_thread_safety());
    pt_recursive_mutex_fail_lock_for_test = wall.minimum._mutex;
    const int32_t result = ai_perceive({{}, {1, 0, 0}, 10, 0}, 1U, targets, 2U, &wall, 1U, output);
    pt_recursive_mutex_fail_lock_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(44U, output.id);
    FT_ASSERT_DOUBLE_EQ(12.0, output.distance);
    FT_ASSERT_DOUBLE_EQ(3.0, output.position.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive({{}, {1, 0, 0}, 10, 0}, 1U, targets, 2U, &wall, 1U, output));
    FT_ASSERT_EQ(8U, output.id);
    return (1);
}

FT_TEST(test_ai_perception_sight_propagate_maximum)
{
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(3, 1, 1));
    ft_ai_observation output = {44U, 12, {1, 2, 3}};
    const ft_ai_target targets[2] = {{8U, {0, 5, 0}}, {7U, {4, 0, 0}}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.enable_thread_safety());
    pt_recursive_mutex_fail_lock_for_test = wall.maximum._mutex;
    const int32_t result = ai_perceive({{}, {1, 0, 0}, 10, 0}, 1U, targets, 2U, &wall, 1U, output);
    pt_recursive_mutex_fail_lock_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(44U, output.id);
    FT_ASSERT_DOUBLE_EQ(12.0, output.distance);
    FT_ASSERT_DOUBLE_EQ(3.0, output.position.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive({{}, {1, 0, 0}, 10, 0}, 1U, targets, 2U, &wall, 1U, output));
    FT_ASSERT_EQ(8U, output.id);
    return (1);
}

FT_TEST(test_ai_perception_sight_reinitialize)
{
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(3, 1, 1));
    ft_ai_observation output = {44U, 12, {1, 2, 3}};
    const ft_ai_target targets[2] = {{8U, {0, 5, 0}}, {7U, {4, 0, 0}}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive({{}, {1, 0, 0}, 10, 0}, 1U, targets, 2U, &wall, 1U, output));
    FT_ASSERT_EQ(8U, output.id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(7, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(8, 1, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive({{}, {1, 0, 0}, 10, 0}, 1U, targets, 2U, &wall, 1U, output));
    FT_ASSERT_EQ(7U, output.id);
    return (1);
}

FT_TEST(test_ai_perception_sight_bad_wall)
{
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(3, 1, 1));
    ft_ai_observation output = {44U, 12, {1, 2, 3}};
    const ft_ai_target targets[2] = {{8U, {0, 5, 0}}, {7U, {4, 0, 0}}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2, 1, 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive({{}, {1, 0, 0}, 10, 0}, 1U, targets, 2U, &wall, 1U, output));
    FT_ASSERT_EQ(44U, output.id);
    FT_ASSERT_DOUBLE_EQ(12.0, output.distance);
    FT_ASSERT_DOUBLE_EQ(3.0, output.position.z);
    return (1);
}
