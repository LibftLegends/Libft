#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Navigation/navigation.hpp"
#include "../../Modules/AI/Pathfinding/pathfinding.hpp"
#include <algorithm>

FT_TEST(test_ai_navigation_astar_detour)
{
    game_map3d grid;
    game_pathfinding finder;
    ft_vector<game_path_step> path;
    geometry_aabb3 wall;
    ft_navigation agent = {{{0, 1, 0}, {0.4, 0.4, 0.4}}};
    ft_physics_vector route[15];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(5, 3, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    grid.set(2U, 1U, 0U, 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.minimum.initialize(1.5, 0.5, -0.5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wall.maximum.initialize(2.5, 1.5, 0.5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.astar_grid(grid, 0, 1, 0, 4, 1, 0, path));
    FT_ASSERT_EQ(7U, path.size());
    ft_size_t index = 0U;
    while (index < path.size())
    {
        route[index] = {static_cast<double>(path[index].get_x()),
            static_cast<double>(path[index].get_y()), static_cast<double>(path[index].get_z())};
        ++index;
    }
    uint32_t steps = 0U;
    while (agent.next < path.size() && steps++ < 24U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_shortcut(agent, route, path.size(), &wall, 1U));
        FT_ASSERT(!agent.blocked);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, path.size(), 0.25, &wall, 1U));
        FT_ASSERT(!agent.blocked);
    }
    FT_ASSERT_EQ(path.size(), agent.next);
    FT_ASSERT_DOUBLE_EQ(4.0, agent.body.center.x);
    FT_ASSERT_DOUBLE_EQ(1.0, agent.body.center.y);
    return (1);
}

FT_TEST(test_ai_navigation_distance_reference)
{
    const ft_physics_vector route[3] = {{8, 0, 0}, {8, -5, 0}, {8, -5, 9}};
    uint32_t sample = 0U;

    while (sample <= 4096U)
    {
        const double budget = sample / 128.0;
        ft_navigation agent = {{{}, {1, 1, 1}}};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_navigation_step(agent, route, 3U, budget, nullptr, 0U));
        FT_ASSERT_DOUBLE_EQ(std::min(8.0, budget), agent.body.center.x);
        FT_ASSERT_DOUBLE_EQ(-std::clamp(budget - 8.0, 0.0, 5.0), agent.body.center.y);
        FT_ASSERT_DOUBLE_EQ(std::clamp(budget - 13.0, 0.0, 9.0), agent.body.center.z);
        ++sample;
    }
    return (1);
}
