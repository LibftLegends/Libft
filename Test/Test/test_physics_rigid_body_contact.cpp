#include "test_physics_helpers.hpp"
#include <limits>
#include "../../Modules/Physics/RigidBody/rigid_body.hpp"

FT_TEST(test_physics_rigid_body_tunneling)
{
    ft_rigid_body body;
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {2.5, -5, -5}, {2.501, 5, 5}));
    body.velocity = {1000, 1, -2};
    body.restitution = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, walls, 1U));
    FT_ASSERT_DOUBLE_EQ(2.0, body.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(1.0, body.shape.center.y);
    FT_ASSERT_DOUBLE_EQ(-2.0, body.velocity.z);
    return (1);
}

FT_TEST(test_physics_rigid_body_slide)
{
    ft_rigid_body body;
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {2.5, -5, -5}, {2.501, 5, 5}));
    body.velocity = {5, 1, -2};
    body.restitution = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, walls, 1U));
    FT_ASSERT_DOUBLE_EQ(2.0, body.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(1.0, body.shape.center.y);
    FT_ASSERT_DOUBLE_EQ(-2.0, body.velocity.z);
    return (1);
}

FT_TEST(test_physics_rigid_body_bounce)
{
    ft_rigid_body body;
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {2.5, -5, -5}, {2.501, 5, 5}));
    body.velocity = {5, 1, -2};
    body.restitution = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, walls, 1U));
    FT_ASSERT_DOUBLE_EQ(-1.0, body.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(-5.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(1.0, body.shape.center.y);
    FT_ASSERT_DOUBLE_EQ(-2.0, body.velocity.z);
    return (1);
}

FT_TEST(test_physics_rigid_body_partial)
{
    ft_rigid_body body;
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {2.5, -5, -5}, {2.501, 5, 5}));
    body.velocity = {6, 1, -2};
    body.restitution = 0.5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, walls, 1U));
    FT_ASSERT_DOUBLE_EQ(0.0, body.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(-3.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(1.0, body.shape.center.y);
    FT_ASSERT_DOUBLE_EQ(-2.0, body.velocity.z);
    return (1);
}

FT_TEST(test_physics_rigid_body_endpoint)
{
    ft_rigid_body body;
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {2.5, -5, -5}, {2.501, 5, 5}));
    body.velocity = {2, 1, -2};
    body.restitution = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, walls, 1U));
    FT_ASSERT_DOUBLE_EQ(2.0, body.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(-2.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(1.0, body.shape.center.y);
    FT_ASSERT_DOUBLE_EQ(-2.0, body.velocity.z);
    return (1);
}

FT_TEST(test_physics_rigid_body_away)
{
    ft_rigid_body body;
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {2.5, -5, -5}, {2.501, 5, 5}));
    body.velocity = {-1, 1, -2};
    body.restitution = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, walls, 1U));
    FT_ASSERT_DOUBLE_EQ(-1.0, body.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(-1.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(1.0, body.shape.center.y);
    FT_ASSERT_DOUBLE_EQ(-2.0, body.velocity.z);
    return (1);
}

FT_TEST(test_physics_rigid_body_rest)
{
    ft_rigid_body body;
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {2.5, -5, -5}, {2.501, 5, 5}));
    body.shape.center.x = 2.0;
    uint32_t count = 0U;
    while (count++ < 120U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 0.01, {10, 0, 0}, walls, 1U));
    }
    FT_ASSERT_DOUBLE_EQ(2.0, body.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.x);
    return (1);
}

FT_TEST(test_physics_rigid_body_overlap)
{
    ft_rigid_body body;
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {2.5, -5, -5}, {2.501, 5, 5}));
    body.shape.center.x = 2.5;
    body.force.x = 1.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, physics_step_body(body, 1.0, {}, walls, 1U));
    FT_ASSERT_DOUBLE_EQ(1.0, body.force.x);
    FT_ASSERT_DOUBLE_EQ(0.0, body.velocity.x);
    return (1);
}

FT_TEST(test_physics_rigid_body_multiple)
{
    ft_rigid_body body;
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {2.5, -5, -5}, {2.501, 5, 5}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[1], {-3, -5, -5}, {-2.5, 5, 5}));
    body.restitution = 1.0;
    body.velocity.x = 8.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, walls, 2U));
    FT_ASSERT_DOUBLE_EQ(0.0, body.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(8.0, body.velocity.x);
    return (1);
}

FT_TEST(test_physics_rigid_body_limit)
{
    ft_rigid_body body;
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {2.5, -5, -5}, {2.501, 5, 5}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[1], {-3, -5, -5}, {-2.5, 5, 5}));
    body.restitution = 1.0;
    body.force.x = 100.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_step_body(body, 1.0, {}, walls, 2U));
    FT_ASSERT_DOUBLE_EQ(0.0, body.shape.center.x);
    FT_ASSERT_DOUBLE_EQ(100.0, body.force.x);
    return (1);
}

FT_TEST(test_physics_rigid_body_corner)
{
    ft_rigid_body body;
    geometry_aabb3 walls[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[0], {2.5, -5, -5}, {2.501, 5, 5}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(walls[1], {-5, 2.5, -5}, {5, 3, 5}));
    body.restitution = 1.0;
    body.velocity = {3, 3, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_step_body(body, 1.0, {}, walls, 2U));
    FT_ASSERT_DOUBLE_EQ(-3.0, body.velocity.x);
    FT_ASSERT_DOUBLE_EQ(-3.0, body.velocity.y);
    return (1);
}
