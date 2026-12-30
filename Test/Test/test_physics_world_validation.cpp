#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/World/world.hpp"
#include <limits>

FT_TEST(test_physics_world_invalid_zero)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_world_step(world, 0.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_negative)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_world_step(world, -1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_duration)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_world_step(world, std::numeric_limits<double>::infinity(), scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_gravity)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    world.gravity.x = std::numeric_limits<double>::quiet_NaN();
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_missing)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    world.bodies = nullptr;
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_null)
{
    ft_rigid_body bodies[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_world_step(world, 1.0, nullptr, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_alias)
{
    ft_rigid_body bodies[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_world_step(world, 1.0, bodies, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_partial)
{
    ft_rigid_body bodies[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_world_step(world, 1.0, bodies + 1, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_capacity)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_FULL, physics_world_step(world, 1.0, scratch, 1U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_tick)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    world.tick = UINT64_MAX;
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(UINT64_MAX, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_oversize)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    world.count = SIZE_MAX;
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_walls)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    world.wall_count = 1U;
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_joints)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    world.joint_count = 1U;
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_late)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[1].mass = -1;
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}

FT_TEST(test_physics_world_invalid_overflow)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[1].velocity.z = std::numeric_limits<double>::max();
    bodies[1].force.z = std::numeric_limits<double>::max();
    bodies[0].force.x = 2;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].force.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    return (1);
}
