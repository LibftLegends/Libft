#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Perception/perception.hpp"
#include <limits>

FT_TEST(test_ai_perception_farther_lower_id)
{
    ft_ai_sensor sensor = {{}, {1, 0, 0}, 5, 0};
    ft_ai_target targets[2] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 2, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {4, 5, 6}};
    targets[1] = {2U, {0, 4, 0}, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 1U, targets, 2U, nullptr, 0U, hit));
    FT_ASSERT_EQ(8U, hit.id);
    FT_ASSERT_DOUBLE_EQ(3.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(3.0, hit.position.x);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.y);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.z);
    return (1);
}

FT_TEST(test_ai_perception_equal_higher_id)
{
    ft_ai_sensor sensor = {{}, {1, 0, 0}, 5, 0};
    ft_ai_target targets[2] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 2, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {4, 5, 6}};
    targets[1] = {9U, {0, 3, 0}, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 1U, targets, 2U, nullptr, 0U, hit));
    FT_ASSERT_EQ(8U, hit.id);
    FT_ASSERT_DOUBLE_EQ(3.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(3.0, hit.position.x);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.y);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.z);
    return (1);
}

FT_TEST(test_ai_perception_equal_same_id)
{
    ft_ai_sensor sensor = {{}, {1, 0, 0}, 5, 0};
    ft_ai_target targets[2] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 2, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {4, 5, 6}};
    targets[1] = {8U, {0, 3, 0}, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 1U, targets, 2U, nullptr, 0U, hit));
    FT_ASSERT_EQ(8U, hit.id);
    FT_ASSERT_DOUBLE_EQ(3.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(3.0, hit.position.x);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.y);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.z);
    return (1);
}

FT_TEST(test_ai_perception_closer_higher_id)
{
    ft_ai_sensor sensor = {{}, {1, 0, 0}, 5, 0};
    ft_ai_target targets[2] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 2, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {4, 5, 6}};
    targets[1] = {9U, {0, 2, 0}, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 1U, targets, 2U, nullptr, 0U, hit));
    FT_ASSERT_EQ(9U, hit.id);
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.x);
    FT_ASSERT_DOUBLE_EQ(2.0, hit.position.y);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.z);
    return (1);
}

FT_TEST(test_ai_perception_late_nonfinite_x)
{
    ft_ai_sensor sensor = {{}, {1, 0, 0}, 5, 0};
    ft_ai_target targets[2] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 2, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {4, 5, 6}};
    targets[1].position.x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 1U, targets, 2U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(4.0, hit.position.x);
    FT_ASSERT_DOUBLE_EQ(5.0, hit.position.y);
    FT_ASSERT_DOUBLE_EQ(6.0, hit.position.z);
    targets[1].position = {0, 2, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 1U, targets, 2U, nullptr, 0U, hit));
    FT_ASSERT_EQ(2U, hit.id);
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.x);
    FT_ASSERT_DOUBLE_EQ(2.0, hit.position.y);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.z);
    return (1);
}

FT_TEST(test_ai_perception_late_nonfinite_y)
{
    ft_ai_sensor sensor = {{}, {1, 0, 0}, 5, 0};
    ft_ai_target targets[2] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 2, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {4, 5, 6}};
    targets[1].position.y = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 1U, targets, 2U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(4.0, hit.position.x);
    FT_ASSERT_DOUBLE_EQ(5.0, hit.position.y);
    FT_ASSERT_DOUBLE_EQ(6.0, hit.position.z);
    targets[1].position = {0, 2, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 1U, targets, 2U, nullptr, 0U, hit));
    FT_ASSERT_EQ(2U, hit.id);
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.x);
    FT_ASSERT_DOUBLE_EQ(2.0, hit.position.y);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.z);
    return (1);
}

FT_TEST(test_ai_perception_late_nonfinite_z)
{
    ft_ai_sensor sensor = {{}, {1, 0, 0}, 5, 0};
    ft_ai_target targets[2] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 2, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {4, 5, 6}};
    targets[1].position.z = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 1U, targets, 2U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(4.0, hit.position.x);
    FT_ASSERT_DOUBLE_EQ(5.0, hit.position.y);
    FT_ASSERT_DOUBLE_EQ(6.0, hit.position.z);
    targets[1].position = {0, 2, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 1U, targets, 2U, nullptr, 0U, hit));
    FT_ASSERT_EQ(2U, hit.id);
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.x);
    FT_ASSERT_DOUBLE_EQ(2.0, hit.position.y);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.position.z);
    return (1);
}
