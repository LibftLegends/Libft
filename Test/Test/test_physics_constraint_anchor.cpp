#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/Constraint/constraint.hpp"
#include <limits>

FT_TEST(test_physics_constraint_anchor_fixed)
{
    ft_rigid_body body;
    body.shape.center.y = 4;
    body.velocity = {0, 3, 1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_anchor(body, {}, {FT_DISTANCE_JOINT, 2}));
    FT_ASSERT_DOUBLE_EQ(2, body.shape.center.y);
    FT_ASSERT_DOUBLE_EQ(0, body.velocity.y);
    FT_ASSERT_DOUBLE_EQ(1, body.velocity.z);
    FT_ASSERT_DOUBLE_EQ(0, body.force.y);
    return (1);
}

FT_TEST(test_physics_constraint_anchor_slack)
{
    ft_rigid_body body;
    body.shape.center.y = 4;
    body.velocity = {0, 3, 1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_anchor(body, {}, {FT_ROPE, 5}));
    FT_ASSERT_DOUBLE_EQ(4, body.shape.center.y);
    FT_ASSERT_DOUBLE_EQ(3, body.velocity.y);
    FT_ASSERT_DOUBLE_EQ(1, body.velocity.z);
    FT_ASSERT_DOUBLE_EQ(0, body.force.y);
    return (1);
}

FT_TEST(test_physics_constraint_anchor_pin)
{
    ft_rigid_body body;
    body.shape.center.y = 4;
    body.velocity = {0, 3, 1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_anchor(body, {}, {FT_DISTANCE_JOINT, 0}));
    FT_ASSERT_DOUBLE_EQ(0, body.shape.center.y);
    FT_ASSERT_DOUBLE_EQ(0, body.velocity.y);
    FT_ASSERT_DOUBLE_EQ(0, body.velocity.z);
    FT_ASSERT_DOUBLE_EQ(0, body.force.y);
    return (1);
}

FT_TEST(test_physics_constraint_anchor_spring)
{
    ft_rigid_body body;
    body.shape.center.y = 4;
    body.velocity = {0, 3, 1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_anchor(body, {}, {FT_SPRING, 1, 2, 1}));
    FT_ASSERT_DOUBLE_EQ(4, body.shape.center.y);
    FT_ASSERT_DOUBLE_EQ(3, body.velocity.y);
    FT_ASSERT_DOUBLE_EQ(1, body.velocity.z);
    FT_ASSERT_DOUBLE_EQ(-9, body.force.y);
    return (1);
}

FT_TEST(test_physics_constraint_anchor_rope)
{
    ft_rigid_body body;
    body.shape.center.y = 4;
    body.velocity = {0, 3, 1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_anchor(body, {}, {FT_ROPE, 2}));
    FT_ASSERT_DOUBLE_EQ(2, body.shape.center.y);
    FT_ASSERT_DOUBLE_EQ(0, body.velocity.y);
    FT_ASSERT_DOUBLE_EQ(1, body.velocity.z);
    FT_ASSERT_DOUBLE_EQ(0, body.force.y);
    return (1);
}

FT_TEST(test_physics_constraint_anchor_invalid)
{
    ft_rigid_body body;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_constrain_anchor(body, {0, 0, std::numeric_limits<double>::infinity()}, {}));
    return (1);
}
