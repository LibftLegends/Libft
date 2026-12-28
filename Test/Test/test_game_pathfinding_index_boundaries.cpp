#include "../test_internal.hpp"
#include "../../Modules/AI/Pathfinding/pathfinding.hpp"
#include "../../Modules/AI/Pathfinding/map3d.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"

static int32_t check_corridor(ft_size_t length)
{
    game_map3d grid;
    game_pathfinding finder;
    ft_vector<game_path_step> path;
    ft_size_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(length, 1U, 1U, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.astar_grid(grid, length - 1U, 0U, 0U,
        0U, 0U, 0U, path));
    FT_ASSERT_EQ(length, path.size());
    while (index < length)
    {
        FT_ASSERT_EQ(length - index - 1U, path[index].get_x());
        FT_ASSERT_EQ(0U, path[index].get_y());
        FT_ASSERT_EQ(0U, path[index].get_z());
        index++;
    }
    grid.set(length / 2U, 0U, 0U, 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.get_error());
    FT_ASSERT_EQ(FT_ERR_GAME_INVALID_MOVE, finder.astar_grid(grid, 0U, 0U, 0U,
        length - 1U, 0U, 0U, path));
    FT_ASSERT_EQ(0U, path.size());
    grid.set(length / 2U, 0U, 0U, 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.astar_grid(grid, 0U, 0U, 0U,
        length - 1U, 0U, 0U, path));
    FT_ASSERT_EQ(length, path.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.destroy());
    return (1);
}

FT_TEST(test_game_pathfinding_corridor_below_local_index_limit)
{
    return (check_corridor(63U));
}

FT_TEST(test_game_pathfinding_corridor_uses_last_local_index)
{
    return (check_corridor(64U));
}

FT_TEST(test_game_pathfinding_corridor_above_local_index_limit)
{
    return (check_corridor(65U));
}

FT_TEST(test_game_pathfinding_local_and_sparse_indices_match_on_layered_grids)
{
    game_map3d local;
    game_map3d padded;
    game_pathfinding finder;
    ft_vector<game_path_step> first;
    ft_vector<game_path_step> second;
    ft_size_t layout = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, local.initialize(4U, 4U, 4U, 0));
    // The blocked fifth layer changes the index strategy without changing routes.
    FT_ASSERT_EQ(FT_ERR_SUCCESS, padded.initialize(4U, 4U, 5U, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    while (layout < 32U)
    {
        ft_size_t cell = 0U;
        while (cell < 64U)
        {
            int32_t blocked = 0;
            if (cell != 0U && cell != 63U && (cell * 7U + layout) % 17U < layout % 10U)
                blocked = 1;
            local.set(cell % 4U, cell / 4U % 4U, cell / 16U, blocked);
            FT_ASSERT_EQ(FT_ERR_SUCCESS, local.get_error());
            padded.set(cell % 4U, cell / 4U % 4U, cell / 16U, blocked);
            FT_ASSERT_EQ(FT_ERR_SUCCESS, padded.get_error());
            cell++;
        }
        const int32_t expected = finder.astar_grid(padded, 0U, 0U, 0U, 3U, 3U, 3U, second);
        FT_ASSERT(expected == FT_ERR_SUCCESS || expected == FT_ERR_GAME_INVALID_MOVE);
        FT_ASSERT_EQ(expected, finder.astar_grid(local, 0U, 0U, 0U, 3U, 3U, 3U, first));
        FT_ASSERT_EQ(second.size(), first.size());
        cell = 0U;
        while (cell < first.size())
        {
            FT_ASSERT_EQ(second[cell].get_x(), first[cell].get_x());
            FT_ASSERT_EQ(second[cell].get_y(), first[cell].get_y());
            FT_ASSERT_EQ(second[cell].get_z(), first[cell].get_z());
            cell++;
        }
        layout++;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, padded.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, local.destroy());
    return (1);
}
