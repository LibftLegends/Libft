#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_pathfinding.hpp"

// GSP-140
FT_TEST(test_game_spatial_operand_toggle_obstacle_finder_fresh)
{
    game_pathfinding finder;
    game_map3d grid;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(2U, 1U, 1U, 0));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        grid.toggle_obstacle(0U, 0U, 0U, &finder);
        return ;
    }));
    FT_ASSERT_EQ(0, grid.get(0U, 0U, 0U));
    return (1);
}

// GSP-141
FT_TEST(test_game_spatial_operand_toggle_obstacle_finder_destroyed)
{
    game_pathfinding finder;
    game_map3d grid;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(2U, 1U, 1U, 0));
    FT_ASSERT_EQ(1, test_guard_destroy(finder));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        grid.toggle_obstacle(0U, 0U, 0U, &finder);
        return ;
    }));
    FT_ASSERT_EQ(0, grid.get(0U, 0U, 0U));
    return (1);
}

// GSP-142
FT_TEST(test_game_spatial_operand_astar_grid_grid_fresh)
{
    game_pathfinding finder;
    game_map3d grid;
    ft_vector<game_path_step> path;
    game_path_step marker;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, marker.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, marker.set_coordinates(99U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.push_back(marker));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        finder.astar_grid(grid, 0U, 0U, 0U, 1U, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(1U, path.size());
    FT_ASSERT_EQ(99U, path[0].get_x());
    return (1);
}

// GSP-143
FT_TEST(test_game_spatial_operand_astar_grid_grid_destroyed)
{
    game_pathfinding finder;
    game_map3d grid;
    ft_vector<game_path_step> path;
    game_path_step marker;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, marker.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, marker.set_coordinates(99U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.push_back(marker));
    FT_ASSERT_EQ(1, test_guard_destroy(grid));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        finder.astar_grid(grid, 0U, 0U, 0U, 1U, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(1U, path.size());
    FT_ASSERT_EQ(99U, path[0].get_x());
    return (1);
}

// GSP-144
FT_TEST(test_game_spatial_operand_astar_grid_path_fresh)
{
    game_pathfinding finder;
    game_map3d grid;
    ft_vector<game_path_step> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(2U, 1U, 1U, 0));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        finder.astar_grid(grid, 0U, 0U, 0U, 1U, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, path.is_initialised());
    return (1);
}

// GSP-145
FT_TEST(test_game_spatial_operand_astar_grid_path_destroyed)
{
    game_pathfinding finder;
    game_map3d grid;
    ft_vector<game_path_step> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(2U, 1U, 1U, 0));
    FT_ASSERT_EQ(1, test_guard_destroy(path));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        finder.astar_grid(grid, 0U, 0U, 0U, 1U, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, path.is_initialised());
    return (1);
}

// GSP-146
FT_TEST(test_game_spatial_operand_dijkstra_graph_graph_fresh)
{
    game_pathfinding finder;
    ft_graph<int32_t> graph;
    ft_vector<ft_size_t> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.push_back(99U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        finder.dijkstra_graph(graph, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(1U, path.size());
    FT_ASSERT_EQ(99U, path[0]);
    return (1);
}

// GSP-147
FT_TEST(test_game_spatial_operand_dijkstra_graph_graph_destroyed)
{
    game_pathfinding finder;
    ft_graph<int32_t> graph;
    ft_vector<ft_size_t> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.push_back(99U));
    FT_ASSERT_EQ(1, test_guard_destroy(graph));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        finder.dijkstra_graph(graph, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(1U, path.size());
    FT_ASSERT_EQ(99U, path[0]);
    return (1);
}

// GSP-148
FT_TEST(test_game_spatial_operand_dijkstra_graph_path_fresh)
{
    game_pathfinding finder;
    ft_graph<int32_t> graph;
    ft_vector<ft_size_t> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, graph.initialize());
    FT_ASSERT_EQ(0U, graph.add_vertex(2));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        finder.dijkstra_graph(graph, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, path.is_initialised());
    return (1);
}

// GSP-149
FT_TEST(test_game_spatial_operand_dijkstra_graph_path_destroyed)
{
    game_pathfinding finder;
    ft_graph<int32_t> graph;
    ft_vector<ft_size_t> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, graph.initialize());
    FT_ASSERT_EQ(0U, graph.add_vertex(2));
    FT_ASSERT_EQ(1, test_guard_destroy(path));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        finder.dijkstra_graph(graph, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, path.is_initialised());
    return (1);
}

// GSP-150
FT_TEST(test_game_spatial_operand_recalculate_path_grid_fresh)
{
    game_pathfinding finder;
    game_map3d grid;
    ft_vector<game_path_step> path;
    game_path_step marker;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, marker.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, marker.set_coordinates(99U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.push_back(marker));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        finder.recalculate_path(grid, 0U, 0U, 0U, 1U, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(1U, path.size());
    FT_ASSERT_EQ(99U, path[0].get_x());
    return (1);
}

// GSP-151
FT_TEST(test_game_spatial_operand_recalculate_path_grid_destroyed)
{
    game_pathfinding finder;
    game_map3d grid;
    ft_vector<game_path_step> path;
    game_path_step marker;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, marker.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, marker.set_coordinates(99U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.push_back(marker));
    FT_ASSERT_EQ(1, test_guard_destroy(grid));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        finder.recalculate_path(grid, 0U, 0U, 0U, 1U, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(1U, path.size());
    FT_ASSERT_EQ(99U, path[0].get_x());
    return (1);
}

// GSP-152
FT_TEST(test_game_spatial_operand_recalculate_path_path_fresh)
{
    game_pathfinding finder;
    game_map3d grid;
    ft_vector<game_path_step> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(2U, 1U, 1U, 0));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        finder.recalculate_path(grid, 0U, 0U, 0U, 1U, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, path.is_initialised());
    return (1);
}

// GSP-153
FT_TEST(test_game_spatial_operand_recalculate_path_path_destroyed)
{
    game_pathfinding finder;
    game_map3d grid;
    ft_vector<game_path_step> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(2U, 1U, 1U, 0));
    FT_ASSERT_EQ(1, test_guard_destroy(path));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        finder.recalculate_path(grid, 0U, 0U, 0U, 1U, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, path.is_initialised());
    return (1);
}
