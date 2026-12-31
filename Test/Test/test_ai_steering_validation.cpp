#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Steering/steering.hpp"
#include <limits>

FT_TEST(test_ai_steering_invalid_speed)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    limits.speed = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer(limits, FT_STEER_SEEK, {}, {}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_invalid_acceleration)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    limits.acceleration = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer(limits, FT_STEER_SEEK, {}, {}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_invalid_radius)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    limits.slow_radius = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer(limits, FT_STEER_SEEK, {}, {}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_invalid_zero_radius)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    limits.slow_radius = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer(limits, FT_STEER_ARRIVE, {}, {}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_invalid_nan)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    limits.speed = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer(limits, FT_STEER_SEEK, {}, {}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_invalid_inf)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    limits.acceleration = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer(limits, FT_STEER_SEEK, {}, {}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_invalid_time)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer(limits, FT_STEER_SEEK, {}, {}, {3, 4, 0}, 0.0, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_invalid_mode)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer(limits, static_cast<ft_steering_mode>(88), {}, {}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_invalid_position)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer(limits, FT_STEER_SEEK, {std::numeric_limits<double>::infinity(), 0, 0}, {}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_invalid_velocity)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer(limits, FT_STEER_FLEE, {}, {0, std::numeric_limits<double>::quiet_NaN(), 0}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_invalid_target)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_steer(limits, FT_STEER_SEEK, {}, {}, {0, 0, std::numeric_limits<double>::infinity()}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_invalid_distance)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_steer(limits, FT_STEER_SEEK, {-std::numeric_limits<double>::max(), 0, 0}, {}, {std::numeric_limits<double>::max(), 0, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}

FT_TEST(test_ai_steering_invalid_change)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    limits.acceleration = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_steer(limits, FT_STEER_SEEK, {}, {}, {}, 2.0, output));
    FT_ASSERT_DOUBLE_EQ(99, output.x);
    return (1);
}
