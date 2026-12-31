#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Perception/perception.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"
#include <limits>

FT_TEST(test_ai_perception_nearest)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(8U, hit.id);
    FT_ASSERT_DOUBLE_EQ(3.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_layer)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 2U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(2U, hit.id);
    FT_ASSERT_DOUBLE_EQ(4.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_tie)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    targets[1].position.y = 3;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(2U, hit.id);
    FT_ASSERT_DOUBLE_EQ(3.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_omni)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.minimum_cosine = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(1U, hit.id);
    FT_ASSERT_DOUBLE_EQ(1.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_back)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.forward.x = -1;
    sensor.minimum_cosine = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(1U, hit.id);
    FT_ASSERT_DOUBLE_EQ(1.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_cone)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.minimum_cosine = 0.6;
    targets[0].position = {3, 4, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(8U, hit.id);
    FT_ASSERT_DOUBLE_EQ(5.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_near)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    targets[1].position = {};
    sensor.range = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(2U, hit.id);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_huge)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.forward.x = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(8U, hit.id);
    FT_ASSERT_DOUBLE_EQ(3.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_tiny)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.forward.x = 1e-300;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(8U, hit.id);
    FT_ASSERT_DOUBLE_EQ(3.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_last_bit)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    targets[2].layers = 1ULL << 63U;
    sensor.minimum_cosine = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 1ULL << 63U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(1U, hit.id);
    FT_ASSERT_DOUBLE_EQ(1.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_ignore_invalid)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    targets[1].position.x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 1U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(8U, hit.id);
    FT_ASSERT_DOUBLE_EQ(3.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_translated)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.origin.x = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(8U, hit.id);
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_zero_id)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    targets[0].id = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(0U, hit.id);
    FT_ASSERT_DOUBLE_EQ(3.0, hit.distance);
    return (1);
}

FT_TEST(test_ai_perception_empty)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_observation hit = {77U, 55, {}};
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_perceive(sensor, 3U, nullptr, 0U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    return (1);
}

FT_TEST(test_ai_perception_none)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_perceive(sensor, 0U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    return (1);
}

FT_TEST(test_ai_perception_range)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.range = 2.99;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    return (1);
}

FT_TEST(test_ai_perception_narrow)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    sensor.minimum_cosine = 0.01;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_perceive(sensor, 2U, targets, 3U, nullptr, 0U, hit));
    FT_ASSERT_EQ(77U, hit.id);
    return (1);
}

FT_TEST(test_ai_perception_allocation)
{
    ft_ai_sensor sensor = {{}, {2, 0, 0}, 5, 0};
    ft_ai_target targets[3] = {{8U, {3, 0, 0}, 1U}, {2U, {0, 4, 0}, 2U}, {1U, {-1, 0, 0}, 1U}};
    ft_ai_observation hit = {77U, 55, {}};
    cma_set_alloc_limit(1U);
    const int32_t status = ai_perceive(sensor, 3U, targets, 3U, nullptr, 0U, hit);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    return (1);
}
