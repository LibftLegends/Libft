#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Navigation/navigation.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"

FT_TEST(test_ai_navigation_zero)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 0, nullptr, 0U));
    FT_ASSERT_EQ(1U, agent.next);
    FT_ASSERT(!agent.blocked);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.y);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.z);
    return (1);
}

FT_TEST(test_ai_navigation_first)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 2, nullptr, 0U));
    FT_ASSERT_EQ(1U, agent.next);
    FT_ASSERT(!agent.blocked);
    FT_ASSERT_DOUBLE_EQ(2, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.y);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.z);
    return (1);
}

FT_TEST(test_ai_navigation_exact)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 3, nullptr, 0U));
    FT_ASSERT_EQ(2U, agent.next);
    FT_ASSERT(!agent.blocked);
    FT_ASSERT_DOUBLE_EQ(3, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.y);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.z);
    return (1);
}

FT_TEST(test_ai_navigation_turn)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 4, nullptr, 0U));
    FT_ASSERT_EQ(2U, agent.next);
    FT_ASSERT(!agent.blocked);
    FT_ASSERT_DOUBLE_EQ(3, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(1, agent.body.center.y);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.z);
    return (1);
}

FT_TEST(test_ai_navigation_second)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 7, nullptr, 0U));
    FT_ASSERT_EQ(3U, agent.next);
    FT_ASSERT(!agent.blocked);
    FT_ASSERT_DOUBLE_EQ(3, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(4, agent.body.center.y);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.z);
    return (1);
}

FT_TEST(test_ai_navigation_third)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 10, nullptr, 0U));
    FT_ASSERT_EQ(3U, agent.next);
    FT_ASSERT(!agent.blocked);
    FT_ASSERT_DOUBLE_EQ(3, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(4, agent.body.center.y);
    FT_ASSERT_DOUBLE_EQ(3, agent.body.center.z);
    return (1);
}

FT_TEST(test_ai_navigation_end)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 19, nullptr, 0U));
    FT_ASSERT_EQ(4U, agent.next);
    FT_ASSERT(!agent.blocked);
    FT_ASSERT_DOUBLE_EQ(3, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(4, agent.body.center.y);
    FT_ASSERT_DOUBLE_EQ(12, agent.body.center.z);
    return (1);
}

FT_TEST(test_ai_navigation_excess)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 99, nullptr, 0U));
    FT_ASSERT_EQ(4U, agent.next);
    FT_ASSERT(!agent.blocked);
    FT_ASSERT_DOUBLE_EQ(3, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(4, agent.body.center.y);
    FT_ASSERT_DOUBLE_EQ(12, agent.body.center.z);
    return (1);
}

FT_TEST(test_ai_navigation_diagonal)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    route[1] = {3, 4, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 2.5, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(1.5, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(2, agent.body.center.y);
    return (1);
}

FT_TEST(test_ai_navigation_repeat)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 20, nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 20, nullptr, 0U));
    FT_ASSERT_EQ(4U, agent.next);
    FT_ASSERT_DOUBLE_EQ(12, agent.body.center.z);
    return (1);
}

FT_TEST(test_ai_navigation_duplicates)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    route[1] = {};
    route[2] = {};
    route[3] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 4U, 0, nullptr, 0U));
    FT_ASSERT_EQ(4U, agent.next);
    return (1);
}

FT_TEST(test_ai_navigation_allocation)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    cma_set_alloc_limit(1U);
    const int32_t status = ai_navigation_step(agent, route, 4U, 20, nullptr, 0U);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(4U, agent.next);
    return (1);
}

FT_TEST(test_ai_navigation_empty)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 0U, 20, nullptr, 0U));
    FT_ASSERT_EQ(0U, agent.next);
    return (1);
}
