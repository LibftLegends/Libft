#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include <limits>
#include "../../Modules/Physics/RigidBody/rigid_body.hpp"

FT_TEST(test_physics_rigid_body_zero_mass)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    body.mass = 0.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_force(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_impulse(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_negative_mass)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    body.mass = -1.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_force(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_impulse(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_mass_nan)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    body.mass = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_force(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_impulse(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_velocity)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    body.velocity.x = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_force(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_impulse(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_center)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    body.shape.center.z = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_force(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_impulse(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_extent)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    body.shape.half_extent.y = 0.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_force(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_impulse(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_force)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    body.force.x = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_force(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_impulse(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_negative_bounce)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    body.restitution = -0.01;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_force(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_impulse(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_large_bounce)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    body.restitution = 1.1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_force(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_impulse(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_bounce_nan)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    body.restitution = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_force(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_apply_impulse(body, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, 1.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_zero_step)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, 0.0, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_reverse)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, -0.5, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_nan_step)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, std::numeric_limits<double>::quiet_NaN(), {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_infinite)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, std::numeric_limits<double>::infinity(), {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_gravity_nan)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, 1.0, {0, 0, std::numeric_limits<double>::quiet_NaN()}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_null)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_step_body(body, 1.0, {}, nullptr, 1U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_acceleration_overflow)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_step_body(body, std::numeric_limits<double>::max(), {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_travel_overflow)
{
    ft_rigid_body body;

    body.force.y = 7.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_step_body(body, 2.0, {std::numeric_limits<double>::max() / 2.0, 0, 0}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, body.force.y);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.y);
    return (1);
}
