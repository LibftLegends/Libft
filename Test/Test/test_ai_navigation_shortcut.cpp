#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Navigation/navigation.hpp"
#include <limits>

FT_TEST(test_ai_navigation_block)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2.1, 1, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 20, &wall, 1U));
    FT_ASSERT(agent.blocked);
    FT_ASSERT_EQ(1U, agent.next);
    FT_ASSERT_DOUBLE_EQ(1.5, agent.body.center.x);
    return (1);
}

FT_TEST(test_ai_navigation_resume)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2.1, 1, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 20, &wall, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 20, nullptr, 0U));
    FT_ASSERT(!agent.blocked);
    FT_ASSERT_EQ(4U, agent.next);
    return (1);
}

FT_TEST(test_ai_navigation_face)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2.1, 1, 1));
    route[1].x = 1.5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 1.5, &wall, 1U));
    FT_ASSERT(!agent.blocked);
    FT_ASSERT_EQ(2U, agent.next);
    return (1);
}

FT_TEST(test_ai_navigation_overlap)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2.1, 1, 1));
    agent.body.center.x = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, ai_navigation_step(agent, route, 4U, 20, &wall, 1U));
    FT_ASSERT_EQ(0U, agent.next);
    return (1);
}

FT_TEST(test_ai_navigation_shortcut)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2.1, 1, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_shortcut(agent, route, 4U, &wall, 1U));
    FT_ASSERT_EQ(3U, agent.next);
    FT_ASSERT(!agent.blocked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 20, &wall, 1U));
    FT_ASSERT_EQ(4U, agent.next);
    return (1);
}

FT_TEST(test_ai_navigation_detour)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2.1, 1, 1));
    route[3] = {5, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_shortcut(agent, route, 4U, &wall, 1U));
    FT_ASSERT_EQ(2U, agent.next);
    FT_ASSERT(!agent.blocked);
    return (1);
}

FT_TEST(test_ai_navigation_clearance)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2.1, 1, 1));
    agent.next = 1U;
    route[1] = {3, 1.1, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_shortcut(agent, route, 2U, &wall, 1U));
    FT_ASSERT(agent.blocked);
    FT_ASSERT_EQ(1U, agent.next);
    return (1);
}

FT_TEST(test_ai_navigation_arrived)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2.1, 1, 1));
    agent.next = 4U;
    agent.blocked = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_shortcut(agent, route, 4U, &wall, 1U));
    FT_ASSERT(!agent.blocked);
    return (1);
}

FT_TEST(test_ai_navigation_lock)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2.1, 1, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.enable_thread_safety());
    pt_recursive_mutex_fail_lock_for_test = wall.minimum._mutex;
    const int32_t result = ai_navigation_shortcut(agent, route, 4U, &wall, 1U);
    pt_recursive_mutex_fail_lock_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(0U, agent.next);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_shortcut(agent, route, 4U, &wall, 1U));
    return (1);
}

FT_TEST(test_ai_navigation_bad_target)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    geometry_aabb3 wall;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(2, -1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2.1, 1, 1));
    route[3].x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_navigation_shortcut(agent, route, 4U, &wall, 1U));
    FT_ASSERT_EQ(0U, agent.next);
    return (1);
}
