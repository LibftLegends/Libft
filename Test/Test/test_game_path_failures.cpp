#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/AI/Pathfinding/pathfinding.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"

static void path_lock_error(int32_t status)
{
    pt_recursive_mutex_lock_override_error_code.store(status, std::memory_order_release);
    return ;
}

FT_TEST(test_game_pathfinding_grid_lock_error_preserves_output)
{
    game_pathfinding finder;
    game_map3d grid;
    ft_vector<game_path_step> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(3U, 1U, 1U, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.astar_grid(grid, 1U, 0U, 0U, 2U, 0U, 0U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = finder.astar_grid(grid, 0U, 0U, 0U, 2U, 0U, 0U, path);
    const int32_t error = finder.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(result, error);
    FT_ASSERT_EQ(2U, path.size());
    FT_ASSERT_EQ(1U, path[0].get_x());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.astar_grid(grid, 0U, 0U, 0U, 2U, 0U, 0U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.get_error());
    FT_ASSERT_EQ(3U, path.size());
    return (1);
}

FT_TEST(test_game_pathfinding_dijkstra_invalid_vertex_reports_exact_error)
{
    game_pathfinding finder;
    ft_graph<int32_t> graph;
    ft_vector<ft_size_t> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, graph.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(0U, graph.add_vertex(8));
    FT_ASSERT_EQ(FT_ERR_GAME_INVALID_MOVE, finder.dijkstra_graph(graph, 0U, 1U, path));
    FT_ASSERT_EQ(FT_ERR_GAME_INVALID_MOVE, finder.get_error());
    FT_ASSERT_EQ(0U, path.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.dijkstra_graph(graph, 0U, 0U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.get_error());
    FT_ASSERT_EQ(1U, path.size());
    FT_ASSERT_EQ(0U, path[0]);
    return (1);
}

FT_TEST(test_game_map3d_listener_lock_failure_reports_committed_edit)
{
    game_pathfinding finder;
    game_map3d grid;
    ft_vector<game_path_step> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(3U, 1U, 1U, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.recalculate_path(grid, 0U, 0U, 0U, 2U, 0U, 0U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    grid.toggle_obstacle(1U, 0U, 0U, &finder);
    const int32_t error = grid.get_error();
    const int32_t notified = finder.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, notified);
    FT_ASSERT_EQ(notified, error);
    FT_ASSERT_EQ(1, grid.get(1U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_GAME_INVALID_MOVE,
        finder.recalculate_path(grid, 0U, 0U, 0U, 2U, 0U, 0U, path));
    grid.toggle_obstacle(1U, 0U, 0U, &finder);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.recalculate_path(grid, 0U, 0U, 0U, 2U, 0U, 0U, path));
    return (1);
}

FT_TEST(test_game_path_step_get_x_lock_failure_preserves_state)
{
    game_path_step value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.set_coordinates(8U, 9U, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.get_x();
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(8U, value.get_x());
    FT_ASSERT_EQ(9U, value.get_y());
    FT_ASSERT_EQ(10U, value.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_path_step_get_y_lock_failure_preserves_state)
{
    game_path_step value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.set_coordinates(8U, 9U, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.get_y();
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(8U, value.get_x());
    FT_ASSERT_EQ(9U, value.get_y());
    FT_ASSERT_EQ(10U, value.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_path_step_get_z_lock_failure_preserves_state)
{
    game_path_step value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.set_coordinates(8U, 9U, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.get_z();
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(8U, value.get_x());
    FT_ASSERT_EQ(9U, value.get_y());
    FT_ASSERT_EQ(10U, value.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_path_step_set_x_lock_failure_preserves_state)
{
    game_path_step value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.set_coordinates(8U, 9U, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.set_x(1U);
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(8U, value.get_x());
    FT_ASSERT_EQ(9U, value.get_y());
    FT_ASSERT_EQ(10U, value.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_path_step_set_y_lock_failure_preserves_state)
{
    game_path_step value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.set_coordinates(8U, 9U, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.set_y(1U);
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(8U, value.get_x());
    FT_ASSERT_EQ(9U, value.get_y());
    FT_ASSERT_EQ(10U, value.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_path_step_set_z_lock_failure_preserves_state)
{
    game_path_step value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.set_coordinates(8U, 9U, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.set_z(1U);
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(8U, value.get_x());
    FT_ASSERT_EQ(9U, value.get_y());
    FT_ASSERT_EQ(10U, value.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_path_step_set_coordinates_lock_failure_preserves_state)
{
    game_path_step value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.set_coordinates(8U, 9U, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.set_coordinates(1U, 1U, 1U);
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(8U, value.get_x());
    FT_ASSERT_EQ(9U, value.get_y());
    FT_ASSERT_EQ(10U, value.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_map3d_get_lock_failure_preserves_state)
{
    game_map3d value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(1U, 1U, 1U, 7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.get(0U, 0U, 0U);
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(1U, value.get_width());
    FT_ASSERT_EQ(1U, value.get_height());
    FT_ASSERT_EQ(1U, value.get_depth());
    FT_ASSERT_EQ(7, value.get(0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_map3d_get_width_lock_failure_preserves_state)
{
    game_map3d value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(1U, 1U, 1U, 7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.get_width();
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(1U, value.get_width());
    FT_ASSERT_EQ(1U, value.get_height());
    FT_ASSERT_EQ(1U, value.get_depth());
    FT_ASSERT_EQ(7, value.get(0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_map3d_get_height_lock_failure_preserves_state)
{
    game_map3d value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(1U, 1U, 1U, 7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.get_height();
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(1U, value.get_width());
    FT_ASSERT_EQ(1U, value.get_height());
    FT_ASSERT_EQ(1U, value.get_depth());
    FT_ASSERT_EQ(7, value.get(0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_map3d_get_depth_lock_failure_preserves_state)
{
    game_map3d value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(1U, 1U, 1U, 7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.get_depth();
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(1U, value.get_width());
    FT_ASSERT_EQ(1U, value.get_height());
    FT_ASSERT_EQ(1U, value.get_depth());
    FT_ASSERT_EQ(7, value.get(0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_map3d_is_obstacle_lock_failure_preserves_state)
{
    game_map3d value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(1U, 1U, 1U, 7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = value.is_obstacle(0U, 0U, 0U);
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(1U, value.get_width());
    FT_ASSERT_EQ(1U, value.get_height());
    FT_ASSERT_EQ(1U, value.get_depth());
    FT_ASSERT_EQ(7, value.get(0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_map3d_resize_lock_failure_preserves_state)
{
    game_map3d value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(1U, 1U, 1U, 7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    value.resize(2U, 2U, 2U, 3);
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(1U, value.get_width());
    FT_ASSERT_EQ(1U, value.get_height());
    FT_ASSERT_EQ(1U, value.get_depth());
    FT_ASSERT_EQ(7, value.get(0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_map3d_set_lock_failure_preserves_state)
{
    game_map3d value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(1U, 1U, 1U, 7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    value.set(0U, 0U, 0U, 8);
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(1U, value.get_width());
    FT_ASSERT_EQ(1U, value.get_height());
    FT_ASSERT_EQ(1U, value.get_depth());
    FT_ASSERT_EQ(7, value.get(0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_map3d_toggle_obstacle_lock_failure_preserves_state)
{
    game_map3d value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(1U, 1U, 1U, 7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    value.toggle_obstacle(0U, 0U, 0U);
    const int32_t error = value.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(1U, value.get_width());
    FT_ASSERT_EQ(1U, value.get_height());
    FT_ASSERT_EQ(1U, value.get_depth());
    FT_ASSERT_EQ(7, value.get(0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    return (1);
}

FT_TEST(test_game_map3d_mutex_denied_and_retried)
{
    game_map3d value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = value.enable_thread_safety();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(status, value.get_error());
    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT(value._mutex == nullptr);
    return (1);
}

FT_TEST(test_game_pathfinding_mutex_denied_and_retried)
{
    game_pathfinding value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = value.enable_thread_safety();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(status, value.get_error());
    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT(value._mutex == nullptr);
    return (1);
}

FT_TEST(test_game_path_step_mutex_denied_and_retried)
{
    game_path_step value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = value.enable_thread_safety();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(status, value.get_error());
    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT(value._mutex == nullptr);
    return (1);
}

FT_TEST(test_game_map3d_initialization_denied_recovers_and_rejects_duplicate_dimensions)
{
    game_map3d grid;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = grid.initialize(2U, 2U, 2U, 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(result, grid.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, grid.get_lifecycle_state());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)grid.get_width();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, grid.initialize(SIZE_MAX, 2U, 1U, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(1U, 1U, 1U, 7));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)grid.initialize(2U, 2U, 2U, 0);
        return ;
    }));
    FT_ASSERT_EQ(7, grid.get(0U, 0U, 0U));
    return (1);
}

FT_TEST(test_game_path_step_copy_fresh_self_and_duplicate_setup_abort)
{
    game_path_step step;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)step.initialize(step);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, step.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)step.initialize();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, step.initialize(step));
    return (1);
}

FT_TEST(test_game_pathfinding_graph_lock_failure_and_retry)
{
    game_pathfinding finder;
    ft_graph<int32_t> graph;
    ft_vector<ft_size_t> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, graph.initialize());
    FT_ASSERT_EQ(0U, graph.add_vertex(2));
    FT_ASSERT_EQ(1U, graph.add_vertex(3));
    graph.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.dijkstra_graph(graph, 0U, 1U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, graph.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = finder.dijkstra_graph(graph, 0U, 1U, path);
    const int32_t error = finder.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(result, error);
    FT_ASSERT_EQ(2U, path.size());
    FT_ASSERT_EQ(0U, path[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.dijkstra_graph(graph, 0U, 1U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.get_error());
    FT_ASSERT_EQ(2U, path.size());
    FT_ASSERT_EQ(1U, path[1]);
    return (1);
}

FT_TEST(test_game_pathfinding_astar_lock_failure_and_retry)
{
    game_pathfinding finder;
    game_map3d grid;
    ft_vector<game_path_step> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(3U, 1U, 1U, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.astar_grid(grid, 1U, 0U, 0U, 2U, 0U, 0U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = finder.astar_grid(grid, 1U, 0U, 0U, 2U, 0U, 0U, path);
    const int32_t error = finder.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(result, error);
    FT_ASSERT_EQ(2U, path.size());
    FT_ASSERT_EQ(1U, path[0].get_x());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.astar_grid(grid, 1U, 0U, 0U, 2U, 0U, 0U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.get_error());
    FT_ASSERT_EQ(2U, path.size());
    FT_ASSERT_EQ(2U, path[1].get_x());
    return (1);
}

FT_TEST(test_game_pathfinding_cached_lock_failure_and_retry)
{
    game_pathfinding finder;
    game_map3d grid;
    ft_vector<game_path_step> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(3U, 1U, 1U, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.recalculate_path(grid, 1U, 0U, 0U, 2U, 0U, 0U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = finder.recalculate_path(grid, 1U, 0U, 0U, 2U, 0U, 0U, path);
    const int32_t error = finder.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(result, error);
    FT_ASSERT_EQ(2U, path.size());
    FT_ASSERT_EQ(1U, path[0].get_x());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.recalculate_path(grid, 1U, 0U, 0U, 2U, 0U, 0U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.get_error());
    FT_ASSERT_EQ(2U, path.size());
    FT_ASSERT_EQ(2U, path[1].get_x());
    return (1);
}

FT_TEST(test_game_pathfinding_uncached_lock_failure_and_retry)
{
    game_pathfinding finder;
    game_map3d grid;
    ft_vector<game_path_step> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(3U, 1U, 1U, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.astar_grid(grid, 1U, 0U, 0U, 2U, 0U, 0U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = finder.recalculate_path(grid, 1U, 0U, 0U, 2U, 0U, 0U, path);
    const int32_t error = finder.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(result, error);
    FT_ASSERT_EQ(2U, path.size());
    FT_ASSERT_EQ(1U, path[0].get_x());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.recalculate_path(grid, 1U, 0U, 0U, 2U, 0U, 0U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.get_error());
    FT_ASSERT_EQ(2U, path.size());
    FT_ASSERT_EQ(2U, path[1].get_x());
    return (1);
}

FT_TEST(test_game_pathfinding_dijkstra_lock_failure_and_retry)
{
    game_pathfinding finder;
    ft_graph<int32_t> graph;
    ft_vector<ft_size_t> path;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, graph.initialize());
    FT_ASSERT_EQ(0U, graph.add_vertex(2));
    FT_ASSERT_EQ(1U, graph.add_vertex(3));
    graph.add_edge(0U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.dijkstra_graph(graph, 0U, 1U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.enable_thread_safety());
    path_lock_error(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = finder.dijkstra_graph(graph, 0U, 1U, path);
    const int32_t error = finder.get_error();
    path_lock_error(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(result, error);
    FT_ASSERT_EQ(2U, path.size());
    FT_ASSERT_EQ(0U, path[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.dijkstra_graph(graph, 0U, 1U, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.get_error());
    FT_ASSERT_EQ(2U, path.size());
    FT_ASSERT_EQ(1U, path[1]);
    return (1);
}
