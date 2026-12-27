#include "../test_internal.hpp"
#include "../../Modules/Game/game_pathfinding.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

// Flatten the grid in x, y, z order. The first and last cells stay open.
static ft_size_t route_gap(ft_size_t first, ft_size_t second)
{
    if (first < second)
        return (second - first);
    return (first - second);
}

static ft_size_t route_distance(ft_size_t first, ft_size_t second, ft_size_t side)
{
    const ft_size_t layer = side * side;

    return (route_gap(first % side, second % side)
        + route_gap((first / side) % side, (second / side) % side)
        + route_gap(first / layer, second / layer));
}

// A breadth-first search over pairs of cells avoids relying on the
// production neighbor ordering, priority queue or cache.
static ft_size_t shortest_route(ft_size_t side, ft_size_t total, uint32_t mask)
{
    ft_size_t queue[9] = {};
    ft_size_t length[9] = {};
    ft_size_t head = 0U;
    ft_size_t tail = 1U;

    length[0] = 1U;
    while (head < tail)
    {
        const ft_size_t cell = queue[head++];
        ft_size_t next = 1U;
        while (next < total)
        {
            if (length[next] == 0U && (mask & (1U << (next - 1U))) == 0U
                && route_distance(cell, next, side) == 1U)
            {
                length[next] = length[cell] + 1U;
                queue[tail++] = next;
            }
            ++next;
        }
    }
    return (length[total - 1U]);
}

static int32_t check_route_steps(const ft_vector<game_path_step> &path,
    int32_t result, ft_size_t side, ft_size_t total, uint32_t mask)
{
    const ft_size_t length = shortest_route(side, total, mask);
    ft_size_t index = 0U;
    ft_size_t previous = 0U;

    FT_ASSERT_EQ(length, path.size());
    if (length == 0U)
    {
        FT_ASSERT_EQ(FT_ERR_GAME_INVALID_MOVE, result);
        return (1);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    while (index < length)
    {
        const game_path_step &step = path[index];
        FT_ASSERT(step.get_x() < side);
        FT_ASSERT(step.get_y() < side);
        FT_ASSERT(step.get_z() < total / (side * side));
        const ft_size_t cell = step.get_x() + side * (step.get_y() + side * step.get_z());
        if (index == 0U)
            FT_ASSERT_EQ(0U, cell);
        else
            FT_ASSERT_EQ(1U, route_distance(previous, cell, side));
        if (cell != 0U)
            FT_ASSERT_EQ(0U, mask & (1U << (cell - 1U)));
        previous = cell;
        ++index;
    }
    FT_ASSERT_EQ(total - 1U, previous);
    return (1);
}

static int32_t check_route_edits(ft_size_t side, ft_size_t depth, uint32_t mask)
{
    game_map3d grid;
    game_pathfinding finder;
    ft_vector<game_path_step> path;
    const ft_size_t layer = side * side;
    const ft_size_t total = layer * depth;
    ft_size_t cell = 1U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, grid.initialize(side, side, depth, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    while (cell + 1U < total)
    {
        if ((mask & (1U << (cell - 1U))) != 0U)
            grid.set(cell % side, (cell / side) % side, cell / layer, 1);
        ++cell;
    }
    int32_t result = finder.astar_grid(grid, 0U, 0U, 0U,
        side - 1U, side - 1U, depth - 1U, path);
    FT_ASSERT_EQ(1, check_route_steps(path, result, side, total, mask));
    cell = 1U;
    while (cell + 1U < total)
    {
        result = finder.recalculate_path(grid, 0U, 0U, 0U,
            side - 1U, side - 1U, depth - 1U, path);
        FT_ASSERT_EQ(1, check_route_steps(path, result, side, total, mask));
        grid.toggle_obstacle(cell % side, (cell / side) % side, cell / layer, &finder);
        result = finder.recalculate_path(grid, 0U, 0U, 0U,
            side - 1U, side - 1U, depth - 1U, path);
        FT_ASSERT_EQ(1, check_route_steps(path, result, side, total,
            mask ^ (1U << (cell - 1U))));
        // Restore without notification. The next query must notice the revision.
        grid.toggle_obstacle(cell % side, (cell / side) % side, cell / layer);
        ++cell;
    }
    result = finder.recalculate_path(grid, 0U, 0U, 0U,
        side - 1U, side - 1U, depth - 1U, path);
    FT_ASSERT_EQ(1, check_route_steps(path, result, side, total, mask));
    return (1);
}

FT_TEST(test_game_pathfinding_route_edits_plane_0)
{
    return (check_route_edits(3U, 1U, 0U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_1)
{
    return (check_route_edits(3U, 1U, 1U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_2)
{
    return (check_route_edits(3U, 1U, 2U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_3)
{
    return (check_route_edits(3U, 1U, 3U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_4)
{
    return (check_route_edits(3U, 1U, 4U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_5)
{
    return (check_route_edits(3U, 1U, 5U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_6)
{
    return (check_route_edits(3U, 1U, 6U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_7)
{
    return (check_route_edits(3U, 1U, 7U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_8)
{
    return (check_route_edits(3U, 1U, 8U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_9)
{
    return (check_route_edits(3U, 1U, 9U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_10)
{
    return (check_route_edits(3U, 1U, 10U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_11)
{
    return (check_route_edits(3U, 1U, 11U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_12)
{
    return (check_route_edits(3U, 1U, 12U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_13)
{
    return (check_route_edits(3U, 1U, 13U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_14)
{
    return (check_route_edits(3U, 1U, 14U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_15)
{
    return (check_route_edits(3U, 1U, 15U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_16)
{
    return (check_route_edits(3U, 1U, 16U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_17)
{
    return (check_route_edits(3U, 1U, 17U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_18)
{
    return (check_route_edits(3U, 1U, 18U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_19)
{
    return (check_route_edits(3U, 1U, 19U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_20)
{
    return (check_route_edits(3U, 1U, 20U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_21)
{
    return (check_route_edits(3U, 1U, 21U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_22)
{
    return (check_route_edits(3U, 1U, 22U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_23)
{
    return (check_route_edits(3U, 1U, 23U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_24)
{
    return (check_route_edits(3U, 1U, 24U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_25)
{
    return (check_route_edits(3U, 1U, 25U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_26)
{
    return (check_route_edits(3U, 1U, 26U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_27)
{
    return (check_route_edits(3U, 1U, 27U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_28)
{
    return (check_route_edits(3U, 1U, 28U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_29)
{
    return (check_route_edits(3U, 1U, 29U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_30)
{
    return (check_route_edits(3U, 1U, 30U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_31)
{
    return (check_route_edits(3U, 1U, 31U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_32)
{
    return (check_route_edits(3U, 1U, 32U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_33)
{
    return (check_route_edits(3U, 1U, 33U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_34)
{
    return (check_route_edits(3U, 1U, 34U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_35)
{
    return (check_route_edits(3U, 1U, 35U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_36)
{
    return (check_route_edits(3U, 1U, 36U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_37)
{
    return (check_route_edits(3U, 1U, 37U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_38)
{
    return (check_route_edits(3U, 1U, 38U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_39)
{
    return (check_route_edits(3U, 1U, 39U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_40)
{
    return (check_route_edits(3U, 1U, 40U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_41)
{
    return (check_route_edits(3U, 1U, 41U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_42)
{
    return (check_route_edits(3U, 1U, 42U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_43)
{
    return (check_route_edits(3U, 1U, 43U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_44)
{
    return (check_route_edits(3U, 1U, 44U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_45)
{
    return (check_route_edits(3U, 1U, 45U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_46)
{
    return (check_route_edits(3U, 1U, 46U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_47)
{
    return (check_route_edits(3U, 1U, 47U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_48)
{
    return (check_route_edits(3U, 1U, 48U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_49)
{
    return (check_route_edits(3U, 1U, 49U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_50)
{
    return (check_route_edits(3U, 1U, 50U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_51)
{
    return (check_route_edits(3U, 1U, 51U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_52)
{
    return (check_route_edits(3U, 1U, 52U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_53)
{
    return (check_route_edits(3U, 1U, 53U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_54)
{
    return (check_route_edits(3U, 1U, 54U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_55)
{
    return (check_route_edits(3U, 1U, 55U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_56)
{
    return (check_route_edits(3U, 1U, 56U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_57)
{
    return (check_route_edits(3U, 1U, 57U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_58)
{
    return (check_route_edits(3U, 1U, 58U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_59)
{
    return (check_route_edits(3U, 1U, 59U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_60)
{
    return (check_route_edits(3U, 1U, 60U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_61)
{
    return (check_route_edits(3U, 1U, 61U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_62)
{
    return (check_route_edits(3U, 1U, 62U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_63)
{
    return (check_route_edits(3U, 1U, 63U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_64)
{
    return (check_route_edits(3U, 1U, 64U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_65)
{
    return (check_route_edits(3U, 1U, 65U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_66)
{
    return (check_route_edits(3U, 1U, 66U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_67)
{
    return (check_route_edits(3U, 1U, 67U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_68)
{
    return (check_route_edits(3U, 1U, 68U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_69)
{
    return (check_route_edits(3U, 1U, 69U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_70)
{
    return (check_route_edits(3U, 1U, 70U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_71)
{
    return (check_route_edits(3U, 1U, 71U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_72)
{
    return (check_route_edits(3U, 1U, 72U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_73)
{
    return (check_route_edits(3U, 1U, 73U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_74)
{
    return (check_route_edits(3U, 1U, 74U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_75)
{
    return (check_route_edits(3U, 1U, 75U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_76)
{
    return (check_route_edits(3U, 1U, 76U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_77)
{
    return (check_route_edits(3U, 1U, 77U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_78)
{
    return (check_route_edits(3U, 1U, 78U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_79)
{
    return (check_route_edits(3U, 1U, 79U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_80)
{
    return (check_route_edits(3U, 1U, 80U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_81)
{
    return (check_route_edits(3U, 1U, 81U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_82)
{
    return (check_route_edits(3U, 1U, 82U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_83)
{
    return (check_route_edits(3U, 1U, 83U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_84)
{
    return (check_route_edits(3U, 1U, 84U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_85)
{
    return (check_route_edits(3U, 1U, 85U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_86)
{
    return (check_route_edits(3U, 1U, 86U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_87)
{
    return (check_route_edits(3U, 1U, 87U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_88)
{
    return (check_route_edits(3U, 1U, 88U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_89)
{
    return (check_route_edits(3U, 1U, 89U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_90)
{
    return (check_route_edits(3U, 1U, 90U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_91)
{
    return (check_route_edits(3U, 1U, 91U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_92)
{
    return (check_route_edits(3U, 1U, 92U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_93)
{
    return (check_route_edits(3U, 1U, 93U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_94)
{
    return (check_route_edits(3U, 1U, 94U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_95)
{
    return (check_route_edits(3U, 1U, 95U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_96)
{
    return (check_route_edits(3U, 1U, 96U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_97)
{
    return (check_route_edits(3U, 1U, 97U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_98)
{
    return (check_route_edits(3U, 1U, 98U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_99)
{
    return (check_route_edits(3U, 1U, 99U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_100)
{
    return (check_route_edits(3U, 1U, 100U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_101)
{
    return (check_route_edits(3U, 1U, 101U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_102)
{
    return (check_route_edits(3U, 1U, 102U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_103)
{
    return (check_route_edits(3U, 1U, 103U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_104)
{
    return (check_route_edits(3U, 1U, 104U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_105)
{
    return (check_route_edits(3U, 1U, 105U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_106)
{
    return (check_route_edits(3U, 1U, 106U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_107)
{
    return (check_route_edits(3U, 1U, 107U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_108)
{
    return (check_route_edits(3U, 1U, 108U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_109)
{
    return (check_route_edits(3U, 1U, 109U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_110)
{
    return (check_route_edits(3U, 1U, 110U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_111)
{
    return (check_route_edits(3U, 1U, 111U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_112)
{
    return (check_route_edits(3U, 1U, 112U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_113)
{
    return (check_route_edits(3U, 1U, 113U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_114)
{
    return (check_route_edits(3U, 1U, 114U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_115)
{
    return (check_route_edits(3U, 1U, 115U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_116)
{
    return (check_route_edits(3U, 1U, 116U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_117)
{
    return (check_route_edits(3U, 1U, 117U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_118)
{
    return (check_route_edits(3U, 1U, 118U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_119)
{
    return (check_route_edits(3U, 1U, 119U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_120)
{
    return (check_route_edits(3U, 1U, 120U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_121)
{
    return (check_route_edits(3U, 1U, 121U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_122)
{
    return (check_route_edits(3U, 1U, 122U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_123)
{
    return (check_route_edits(3U, 1U, 123U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_124)
{
    return (check_route_edits(3U, 1U, 124U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_125)
{
    return (check_route_edits(3U, 1U, 125U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_126)
{
    return (check_route_edits(3U, 1U, 126U));
}

FT_TEST(test_game_pathfinding_route_edits_plane_127)
{
    return (check_route_edits(3U, 1U, 127U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_0)
{
    return (check_route_edits(2U, 2U, 0U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_1)
{
    return (check_route_edits(2U, 2U, 1U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_2)
{
    return (check_route_edits(2U, 2U, 2U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_3)
{
    return (check_route_edits(2U, 2U, 3U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_4)
{
    return (check_route_edits(2U, 2U, 4U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_5)
{
    return (check_route_edits(2U, 2U, 5U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_6)
{
    return (check_route_edits(2U, 2U, 6U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_7)
{
    return (check_route_edits(2U, 2U, 7U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_8)
{
    return (check_route_edits(2U, 2U, 8U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_9)
{
    return (check_route_edits(2U, 2U, 9U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_10)
{
    return (check_route_edits(2U, 2U, 10U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_11)
{
    return (check_route_edits(2U, 2U, 11U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_12)
{
    return (check_route_edits(2U, 2U, 12U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_13)
{
    return (check_route_edits(2U, 2U, 13U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_14)
{
    return (check_route_edits(2U, 2U, 14U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_15)
{
    return (check_route_edits(2U, 2U, 15U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_16)
{
    return (check_route_edits(2U, 2U, 16U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_17)
{
    return (check_route_edits(2U, 2U, 17U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_18)
{
    return (check_route_edits(2U, 2U, 18U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_19)
{
    return (check_route_edits(2U, 2U, 19U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_20)
{
    return (check_route_edits(2U, 2U, 20U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_21)
{
    return (check_route_edits(2U, 2U, 21U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_22)
{
    return (check_route_edits(2U, 2U, 22U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_23)
{
    return (check_route_edits(2U, 2U, 23U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_24)
{
    return (check_route_edits(2U, 2U, 24U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_25)
{
    return (check_route_edits(2U, 2U, 25U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_26)
{
    return (check_route_edits(2U, 2U, 26U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_27)
{
    return (check_route_edits(2U, 2U, 27U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_28)
{
    return (check_route_edits(2U, 2U, 28U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_29)
{
    return (check_route_edits(2U, 2U, 29U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_30)
{
    return (check_route_edits(2U, 2U, 30U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_31)
{
    return (check_route_edits(2U, 2U, 31U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_32)
{
    return (check_route_edits(2U, 2U, 32U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_33)
{
    return (check_route_edits(2U, 2U, 33U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_34)
{
    return (check_route_edits(2U, 2U, 34U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_35)
{
    return (check_route_edits(2U, 2U, 35U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_36)
{
    return (check_route_edits(2U, 2U, 36U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_37)
{
    return (check_route_edits(2U, 2U, 37U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_38)
{
    return (check_route_edits(2U, 2U, 38U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_39)
{
    return (check_route_edits(2U, 2U, 39U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_40)
{
    return (check_route_edits(2U, 2U, 40U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_41)
{
    return (check_route_edits(2U, 2U, 41U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_42)
{
    return (check_route_edits(2U, 2U, 42U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_43)
{
    return (check_route_edits(2U, 2U, 43U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_44)
{
    return (check_route_edits(2U, 2U, 44U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_45)
{
    return (check_route_edits(2U, 2U, 45U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_46)
{
    return (check_route_edits(2U, 2U, 46U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_47)
{
    return (check_route_edits(2U, 2U, 47U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_48)
{
    return (check_route_edits(2U, 2U, 48U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_49)
{
    return (check_route_edits(2U, 2U, 49U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_50)
{
    return (check_route_edits(2U, 2U, 50U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_51)
{
    return (check_route_edits(2U, 2U, 51U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_52)
{
    return (check_route_edits(2U, 2U, 52U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_53)
{
    return (check_route_edits(2U, 2U, 53U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_54)
{
    return (check_route_edits(2U, 2U, 54U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_55)
{
    return (check_route_edits(2U, 2U, 55U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_56)
{
    return (check_route_edits(2U, 2U, 56U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_57)
{
    return (check_route_edits(2U, 2U, 57U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_58)
{
    return (check_route_edits(2U, 2U, 58U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_59)
{
    return (check_route_edits(2U, 2U, 59U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_60)
{
    return (check_route_edits(2U, 2U, 60U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_61)
{
    return (check_route_edits(2U, 2U, 61U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_62)
{
    return (check_route_edits(2U, 2U, 62U));
}

FT_TEST(test_game_pathfinding_route_edits_cube_63)
{
    return (check_route_edits(2U, 2U, 63U));
}
