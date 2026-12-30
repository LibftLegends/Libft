#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/Constraint/constraint.hpp"
#include <limits>

FT_TEST(test_physics_constraint_limit_upper)
{
    ft_rigid_body body;
    body.shape.center.z = 4;
    body.velocity = {1, 5, 2};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_limit_motion(body, {-1, 0, -2}, {1, 0, 2}));
    FT_ASSERT_DOUBLE_EQ(2, body.shape.center.z);
    FT_ASSERT_DOUBLE_EQ(0, body.velocity.z);
    FT_ASSERT_DOUBLE_EQ(1, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_constraint_limit_lower)
{
    ft_rigid_body body;
    body.shape.center.z = -5;
    body.velocity = {1, 5, -3};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_limit_motion(body, {-1, 0, -2}, {1, 0, 2}));
    FT_ASSERT_DOUBLE_EQ(-2, body.shape.center.z);
    FT_ASSERT_DOUBLE_EQ(0, body.velocity.z);
    FT_ASSERT_DOUBLE_EQ(1, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_constraint_limit_inside)
{
    ft_rigid_body body;
    body.shape.center.z = 1;
    body.velocity = {1, 5, 2};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_limit_motion(body, {-1, 0, -2}, {1, 0, 2}));
    FT_ASSERT_DOUBLE_EQ(1, body.shape.center.z);
    FT_ASSERT_DOUBLE_EQ(2, body.velocity.z);
    FT_ASSERT_DOUBLE_EQ(1, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_constraint_limit_returning)
{
    ft_rigid_body body;
    body.shape.center.z = 4;
    body.velocity = {1, 5, -1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_limit_motion(body, {-1, 0, -2}, {1, 0, 2}));
    FT_ASSERT_DOUBLE_EQ(2, body.shape.center.z);
    FT_ASSERT_DOUBLE_EQ(-1, body.velocity.z);
    FT_ASSERT_DOUBLE_EQ(1, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_constraint_limit_boundary)
{
    ft_rigid_body body;
    body.shape.center.z = 2;
    body.velocity = {1, 5, 1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_limit_motion(body, {-1, 0, -2}, {1, 0, 2}));
    FT_ASSERT_DOUBLE_EQ(2, body.shape.center.z);
    FT_ASSERT_DOUBLE_EQ(0, body.velocity.z);
    FT_ASSERT_DOUBLE_EQ(1, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_constraint_limit_inverted)
{
    ft_rigid_body body;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_limit_motion(body, {0, 0, 1}, {}));
    return (1);
}

FT_TEST(test_physics_constraint_limit_invalid)
{
    ft_rigid_body body;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_limit_motion(body, {}, {1, std::numeric_limits<double>::quiet_NaN(), 1}));
    return (1);
}
