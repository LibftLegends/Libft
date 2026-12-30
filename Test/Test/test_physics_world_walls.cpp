#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/World/world.hpp"
#include <limits>

FT_TEST(test_physics_world_ground)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(-20, -2, -10));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(20, -1.5, 10));
    world.walls = &wall;
    world.wall_count = 1U;
    world.gravity.y = -2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_DOUBLE_EQ(-1, bodies[0].shape.center.y);
    FT_ASSERT_DOUBLE_EQ(-1, bodies[1].shape.center.y);
    FT_ASSERT_DOUBLE_EQ(0, bodies[1].velocity.y);
    return (1);
}

FT_TEST(test_physics_world_tie)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(-20, -2, -10));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(20, -1.5, 10));
    world.walls = &wall;
    world.wall_count = 1U;
    world.gravity.y = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_DOUBLE_EQ(0, bodies[0].velocity.y);
    FT_ASSERT_DOUBLE_EQ(0, bodies[1].velocity.y);
    return (1);
}

FT_TEST(test_physics_world_lock)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(-20, -2, -10));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(20, -1.5, 10));
    world.walls = &wall;
    world.wall_count = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.enable_thread_safety());
    pt_recursive_mutex_fail_lock_for_test = wall.minimum._mutex;
    const int32_t status = physics_world_step(world, 1.0, scratch, 2U);
    pt_recursive_mutex_fail_lock_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(0U, world.tick);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_EQ(1U, world.tick);
    return (1);
}

FT_TEST(test_physics_world_wall_bounce)
{
    ft_rigid_body bodies[2];
    ft_rigid_body scratch[2];
    ft_physics_world world = {bodies, 2U};

    bodies[1].shape.center.x = 5;
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(-20, -2, -10));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(20, -1.5, 10));
    world.walls = &wall;
    world.wall_count = 1U;
    bodies[0].restitution = 1;
    bodies[0].velocity.y = -4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_world_step(world, 1.0, scratch, 2U));
    FT_ASSERT_DOUBLE_EQ(2, bodies[0].shape.center.y);
    FT_ASSERT_DOUBLE_EQ(4, bodies[0].velocity.y);
    return (1);
}
