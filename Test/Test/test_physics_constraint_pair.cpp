#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/Constraint/constraint.hpp"
#include <limits>
#include "../../Modules/Memory/CMA/CMA.hpp"

FT_TEST(test_physics_constraint_distance)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    right.velocity = {2, 4, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_pair(left, right, {FT_DISTANCE_JOINT, 2}));
    FT_ASSERT_DOUBLE_EQ(2, left.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(4, right.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(1, left.velocity.x);
    FT_ASSERT_DOUBLE_EQ(1, right.velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, right.velocity.y);
    FT_ASSERT_DOUBLE_EQ(0, left.force.x);
    FT_ASSERT_DOUBLE_EQ(0, right.force.x);
    return (1);
}

FT_TEST(test_physics_constraint_extend)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    right.velocity = {2, 4, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_pair(left, right, {FT_DISTANCE_JOINT, 8}));
    FT_ASSERT_DOUBLE_EQ(-1, left.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(7, right.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(1, left.velocity.x);
    FT_ASSERT_DOUBLE_EQ(1, right.velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, right.velocity.y);
    FT_ASSERT_DOUBLE_EQ(0, left.force.x);
    FT_ASSERT_DOUBLE_EQ(0, right.force.x);
    return (1);
}

FT_TEST(test_physics_constraint_slack)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    right.velocity = {2, 4, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_pair(left, right, {FT_ROPE, 7}));
    FT_ASSERT_DOUBLE_EQ(0, left.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(0, left.velocity.x);
    FT_ASSERT_DOUBLE_EQ(2, right.velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, right.velocity.y);
    FT_ASSERT_DOUBLE_EQ(0, left.force.x);
    FT_ASSERT_DOUBLE_EQ(0, right.force.x);
    return (1);
}

FT_TEST(test_physics_constraint_taut)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    right.velocity = {2, 4, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_pair(left, right, {FT_ROPE, 6}));
    FT_ASSERT_DOUBLE_EQ(0, left.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(1, left.velocity.x);
    FT_ASSERT_DOUBLE_EQ(1, right.velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, right.velocity.y);
    FT_ASSERT_DOUBLE_EQ(0, left.force.x);
    FT_ASSERT_DOUBLE_EQ(0, right.force.x);
    return (1);
}

FT_TEST(test_physics_constraint_stretch)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    right.velocity = {2, 4, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_pair(left, right, {FT_ROPE, 4}));
    FT_ASSERT_DOUBLE_EQ(1, left.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(5, right.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(1, left.velocity.x);
    FT_ASSERT_DOUBLE_EQ(1, right.velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, right.velocity.y);
    FT_ASSERT_DOUBLE_EQ(0, left.force.x);
    FT_ASSERT_DOUBLE_EQ(0, right.force.x);
    return (1);
}

FT_TEST(test_physics_constraint_spring)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    right.velocity = {2, 4, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_pair(left, right, {FT_SPRING, 4, 3}));
    FT_ASSERT_DOUBLE_EQ(0, left.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(0, left.velocity.x);
    FT_ASSERT_DOUBLE_EQ(2, right.velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, right.velocity.y);
    FT_ASSERT_DOUBLE_EQ(6, left.force.x);
    FT_ASSERT_DOUBLE_EQ(-6, right.force.x);
    return (1);
}

FT_TEST(test_physics_constraint_compression)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    right.velocity = {2, 4, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_pair(left, right, {FT_SPRING, 8, 3}));
    FT_ASSERT_DOUBLE_EQ(0, left.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(0, left.velocity.x);
    FT_ASSERT_DOUBLE_EQ(2, right.velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, right.velocity.y);
    FT_ASSERT_DOUBLE_EQ(-6, left.force.x);
    FT_ASSERT_DOUBLE_EQ(6, right.force.x);
    return (1);
}

FT_TEST(test_physics_constraint_damping)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_constrain_pair(left, right, {FT_SPRING, 1, 0, -1}));
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    return (1);
}

FT_TEST(test_physics_constraint_combined)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    right.velocity = {2, 4, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_pair(left, right, {FT_SPRING, 4, 3, 1}));
    FT_ASSERT_DOUBLE_EQ(0, left.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(0, left.velocity.x);
    FT_ASSERT_DOUBLE_EQ(2, right.velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, right.velocity.y);
    FT_ASSERT_DOUBLE_EQ(8, left.force.x);
    FT_ASSERT_DOUBLE_EQ(-8, right.force.x);
    return (1);
}

FT_TEST(test_physics_constraint_approach)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    left.velocity.x = 4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_pair(left, right, {FT_ROPE, 2}));
    FT_ASSERT_DOUBLE_EQ(4, left.velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, right.velocity.x);
    return (1);
}

FT_TEST(test_physics_constraint_unequal)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    right.mass = 3;
    left.velocity.x = 4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_pair(left, right, {FT_DISTANCE_JOINT, 2}));
    FT_ASSERT_DOUBLE_EQ(3, left.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(5, right.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(1, left.velocity.x);
    FT_ASSERT_DOUBLE_EQ(1, right.velocity.x);
    return (1);
}

FT_TEST(test_physics_constraint_coincident)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    right.shape.center = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_pair(left, right, {FT_DISTANCE_JOINT, 4}));
    FT_ASSERT_DOUBLE_EQ(-2, left.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(2, right.shape.center.x);
    return (1);
}

FT_TEST(test_physics_constraint_pin)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    left.velocity.z = -4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_constrain_pair(left, right, {FT_DISTANCE_JOINT, 0}));
    FT_ASSERT_DOUBLE_EQ(-2, left.velocity.z);
    FT_ASSERT_DOUBLE_EQ(-2, right.velocity.z);
    FT_ASSERT_DOUBLE_EQ(3, right.shape.center.x);
    return (1);
}

FT_TEST(test_physics_constraint_alias)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_constrain_pair(left, left, {}));
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    return (1);
}

FT_TEST(test_physics_constraint_overflow)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    left.shape.center.x = -std::numeric_limits<double>::max();
    right.shape.center.x = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_constrain_pair(left, right, {FT_ROPE, 1}));
    FT_ASSERT(left.shape.center.x < 0 && right.shape.center.x > 0);
    return (1);
}

FT_TEST(test_physics_constraint_late_overflow)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    right.force.x = -std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_constrain_pair(left, right, {FT_SPRING, 5, std::numeric_limits<double>::max()}));
    FT_ASSERT_DOUBLE_EQ(0, left.force.x);
    return (1);
}

FT_TEST(test_physics_constraint_allocation)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    cma_set_alloc_limit(1U);
    const int32_t status = physics_constrain_pair(left, right, {FT_ROPE, 2});
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_DOUBLE_EQ(2, left.shape.center.x);
    return (1);
}

FT_TEST(test_physics_constraint_negative)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_constrain_pair(left, right, {FT_ROPE, -1}));
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    return (1);
}

FT_TEST(test_physics_constraint_bad_length)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_constrain_pair(left, right, {FT_ROPE, std::numeric_limits<double>::infinity()}));
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    return (1);
}

FT_TEST(test_physics_constraint_stiffness)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_constrain_pair(left, right, {FT_SPRING, 1, -3}));
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    return (1);
}

FT_TEST(test_physics_constraint_nan_stiffness)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_constrain_pair(left, right, {FT_SPRING, 1, std::numeric_limits<double>::quiet_NaN()}));
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    return (1);
}

FT_TEST(test_physics_constraint_nan_damping)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_constrain_pair(left, right, {FT_SPRING, 1, 0, std::numeric_limits<double>::quiet_NaN()}));
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    return (1);
}

FT_TEST(test_physics_constraint_kind)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_constrain_pair(left, right, {static_cast<ft_constraint_kind>(99)}));
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    return (1);
}

FT_TEST(test_physics_constraint_left_invalid)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    left.mass = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_constrain_pair(left, right, {FT_ROPE, 1}));
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    return (1);
}

FT_TEST(test_physics_constraint_right_invalid)
{
    ft_rigid_body left;
    ft_rigid_body right;

    right.shape.center.x = 6.0;
    right.mass = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_constrain_pair(left, right, {FT_ROPE, 1}));
    FT_ASSERT_DOUBLE_EQ(6, right.shape.center.x);
    return (1);
}
