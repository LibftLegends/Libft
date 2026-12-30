#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include <limits>
#include "../../Modules/Physics/RigidBody/rigid_body.hpp"

FT_TEST(test_physics_rigid_body_gravity)
{
    ft_rigid_body body;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 0.5, {0, -10, 0}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(-5.0, body.velocity.y);
    FT_ASSERT_DOUBLE_EQ(-2.5, body.shape.center.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_momentum)
{
    ft_rigid_body body;
    body.velocity = {1, 2, 3};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(6.0, body.shape.center.z);
    FT_ASSERT_DOUBLE_EQ(2.0, body.shape.center.x);
    return (1);
}

FT_TEST(test_physics_rigid_body_accumulate)
{
    ft_rigid_body body;
    body.mass = 2.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_apply_force(body, {1, 2, 3}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_apply_force(body, {3, -2, 1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(2.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.y);
    FT_ASSERT_DOUBLE_EQ(2.0, body.velocity.z);
    FT_ASSERT_DOUBLE_EQ(0.0, body.force.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(4.0, body.shape.center.z);
    return (1);
}

FT_TEST(test_physics_rigid_body_impulse)
{
    ft_rigid_body body;
    body.mass = 4.0;
    body.force.y = 4.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_apply_impulse(body, {-4, 8, 12}));
    FT_ASSERT_DOUBLE_EQ(0.0, body.shape.center.z);
    FT_ASSERT_DOUBLE_EQ(-1.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(2.0, body.velocity.y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(3.0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_reset)
{
    ft_rigid_body body;
    body.velocity.x = 2.0;
    body.force.z = 3.0;
    body = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(0.0, body.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.z);
    return (1);
}

FT_TEST(test_physics_rigid_body_force_overflow)
{
    ft_rigid_body body;
    body.force.x = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_apply_force(body, {std::numeric_limits<double>::max(), 5, 0}));
    FT_ASSERT_DOUBLE_EQ(0.0, body.force.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_impulse_overflow)
{
    ft_rigid_body body;
    body.mass = 0.5;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_apply_impulse(body, {1, std::numeric_limits<double>::max(), 0}));
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.x);
    return (1);
}

FT_TEST(test_physics_rigid_body_force_nan)
{
    ft_rigid_body body;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_force(body, {0, std::numeric_limits<double>::quiet_NaN(), 0}));
    return (1);
}

FT_TEST(test_physics_rigid_body_impulse_nan)
{
    ft_rigid_body body;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_impulse(body, {std::numeric_limits<double>::infinity(), 1, 0}));
    return (1);
}
