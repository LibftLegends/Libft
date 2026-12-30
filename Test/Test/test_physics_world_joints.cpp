#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/World/world.hpp"
#include <limits>

FT_TEST(test_physics_world_rope)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    ft_world_joint joint = {0U, 1U, {FT_ROPE, 3}};
    world.joints = &joint;
    world.joint_count = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_DOUBLE_EQ(1, bodies[0].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(4, bodies[1].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_anchor)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    ft_world_joint joint = {0U, 1U, {FT_ROPE, 3}};
    world.joints = &joint;
    world.joint_count = 1U;
    joint.second = SIZE_MAX;
    joint.anchor.y = 6;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_DOUBLE_EQ(3, bodies[0].shape.center.y);
    return (1);
}

FT_TEST(test_physics_world_spring)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    ft_world_joint joint = {0U, 1U, {FT_ROPE, 3}};
    world.joints = &joint;
    world.joint_count = 1U;
    joint.constraint = {FT_SPRING, 4, 1, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_DOUBLE_EQ(1, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(-1, bodies[1].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].force.x);
    return (1);
}

FT_TEST(test_physics_world_first)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    ft_world_joint joint = {0U, 1U, {FT_ROPE, 3}};
    world.joints = &joint;
    world.joint_count = 1U;
    joint.first = 2U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(5, bodies[1].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_second)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    ft_world_joint joint = {0U, 1U, {FT_ROPE, 3}};
    world.joints = &joint;
    world.joint_count = 1U;
    joint.second = 2U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(5, bodies[1].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_self)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    ft_world_joint joint = {0U, 1U, {FT_ROPE, 3}};
    world.joints = &joint;
    world.joint_count = 1U;
    joint.second = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(5, bodies[1].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_late)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    ft_world_joint joint = {0U, 1U, {FT_ROPE, 3}};
    world.joints = &joint;
    world.joint_count = 1U;
    joint.constraint.length = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(5, bodies[1].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_penetration)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    ft_world_joint joint = {0U, 1U, {FT_ROPE, 3}};
    world.joints = &joint;
    world.joint_count = 1U;
    joint.constraint.length = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(5, bodies[1].shape.center.x);
    return (1);
}
