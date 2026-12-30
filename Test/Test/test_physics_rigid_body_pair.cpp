#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include <limits>
#include "../../Modules/Physics/RigidBody/rigid_body.hpp"

FT_TEST(test_physics_rigid_body_elastic)
{
    ft_rigid_body body;
    ft_rigid_body other;

    body.velocity = {4, 2, 0};
    body.restitution = 1.0;
    other.restitution = 1;
    other.mass = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_resolve_contact(body, other, {2, 0, 0}));
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(4.0, other.velocity.x);
    FT_ASSERT_DOUBLE_EQ(2.0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_inelastic)
{
    ft_rigid_body body;
    ft_rigid_body other;

    body.velocity = {4, 2, 0};
    body.restitution = 1.0;
    other.restitution = 0;
    other.mass = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_resolve_contact(body, other, {2, 0, 0}));
    FT_ASSERT_DOUBLE_EQ(2.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(2.0, other.velocity.x);
    FT_ASSERT_DOUBLE_EQ(2.0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_unequal)
{
    ft_rigid_body body;
    ft_rigid_body other;

    body.velocity = {4, 2, 0};
    body.restitution = 1.0;
    other.restitution = 1;
    other.mass = 3;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_resolve_contact(body, other, {2, 0, 0}));
    FT_ASSERT_DOUBLE_EQ(-2.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(2.0, other.velocity.x);
    FT_ASSERT_DOUBLE_EQ(2.0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_damped)
{
    ft_rigid_body body;
    ft_rigid_body other;

    body.velocity = {4, 2, 0};
    body.restitution = 1.0;
    other.restitution = 0.5;
    other.mass = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_resolve_contact(body, other, {2, 0, 0}));
    FT_ASSERT_DOUBLE_EQ(1.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(3.0, other.velocity.x);
    FT_ASSERT_DOUBLE_EQ(2.0, body.velocity.y);
    return (1);
}

FT_TEST(test_physics_rigid_body_self)
{
    ft_rigid_body body;
    ft_rigid_body other;

    body.velocity = {4, 2, 0};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_resolve_contact(body, body, {1, 0, 0}));
    FT_ASSERT_DOUBLE_EQ(4.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(0.0, other.velocity.x);
    return (1);
}

FT_TEST(test_physics_rigid_body_separating)
{
    ft_rigid_body body;
    ft_rigid_body other;

    body.velocity = {4, 2, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_resolve_contact(body, other, {-1, 0, 0}));
    FT_ASSERT_DOUBLE_EQ(4.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(0.0, other.velocity.x);
    return (1);
}

FT_TEST(test_physics_rigid_body_parallel)
{
    ft_rigid_body body;
    ft_rigid_body other;

    body.velocity = {4, 2, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_resolve_contact(body, other, {0, 0, 1}));
    FT_ASSERT_DOUBLE_EQ(4.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(0.0, other.velocity.x);
    return (1);
}

FT_TEST(test_physics_rigid_body_no_normal)
{
    ft_rigid_body body;
    ft_rigid_body other;

    body.velocity = {4, 2, 0};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_resolve_contact(body, other, {0, 0, 0}));
    FT_ASSERT_DOUBLE_EQ(4.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(0.0, other.velocity.x);
    return (1);
}

FT_TEST(test_physics_rigid_body_nan_normal)
{
    ft_rigid_body body;
    ft_rigid_body other;

    body.velocity = {4, 2, 0};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_resolve_contact(body, other, {0, std::numeric_limits<double>::quiet_NaN(), 0}));
    FT_ASSERT_DOUBLE_EQ(4.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(0.0, other.velocity.x);
    return (1);
}
