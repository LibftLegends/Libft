#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_pathfinding.hpp"
#include "../../Modules/Game/game_map3d.hpp"

// GSP-059
FT_TEST(test_game_path_step_receiver_matrix_enable_thread_safety_fresh)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GSP-060
FT_TEST(test_game_path_step_receiver_matrix_enable_thread_safety_destroyed)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GSP-061
FT_TEST(test_game_path_step_receiver_matrix_set_coordinates_fresh)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_coordinates(1U, 2U, 3U);
        return ;
    }));
    return (1);
}

// GSP-062
FT_TEST(test_game_path_step_receiver_matrix_set_coordinates_destroyed)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_coordinates(1U, 2U, 3U);
        return ;
    }));
    return (1);
}

// GSP-063
FT_TEST(test_game_path_step_receiver_matrix_set_x_fresh)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_x(1);
        return ;
    }));
    return (1);
}

// GSP-064
FT_TEST(test_game_path_step_receiver_matrix_set_x_destroyed)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_x(1);
        return ;
    }));
    return (1);
}

// GSP-065
FT_TEST(test_game_path_step_receiver_matrix_set_y_fresh)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_y(1);
        return ;
    }));
    return (1);
}

// GSP-066
FT_TEST(test_game_path_step_receiver_matrix_set_y_destroyed)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_y(1);
        return ;
    }));
    return (1);
}

// GSP-067
FT_TEST(test_game_path_step_receiver_matrix_set_z_fresh)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_z(1);
        return ;
    }));
    return (1);
}

// GSP-068
FT_TEST(test_game_path_step_receiver_matrix_set_z_destroyed)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_z(1);
        return ;
    }));
    return (1);
}

// GSP-069
FT_TEST(test_game_path_step_receiver_matrix_get_x_fresh)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_x();
        return ;
    }));
    return (1);
}

// GSP-070
FT_TEST(test_game_path_step_receiver_matrix_get_x_destroyed)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_x();
        return ;
    }));
    return (1);
}

// GSP-071
FT_TEST(test_game_path_step_receiver_matrix_get_y_fresh)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_y();
        return ;
    }));
    return (1);
}

// GSP-072
FT_TEST(test_game_path_step_receiver_matrix_get_y_destroyed)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_y();
        return ;
    }));
    return (1);
}

// GSP-073
FT_TEST(test_game_path_step_receiver_matrix_get_z_fresh)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_z();
        return ;
    }));
    return (1);
}

// GSP-074
FT_TEST(test_game_path_step_receiver_matrix_get_z_destroyed)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_z();
        return ;
    }));
    return (1);
}

// GSP-075
FT_TEST(test_game_pathfinding_receiver_matrix_enable_thread_safety_fresh)
{
    game_pathfinding owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GSP-076
FT_TEST(test_game_pathfinding_receiver_matrix_enable_thread_safety_destroyed)
{
    game_pathfinding owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GSP-077
FT_TEST(test_game_pathfinding_receiver_matrix_lock_fresh)
{
    game_pathfinding owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    return (1);
}

// GSP-078
FT_TEST(test_game_pathfinding_receiver_matrix_lock_destroyed)
{
    game_pathfinding owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    return (1);
}

// GSP-079
FT_TEST(test_game_pathfinding_receiver_matrix_unlock_fresh)
{
    game_pathfinding owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GSP-080
FT_TEST(test_game_pathfinding_receiver_matrix_unlock_destroyed)
{
    game_pathfinding owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GSP-081
FT_TEST(test_game_map3d_receiver_matrix_enable_thread_safety_fresh)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GSP-082
FT_TEST(test_game_map3d_receiver_matrix_enable_thread_safety_destroyed)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GSP-083
FT_TEST(test_game_map3d_receiver_matrix_lock_fresh)
{
    game_map3d owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    return (1);
}

// GSP-084
FT_TEST(test_game_map3d_receiver_matrix_lock_destroyed)
{
    game_map3d owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    return (1);
}

// GSP-085
FT_TEST(test_game_map3d_receiver_matrix_unlock_fresh)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GSP-086
FT_TEST(test_game_map3d_receiver_matrix_unlock_destroyed)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GSP-087
FT_TEST(test_game_map3d_receiver_matrix_resize_fresh)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.resize(2U, 2U, 1U, 0);
        return ;
    }));
    return (1);
}

// GSP-088
FT_TEST(test_game_map3d_receiver_matrix_resize_destroyed)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.resize(2U, 2U, 1U, 0);
        return ;
    }));
    return (1);
}

// GSP-089
FT_TEST(test_game_map3d_receiver_matrix_get_fresh)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get(0U, 0U, 0U);
        return ;
    }));
    return (1);
}

// GSP-090
FT_TEST(test_game_map3d_receiver_matrix_get_destroyed)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get(0U, 0U, 0U);
        return ;
    }));
    return (1);
}

// GSP-091
FT_TEST(test_game_map3d_receiver_matrix_set_fresh)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set(0U, 0U, 0U, 1);
        return ;
    }));
    return (1);
}

// GSP-092
FT_TEST(test_game_map3d_receiver_matrix_set_destroyed)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set(0U, 0U, 0U, 1);
        return ;
    }));
    return (1);
}

// GSP-093
FT_TEST(test_game_map3d_receiver_matrix_toggle_obstacle_fresh)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.toggle_obstacle(0U, 0U, 0U);
        return ;
    }));
    return (1);
}

// GSP-094
FT_TEST(test_game_map3d_receiver_matrix_toggle_obstacle_destroyed)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.toggle_obstacle(0U, 0U, 0U);
        return ;
    }));
    return (1);
}

// GSP-095
FT_TEST(test_game_map3d_receiver_matrix_get_width_fresh)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_width();
        return ;
    }));
    return (1);
}

// GSP-096
FT_TEST(test_game_map3d_receiver_matrix_get_width_destroyed)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_width();
        return ;
    }));
    return (1);
}

// GSP-097
FT_TEST(test_game_map3d_receiver_matrix_get_height_fresh)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_height();
        return ;
    }));
    return (1);
}

// GSP-098
FT_TEST(test_game_map3d_receiver_matrix_get_height_destroyed)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_height();
        return ;
    }));
    return (1);
}

// GSP-099
FT_TEST(test_game_map3d_receiver_matrix_get_depth_fresh)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_depth();
        return ;
    }));
    return (1);
}

// GSP-100
FT_TEST(test_game_map3d_receiver_matrix_get_depth_destroyed)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_depth();
        return ;
    }));
    return (1);
}

// GSP-101
FT_TEST(test_game_pathfinding_receiver_matrix_astar_grid_destroyed)
{
    game_pathfinding owner;
    game_map3d grid;
    ft_vector<game_path_step> path;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(2U, 1U, 1U, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.astar_grid(grid, 0U, 0U, 0U, 1U, 0U, 0U, path);
        return ;
    }));
    return (1);
}

// GSP-102
FT_TEST(test_game_pathfinding_receiver_matrix_dijkstra_graph_destroyed)
{
    game_pathfinding owner;
    ft_graph<int32_t> graph;
    ft_vector<ft_size_t> path;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, graph.initialize());
    FT_ASSERT_EQ(0U, graph.add_vertex(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.dijkstra_graph(graph, 0U, 0U, path);
        return ;
    }));
    return (1);
}

// GSP-103
FT_TEST(test_game_pathfinding_receiver_matrix_update_obstacle_destroyed)
{
    game_pathfinding owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_obstacle(0U, 0U, 0U, 1);
        return ;
    }));
    return (1);
}

// GSP-104
FT_TEST(test_game_pathfinding_receiver_matrix_recalculate_path_destroyed)
{
    game_pathfinding owner;
    game_map3d grid;
    ft_vector<game_path_step> path;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(2U, 1U, 1U, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.recalculate_path(grid, 0U, 0U, 0U, 1U, 0U, 0U, path);
        return ;
    }));
    return (1);
}

// GSP-105
FT_TEST(test_game_map3d_receiver_matrix_is_obstacle_fresh)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_obstacle(0U, 0U, 0U);
        return ;
    }));
    return (1);
}

// GSP-106
FT_TEST(test_game_map3d_receiver_matrix_is_obstacle_destroyed)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_obstacle(0U, 0U, 0U);
        return ;
    }));
    return (1);
}

// GSP-113
FT_TEST(test_game_path_step_receiver_matrix_get_error_fresh)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error();
        return ;
    }));
    return (1);
}

// GSP-114
FT_TEST(test_game_path_step_receiver_matrix_get_error_str_fresh)
{
    game_path_step owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    return (1);
}

// GSP-115
FT_TEST(test_game_pathfinding_receiver_matrix_get_error_fresh)
{
    game_pathfinding owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error();
        return ;
    }));
    return (1);
}

// GSP-116
FT_TEST(test_game_pathfinding_receiver_matrix_get_error_str_fresh)
{
    game_pathfinding owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    return (1);
}

// GSP-117
FT_TEST(test_game_map3d_receiver_matrix_get_error_fresh)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error();
        return ;
    }));
    return (1);
}

// GSP-118
FT_TEST(test_game_map3d_receiver_matrix_get_error_str_fresh)
{
    game_map3d owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    return (1);
}
