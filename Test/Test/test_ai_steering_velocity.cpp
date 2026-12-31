#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Steering/steering.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"
#include <algorithm>

FT_TEST(test_ai_steering_seek)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_SEEK, {}, {}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(6, output.x);
    FT_ASSERT_DOUBLE_EQ(8, output.y);
    FT_ASSERT_DOUBLE_EQ(0, output.z);
    return (1);
}

FT_TEST(test_ai_steering_flee)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_FLEE, {}, {}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(-6, output.x);
    FT_ASSERT_DOUBLE_EQ(-8, output.y);
    FT_ASSERT_DOUBLE_EQ(0, output.z);
    return (1);
}

FT_TEST(test_ai_steering_arrive)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_ARRIVE, {}, {}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(3, output.x);
    FT_ASSERT_DOUBLE_EQ(4, output.y);
    FT_ASSERT_DOUBLE_EQ(0, output.z);
    return (1);
}

FT_TEST(test_ai_steering_far)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_ARRIVE, {}, {}, {20, 0, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(10, output.x);
    FT_ASSERT_DOUBLE_EQ(0, output.y);
    FT_ASSERT_DOUBLE_EQ(0, output.z);
    return (1);
}

FT_TEST(test_ai_steering_radius)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_ARRIVE, {}, {}, {0, 0, -10}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(0, output.x);
    FT_ASSERT_DOUBLE_EQ(0, output.y);
    FT_ASSERT_DOUBLE_EQ(-10, output.z);
    return (1);
}

FT_TEST(test_ai_steering_long_tick)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_ARRIVE, {}, {}, {0, 0, 5}, 2.0, output));
    FT_ASSERT_DOUBLE_EQ(0, output.x);
    FT_ASSERT_DOUBLE_EQ(0, output.y);
    FT_ASSERT_DOUBLE_EQ(2.5, output.z);
    return (1);
}

FT_TEST(test_ai_steering_accelerate)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_SEEK, {}, {}, {3, 4, 0}, 0.25, output));
    FT_ASSERT_DOUBLE_EQ(3, output.x);
    FT_ASSERT_DOUBLE_EQ(4, output.y);
    FT_ASSERT_DOUBLE_EQ(0, output.z);
    return (1);
}

FT_TEST(test_ai_steering_brake)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_ARRIVE, {}, {8, 0, 0}, {}, 0.25, output));
    FT_ASSERT_DOUBLE_EQ(3, output.x);
    FT_ASSERT_DOUBLE_EQ(0, output.y);
    FT_ASSERT_DOUBLE_EQ(0, output.z);
    return (1);
}

FT_TEST(test_ai_steering_reverse)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_FLEE, {}, {10, 0, 0}, {1, 0, 0}, 0.75, output));
    FT_ASSERT_DOUBLE_EQ(-5, output.x);
    FT_ASSERT_DOUBLE_EQ(0, output.y);
    FT_ASSERT_DOUBLE_EQ(0, output.z);
    return (1);
}

FT_TEST(test_ai_steering_target)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_SEEK, {}, {1, 2, 3}, {}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(0, output.x);
    FT_ASSERT_DOUBLE_EQ(0, output.y);
    FT_ASSERT_DOUBLE_EQ(0, output.z);
    return (1);
}

FT_TEST(test_ai_steering_stationary)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_FLEE, {}, {}, {}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(0, output.x);
    FT_ASSERT_DOUBLE_EQ(0, output.y);
    FT_ASSERT_DOUBLE_EQ(0, output.z);
    return (1);
}

FT_TEST(test_ai_steering_overspeed)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_SEEK, {}, {50, 0, 0}, {9, 0, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(30, output.x);
    FT_ASSERT_DOUBLE_EQ(0, output.y);
    FT_ASSERT_DOUBLE_EQ(0, output.z);
    return (1);
}

FT_TEST(test_ai_steering_coast)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    limits.acceleration = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_SEEK, {}, {0, 3, 0}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(0, output.x);
    FT_ASSERT_DOUBLE_EQ(3, output.y);
    return (1);
}

FT_TEST(test_ai_steering_stop)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    limits.speed = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_SEEK, {}, {1, 1, 1}, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(0, output.x);
    FT_ASSERT_DOUBLE_EQ(0, output.y);
    return (1);
}

FT_TEST(test_ai_steering_in_place)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    output = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_SEEK, {}, output, {3, 4, 0}, 1.0, output));
    FT_ASSERT_DOUBLE_EQ(8, output.y);
    return (1);
}

FT_TEST(test_ai_steering_allocation)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    cma_set_alloc_limit(1U);
    const int32_t status = ai_steer(limits, FT_STEER_SEEK, {}, {}, {3, 4, 0}, 1.0, output);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    return (1);
}

FT_TEST(test_ai_steering_reference)
{
    ft_steering limits = {10, 20, 10};
    ft_physics_vector output = {99, 99, 99};
    uint32_t index = 0U;
    while (index <= 4096U)
    {
        const double position = index / 128.0;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_steer(limits, FT_STEER_ARRIVE, {}, {}, {position, 0, 0}, 0.25, output));
        FT_ASSERT_DOUBLE_EQ(std::min(position, 5.0), output.x);
        ++index;
    }
    return (1);
}
