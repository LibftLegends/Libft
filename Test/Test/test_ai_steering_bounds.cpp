#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Steering/steering.hpp"
#include <limits>

FT_TEST(test_ai_steering_seconds_nan)
{
    ft_physics_vector output = {8, 7, 6};

    const double nan = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer({1, 1, 1}, FT_STEER_SEEK, {}, {}, {}, nan, output));
    FT_ASSERT_DOUBLE_EQ(8, output.x);
    FT_ASSERT_DOUBLE_EQ(7, output.y);
    FT_ASSERT_DOUBLE_EQ(6, output.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer({1, 1, 1}, FT_STEER_SEEK, {}, {}, {1, 0, 0}, 1, output));
    FT_ASSERT_DOUBLE_EQ(1, output.x);
    return (1);
}

FT_TEST(test_ai_steering_radius_nan)
{
    ft_physics_vector output = {8, 7, 6};

    const double nan = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer({1, 1, nan}, FT_STEER_SEEK, {}, {}, {}, 1, output));
    FT_ASSERT_DOUBLE_EQ(8, output.x);
    FT_ASSERT_DOUBLE_EQ(7, output.y);
    FT_ASSERT_DOUBLE_EQ(6, output.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer({1, 1, 1}, FT_STEER_SEEK, {}, {}, {1, 0, 0}, 1, output));
    FT_ASSERT_DOUBLE_EQ(1, output.x);
    return (1);
}

FT_TEST(test_ai_steering_radius_negative)
{
    ft_physics_vector output = {8, 7, 6};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer({1, 1, -1}, FT_STEER_SEEK, {}, {}, {}, 1, output));
    FT_ASSERT_DOUBLE_EQ(8, output.x);
    FT_ASSERT_DOUBLE_EQ(7, output.y);
    FT_ASSERT_DOUBLE_EQ(6, output.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer({1, 1, 1}, FT_STEER_SEEK, {}, {}, {1, 0, 0}, 1, output));
    FT_ASSERT_DOUBLE_EQ(1, output.x);
    return (1);
}

FT_TEST(test_ai_steering_acceleration_nan)
{
    ft_physics_vector output = {8, 7, 6};

    const double nan = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer({1, nan, 1}, FT_STEER_SEEK, {}, {}, {}, 1, output));
    FT_ASSERT_DOUBLE_EQ(8, output.x);
    FT_ASSERT_DOUBLE_EQ(7, output.y);
    FT_ASSERT_DOUBLE_EQ(6, output.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer({1, 1, 1}, FT_STEER_SEEK, {}, {}, {1, 0, 0}, 1, output));
    FT_ASSERT_DOUBLE_EQ(1, output.x);
    return (1);
}

FT_TEST(test_ai_steering_bad_y)
{
    ft_physics_vector output = {8, 7, 6};

    const double nan = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer_avoid({{}, {1, 1, 1}}, {0, nan, 0}, 1, nullptr, 0U, output));
    FT_ASSERT_DOUBLE_EQ(8, output.x);
    FT_ASSERT_DOUBLE_EQ(7, output.y);
    FT_ASSERT_DOUBLE_EQ(6, output.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer({1, 1, 1}, FT_STEER_SEEK, {}, {}, {1, 0, 0}, 1, output));
    FT_ASSERT_DOUBLE_EQ(1, output.x);
    return (1);
}

FT_TEST(test_ai_steering_bad_z)
{
    ft_physics_vector output = {8, 7, 6};

    const double nan = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer_avoid({{}, {1, 1, 1}}, {0, 0, nan}, 1, nullptr, 0U, output));
    FT_ASSERT_DOUBLE_EQ(8, output.x);
    FT_ASSERT_DOUBLE_EQ(7, output.y);
    FT_ASSERT_DOUBLE_EQ(6, output.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer({1, 1, 1}, FT_STEER_SEEK, {}, {}, {1, 0, 0}, 1, output));
    FT_ASSERT_DOUBLE_EQ(1, output.x);
    return (1);
}

FT_TEST(test_ai_steering_bad_horizon)
{
    ft_physics_vector output = {8, 7, 6};

    const double nan = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer_avoid({{}, {1, 1, 1}}, {}, nan, nullptr, 0U, output));
    FT_ASSERT_DOUBLE_EQ(8, output.x);
    FT_ASSERT_DOUBLE_EQ(7, output.y);
    FT_ASSERT_DOUBLE_EQ(6, output.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer({1, 1, 1}, FT_STEER_SEEK, {}, {}, {1, 0, 0}, 1, output));
    FT_ASSERT_DOUBLE_EQ(1, output.x);
    return (1);
}

FT_TEST(test_ai_steering_velocity_limit)
{
    ft_physics_vector output = {8, 7, 6};

    const double limit = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_steer({limit, 1, 1}, FT_STEER_SEEK, {}, {-limit, 0, 0}, {1, 0, 0}, 1, output));
    FT_ASSERT_DOUBLE_EQ(8, output.x);
    FT_ASSERT_DOUBLE_EQ(7, output.y);
    FT_ASSERT_DOUBLE_EQ(6, output.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer({1, 1, 1}, FT_STEER_SEEK, {}, {}, {1, 0, 0}, 1, output));
    FT_ASSERT_DOUBLE_EQ(1, output.x);
    return (1);
}

FT_TEST(test_ai_steering_three_planes)
{
    ft_physics_vector output = {8, 7, 6};

    geometry_aabb3 walls[3];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].minimum.initialize(2, -10, -10));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[0].maximum.initialize(3, 10, 10));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[1].minimum.initialize(-10, 4, -10));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[1].maximum.initialize(10, 5, 10));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[2].minimum.initialize(-10, -10, 6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, walls[2].maximum.initialize(10, 10, 7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer_avoid({{}, {0.5, 0.5, 0.5}}, {9, 9, 9}, 1, walls, 3U, output));
    FT_ASSERT_DOUBLE_EQ(0, output.x);
    FT_ASSERT_DOUBLE_EQ(0, output.y);
    FT_ASSERT_DOUBLE_EQ(0, output.z);
    return (1);
}
