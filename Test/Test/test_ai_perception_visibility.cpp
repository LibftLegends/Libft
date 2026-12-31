#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Perception/perception.hpp"

FT_TEST(test_ai_perception_fallback)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(1, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2, 1, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 3U, targets, 3U, &wall, 1U, hit));
    FT_ASSERT_EQ(2U, hit.id);
    return (1);
}

FT_TEST(test_ai_perception_blocked)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(1, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2, 1, 1));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_perceive(sensor, 1U, targets, 3U, &wall, 1U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    return (1);
}

FT_TEST(test_ai_perception_face)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(1, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2, 1, 1));
    targets[0].position.x = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 3U, targets, 3U, &wall, 1U, hit));
    FT_ASSERT_EQ(2U, hit.id);
    return (1);
}

FT_TEST(test_ai_perception_inside)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(1, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2, 1, 1));
    sensor.origin.x = 1.5;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_perceive(sensor, 3U, targets, 3U, &wall, 1U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    return (1);
}

FT_TEST(test_ai_perception_retry)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(1, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2, 1, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.enable_thread_safety());
    pt_recursive_mutex_fail_lock_for_test = wall.maximum._mutex;
    const int32_t status = ai_perceive(sensor, 3U, targets, 3U, &wall, 1U, hit);
    pt_recursive_mutex_fail_lock_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 3U, targets, 3U, &wall, 1U, hit));
    FT_ASSERT_EQ(2U, hit.id);
    return (1);
}
