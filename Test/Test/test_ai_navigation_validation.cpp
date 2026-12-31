#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Navigation/navigation.hpp"
#include <limits>

FT_TEST(test_ai_navigation_invalid_negative)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    agent.blocked = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_navigation_step(agent, route, 4U, -1, nullptr, 0U));
    FT_ASSERT(agent.blocked);
    FT_ASSERT_EQ(0U, agent.next);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.y);
    return (1);
}

FT_TEST(test_ai_navigation_invalid_infinite)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    agent.blocked = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_navigation_step(agent, route, 4U, std::numeric_limits<double>::infinity(), nullptr, 0U));
    FT_ASSERT(agent.blocked);
    FT_ASSERT_EQ(0U, agent.next);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.y);
    return (1);
}

FT_TEST(test_ai_navigation_invalid_nan)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    agent.blocked = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_navigation_step(agent, route, 4U, std::numeric_limits<double>::quiet_NaN(), nullptr, 0U));
    FT_ASSERT(agent.blocked);
    FT_ASSERT_EQ(0U, agent.next);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.y);
    return (1);
}

FT_TEST(test_ai_navigation_invalid_missing)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    agent.blocked = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_navigation_step(agent, nullptr, 4U, 20, nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_navigation_shortcut(agent, route, 4U, nullptr, 1U));
    FT_ASSERT(agent.blocked);
    FT_ASSERT_EQ(0U, agent.next);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.y);
    return (1);
}

FT_TEST(test_ai_navigation_invalid_walls)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    agent.blocked = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_navigation_step(agent, route, 4U, 20, nullptr, 1U));
    FT_ASSERT(agent.blocked);
    FT_ASSERT_EQ(0U, agent.next);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.y);
    return (1);
}

FT_TEST(test_ai_navigation_invalid_cursor)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    agent.next = 5U;
    agent.blocked = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_navigation_step(agent, route, 4U, 20, nullptr, 0U));
    FT_ASSERT(agent.blocked);
    FT_ASSERT_EQ(5U, agent.next);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.y);
    return (1);
}

FT_TEST(test_ai_navigation_invalid_oversize)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    agent.blocked = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_navigation_step(agent, route, SIZE_MAX, 20, nullptr, 0U));
    FT_ASSERT(agent.blocked);
    FT_ASSERT_EQ(0U, agent.next);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.y);
    return (1);
}

FT_TEST(test_ai_navigation_invalid_body)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    agent.body.half_extent.x = 0;
    agent.blocked = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_navigation_step(agent, route, 4U, 20, nullptr, 0U));
    FT_ASSERT(agent.blocked);
    FT_ASSERT_EQ(0U, agent.next);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.y);
    return (1);
}

FT_TEST(test_ai_navigation_invalid_late)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    route[3].z = std::numeric_limits<double>::quiet_NaN();
    agent.blocked = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_navigation_step(agent, route, 4U, 20, nullptr, 0U));
    FT_ASSERT(agent.blocked);
    FT_ASSERT_EQ(0U, agent.next);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.y);
    return (1);
}

FT_TEST(test_ai_navigation_invalid_overflow)
{
    ft_navigation agent = {{{}, {0.5, 0.5, 0.5}}};
    ft_physics_vector route[4] = {{}, {3, 0, 0}, {3, 4, 0}, {3, 4, 12}};
    route[1] = {std::numeric_limits<double>::max(), std::numeric_limits<double>::max(), 0};
    agent.blocked = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_navigation_step(agent, route, 4U, 20, nullptr, 0U));
    FT_ASSERT(agent.blocked);
    FT_ASSERT_EQ(0U, agent.next);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(0, agent.body.center.y);
    return (1);
}

FT_TEST(test_ai_navigation_step_sweep_overflow_then_retry)
{
    // At this origin, subtracting and adding back the start rounds
    // the reconstructed endpoint beyond the largest finite double.
    const double origin = 0x1.8p+971;
    ft_navigation agent = {{{origin, 4, 5}, {1, 2, 3}}, 1U, FT_TRUE};
    ft_physics_vector route[] = {{}, {std::numeric_limits<double>::max(), 4, 5}};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_navigation_step(agent, route, 2U,
        std::numeric_limits<double>::max(), nullptr, 0U));
    FT_ASSERT_EQ(1U, agent.next);
    FT_ASSERT_EQ(FT_TRUE, agent.blocked);
    FT_ASSERT_DOUBLE_EQ(origin, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(4, agent.body.center.y);
    FT_ASSERT_DOUBLE_EQ(5, agent.body.center.z);
    FT_ASSERT_DOUBLE_EQ(3, agent.body.half_extent.z);
    route[1] = {origin, 4, 7};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 2U, 2, nullptr, 0U));
    FT_ASSERT_EQ(FT_FALSE, agent.blocked);
    FT_ASSERT_EQ(2U, agent.next);
    FT_ASSERT_DOUBLE_EQ(7, agent.body.center.z);
    return (1);
}

FT_TEST(test_ai_navigation_shortcut_sweep_overflow_then_retry)
{
    // At this origin, subtracting and adding back the start rounds
    // the reconstructed endpoint beyond the largest finite double.
    const double origin = 0x1.8p+971;
    ft_navigation agent = {{{origin, 4, 5}, {1, 2, 3}}, 1U, FT_TRUE};
    ft_physics_vector route[] = {{}, {std::numeric_limits<double>::max(), 4, 5}};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_navigation_shortcut(agent, route, 2U,
        nullptr, 0U));
    FT_ASSERT_EQ(1U, agent.next);
    FT_ASSERT_EQ(FT_TRUE, agent.blocked);
    FT_ASSERT_DOUBLE_EQ(origin, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(4, agent.body.center.y);
    FT_ASSERT_DOUBLE_EQ(5, agent.body.center.z);
    FT_ASSERT_DOUBLE_EQ(3, agent.body.half_extent.z);
    route[1] = {origin, 4, 7};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_shortcut(agent, route, 2U, nullptr, 0U));
    FT_ASSERT_EQ(FT_FALSE, agent.blocked);
    FT_ASSERT_EQ(1U, agent.next);
    FT_ASSERT_DOUBLE_EQ(5, agent.body.center.z);
    return (1);
}

FT_TEST(test_ai_navigation_rejects_nonfinite_y_and_z_then_reuses_empty_route)
{
    ft_navigation agent = {{{1, 2, 3}, {1, 2, 3}}, 0U, FT_TRUE};
    const ft_physics_vector route[] = {{1, std::numeric_limits<double>::infinity(), 3},
        {1, 2, std::numeric_limits<double>::quiet_NaN()}};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_navigation_step(agent, route, 2U, 1, nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_navigation_shortcut(agent, route, 2U, nullptr, 0U));
    FT_ASSERT_EQ(0U, agent.next);
    FT_ASSERT_EQ(FT_TRUE, agent.blocked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_shortcut(agent, nullptr, 0U, nullptr, 0U));
    FT_ASSERT_EQ(FT_FALSE, agent.blocked);
    FT_ASSERT_EQ(0U, agent.next);
    FT_ASSERT_DOUBLE_EQ(1, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(2, agent.body.center.y);
    FT_ASSERT_DOUBLE_EQ(3, agent.body.center.z);
    return (1);
}
