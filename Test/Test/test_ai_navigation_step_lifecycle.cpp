#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Navigation/navigation.hpp"

FT_TEST(test_ai_navigation_step_propagate_minimum)
{
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(3, 1, 1));
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    const ft_physics_vector goal = {5, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.enable_thread_safety());
    pt_recursive_mutex_fail_lock_for_test = wall.minimum._mutex;
    const int32_t result = ai_navigation_step(agent, &goal, 1U, 5, &wall, 1U);
    pt_recursive_mutex_fail_lock_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(agent.next == 0U && !agent.blocked);
    FT_ASSERT_DOUBLE_EQ(0.0, agent.body.center.x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, &goal, 1U, 5, &wall, 1U));
    FT_ASSERT(agent.blocked && agent.next == 0U);
    FT_ASSERT_DOUBLE_EQ(1.5, agent.body.center.x);
    return (1);
}

FT_TEST(test_ai_navigation_step_propagate_maximum)
{
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(3, 1, 1));
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    const ft_physics_vector goal = {5, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.enable_thread_safety());
    pt_recursive_mutex_fail_lock_for_test = wall.maximum._mutex;
    const int32_t result = ai_navigation_step(agent, &goal, 1U, 5, &wall, 1U);
    pt_recursive_mutex_fail_lock_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(agent.next == 0U && !agent.blocked);
    FT_ASSERT_DOUBLE_EQ(0.0, agent.body.center.x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, &goal, 1U, 5, &wall, 1U));
    FT_ASSERT(agent.blocked && agent.next == 0U);
    FT_ASSERT_DOUBLE_EQ(1.5, agent.body.center.x);
    return (1);
}

FT_TEST(test_ai_navigation_step_reinitialize)
{
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(3, 1, 1));
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    const ft_physics_vector goal = {5, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, &goal, 1U, 5, &wall, 1U));
    FT_ASSERT(agent.blocked && agent.next == 0U);
    FT_ASSERT_DOUBLE_EQ(1.5, agent.body.center.x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(7, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(8, 1, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, &goal, 1U, 5, &wall, 1U));
    FT_ASSERT(!agent.blocked && agent.next == 1U);
    FT_ASSERT_DOUBLE_EQ(5.0, agent.body.center.x);
    return (1);
}

FT_TEST(test_ai_navigation_step_bad_wall)
{
    geometry_aabb3 wall;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(3, 1, 1));
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    const ft_physics_vector goal = {5, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2, 1, 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_navigation_step(agent, &goal, 1U, 5, &wall, 1U));
    FT_ASSERT(agent.next == 0U && !agent.blocked);
    FT_ASSERT_DOUBLE_EQ(0.0, agent.body.center.x);
    return (1);
}
