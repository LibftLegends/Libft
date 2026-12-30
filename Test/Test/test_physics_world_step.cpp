#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/World/world.hpp"
#include <limits>
#include "../../Modules/Memory/CMA/CMA.hpp"

FT_TEST(test_physics_world_free)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].velocity.x = 1;
    bodies[1].velocity.x = 2;
    bodies[0].restitution = 1;
    bodies[1].restitution = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(1U, world.tick);
    FT_ASSERT_DOUBLE_EQ(1, bodies[0].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(7, bodies[1].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(1, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(2, bodies[1].velocity.x);
    return (1);
}

FT_TEST(test_physics_world_bounce)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].velocity.x = 6;
    bodies[1].velocity.x = 0;
    bodies[0].restitution = 1;
    bodies[1].restitution = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(1U, world.tick);
    FT_ASSERT_DOUBLE_EQ(4, bodies[0].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(7, bodies[1].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(6, bodies[1].velocity.x);
    return (1);
}

FT_TEST(test_physics_world_head_on)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].velocity.x = 4;
    bodies[1].velocity.x = -4;
    bodies[0].restitution = 1;
    bodies[1].restitution = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(1U, world.tick);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(5, bodies[1].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(-4, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, bodies[1].velocity.x);
    return (1);
}

FT_TEST(test_physics_world_sticky)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].velocity.x = 8;
    bodies[1].velocity.x = 0;
    bodies[0].restitution = 0;
    bodies[1].restitution = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(1U, world.tick);
    FT_ASSERT_DOUBLE_EQ(6, bodies[0].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(7, bodies[1].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(4, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, bodies[1].velocity.x);
    return (1);
}

FT_TEST(test_physics_world_damped)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].velocity.x = 8;
    bodies[1].velocity.x = 0;
    bodies[0].restitution = 0.5;
    bodies[1].restitution = 0.5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(1U, world.tick);
    FT_ASSERT_DOUBLE_EQ(5, bodies[0].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(8, bodies[1].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(6, bodies[1].velocity.x);
    return (1);
}

FT_TEST(test_physics_world_end)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].velocity.x = 4;
    bodies[1].velocity.x = 0;
    bodies[0].restitution = 1;
    bodies[1].restitution = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(1U, world.tick);
    FT_ASSERT_DOUBLE_EQ(4, bodies[0].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(5, bodies[1].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, bodies[1].velocity.x);
    return (1);
}

FT_TEST(test_physics_world_tunnel)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].velocity.x = 10000;
    bodies[1].velocity.x = 0;
    bodies[0].restitution = 1;
    bodies[1].restitution = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(1U, world.tick);
    FT_ASSERT_DOUBLE_EQ(4, bodies[0].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(10001, bodies[1].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(10000, bodies[1].velocity.x);
    return (1);
}

FT_TEST(test_physics_world_rest)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[0].velocity.x = 0;
    bodies[1].velocity.x = 0;
    bodies[0].restitution = 0;
    bodies[1].restitution = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(1U, world.tick);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(5, bodies[1].shape.center.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(0, bodies[1].velocity.x);
    return (1);
}

FT_TEST(test_physics_world_force)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[1].mass = 2;
    bodies[1].force.z = 8;
    world.gravity.y = -10;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_DOUBLE_EQ(-30, bodies[0].shape.center.y);
    FT_ASSERT_DOUBLE_EQ(4, bodies[1].velocity.z);
    FT_ASSERT_DOUBLE_EQ(0, bodies[1].force.z);
    FT_ASSERT_DOUBLE_EQ(8, bodies[1].shape.center.z);
    return (1);
}

FT_TEST(test_physics_world_reset)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    world = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, nullptr, 0U));
    FT_ASSERT_EQ(1U, world.tick);
    return (1);
}

FT_TEST(test_physics_world_limit)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    cma_set_alloc_limit(1U);
    const int32_t status = physics_world_step(world, 1.0, scratch, 2U);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(1U, world.tick);
    return (1);
}

FT_TEST(test_physics_world_corner)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[1].shape.center.y = 5;
    bodies[0].velocity = {8, 8, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_DOUBLE_EQ(4, bodies[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, bodies[0].velocity.y);
    return (1);
}

FT_TEST(test_physics_world_unequal)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[1].mass = 2;
    bodies[0].velocity.x = 7;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_DOUBLE_EQ(7.0 / 3.0, bodies[0].velocity.x);
    return (1);
}

FT_TEST(test_physics_world_overlap_retry)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    bodies[1].shape.center.x = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(0U, world.tick);
    bodies[1].shape.center.x = 10;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(1U, world.tick);
    return (1);
}
