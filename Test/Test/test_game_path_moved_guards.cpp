#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/AI/Pathfinding/pathfinding.hpp"

FT_TEST(test_game_path_step_receiver_matrix_enable_thread_safety_moved)
{
    game_path_step owner;

    game_path_step destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_path_step_receiver_matrix_set_coordinates_moved)
{
    game_path_step owner;

    game_path_step destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_coordinates(1U, 2U, 3U);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_path_step_receiver_matrix_set_x_moved)
{
    game_path_step owner;

    game_path_step destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_x(1);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_path_step_receiver_matrix_set_y_moved)
{
    game_path_step owner;

    game_path_step destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_y(1);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_path_step_receiver_matrix_set_z_moved)
{
    game_path_step owner;

    game_path_step destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_z(1);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_path_step_receiver_matrix_get_x_moved)
{
    game_path_step owner;

    game_path_step destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_x();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_path_step_receiver_matrix_get_y_moved)
{
    game_path_step owner;

    game_path_step destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_y();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_path_step_receiver_matrix_get_z_moved)
{
    game_path_step owner;

    game_path_step destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_z();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_pathfinding_receiver_matrix_enable_thread_safety_moved)
{
    game_pathfinding owner;

    game_pathfinding destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_pathfinding_receiver_matrix_lock_moved)
{
    game_pathfinding owner;
    ft_bool acquired = FT_FALSE;

    game_pathfinding destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_pathfinding_receiver_matrix_unlock_moved)
{
    game_pathfinding owner;

    game_pathfinding destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_map3d_receiver_matrix_enable_thread_safety_moved)
{
    game_map3d owner;

    game_map3d destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_map3d_receiver_matrix_lock_moved)
{
    game_map3d owner;
    ft_bool acquired = FT_FALSE;

    game_map3d destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_map3d_receiver_matrix_unlock_moved)
{
    game_map3d owner;

    game_map3d destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_map3d_receiver_matrix_resize_moved)
{
    game_map3d owner;

    game_map3d destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.resize(2U, 2U, 1U, 0);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_map3d_receiver_matrix_get_moved)
{
    game_map3d owner;

    game_map3d destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get(0U, 0U, 0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_map3d_receiver_matrix_set_moved)
{
    game_map3d owner;

    game_map3d destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set(0U, 0U, 0U, 1);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_map3d_receiver_matrix_toggle_obstacle_moved)
{
    game_map3d owner;

    game_map3d destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.toggle_obstacle(0U, 0U, 0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_map3d_receiver_matrix_get_width_moved)
{
    game_map3d owner;

    game_map3d destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_width();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_map3d_receiver_matrix_get_height_moved)
{
    game_map3d owner;

    game_map3d destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_height();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_map3d_receiver_matrix_get_depth_moved)
{
    game_map3d owner;

    game_map3d destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_depth();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_pathfinding_receiver_matrix_astar_grid_moved)
{
    game_pathfinding owner;
    game_map3d grid;
    ft_vector<game_path_step> path;

    game_pathfinding destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(2U, 1U, 1U, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.astar_grid(grid, 0U, 0U, 0U, 1U, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_pathfinding_receiver_matrix_dijkstra_graph_moved)
{
    game_pathfinding owner;
    ft_graph<int32_t> graph;
    ft_vector<ft_size_t> path;

    game_pathfinding destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, graph.initialize());
    FT_ASSERT_EQ(0U, graph.add_vertex(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dijkstra_graph(graph, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_pathfinding_receiver_matrix_update_obstacle_moved)
{
    game_pathfinding owner;

    game_pathfinding destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_obstacle(0U, 0U, 0U, 1);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_pathfinding_receiver_matrix_recalculate_path_moved)
{
    game_pathfinding owner;
    game_map3d grid;
    ft_vector<game_path_step> path;

    game_pathfinding destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(2U, 1U, 1U, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.recalculate_path(grid, 0U, 0U, 0U, 1U, 0U, 0U, path);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_game_map3d_receiver_matrix_is_obstacle_moved)
{
    game_map3d owner;

    game_map3d destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_obstacle(0U, 0U, 0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}
