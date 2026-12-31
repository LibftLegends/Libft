#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Perception/perception.hpp"
#include <limits>

FT_TEST(test_ai_perception_invalid_zero)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.forward = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_invalid_facing)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.forward.z = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_invalid_origin)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.origin.x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_invalid_late)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    targets[2].position.x = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_invalid_min)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.minimum_cosine = -1.1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_invalid_max)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.minimum_cosine = 1.1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_invalid_nan)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.minimum_cosine = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_invalid_negative)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.range = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_invalid_range)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.range = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_invalid_targets)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_observation hit = {77U, 55, {}};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 3U, nullptr, 1U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_invalid_walls)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_perceive(sensor, 3U, targets, 3U, nullptr, 1U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_invalid_count)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_perceive(sensor, 3U, targets, SIZE_MAX, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_invalid_wall_count)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_perceive(sensor, 3U, targets, 3U, &wall, SIZE_MAX, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_invalid_delta)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.origin.x = -std::numeric_limits<double>::max();
    targets[2].position.x = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    FT_ASSERT_DOUBLE_EQ(55.0, hit.distance);
    return (1);
}
