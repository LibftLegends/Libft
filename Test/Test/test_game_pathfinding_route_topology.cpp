#include "../test_internal.hpp"
#include "../../Modules/Game/game_pathfinding.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

// Compare all ordered pairs against Floyd-Warshall on a ring with three
// shortcuts. Reuse the output so an unreachable query must clear old steps.
static int32_t check_route_topology(uint32_t edges, uint32_t loops)
{
    const uint32_t from[] = {0U, 1U, 2U, 3U, 0U, 1U, 3U};
    const uint32_t to[] = {1U, 2U, 3U, 0U, 2U, 3U, 1U};
    uint32_t distance[4][4];
    ft_graph<int32_t> graph;
    game_pathfinding finder;
    ft_vector<ft_size_t> path;
    uint32_t row = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, graph.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finder.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    while (row < 4U)
    {
        FT_ASSERT_EQ(row, graph.add_vertex(0));
        uint32_t column = 0U;
        while (column < 4U)
        {
            distance[row][column] = 9U;
            ++column;
        }
        distance[row][row] = 0U;
        if ((loops & (1U << row)) != 0U)
            graph.add_edge(row, row);
        ++row;
    }
    uint32_t edge = 0U;
    while (edge < 7U)
    {
        if ((edges & (1U << edge)) != 0U)
        {
            graph.add_edge(from[edge], to[edge]);
            distance[from[edge]][to[edge]] = 1U;
        }
        ++edge;
    }
    uint32_t via = 0U;
    while (via < 4U)
    {
        row = 0U;
        while (row < 4U)
        {
            uint32_t column = 0U;
            while (column < 4U)
            {
                const uint32_t candidate = distance[row][via] + distance[via][column];
                if (candidate < distance[row][column])
                    distance[row][column] = candidate;
                ++column;
            }
            ++row;
        }
        ++via;
    }
    row = 0U;
    while (row < 4U)
    {
        uint32_t goal = 0U;
        while (goal < 4U)
        {
            const int32_t result = finder.dijkstra_graph(graph, row, goal, path);
            if (distance[row][goal] == 9U)
            {
                FT_ASSERT_EQ(FT_ERR_GAME_INVALID_MOVE, result);
                FT_ASSERT_EQ(0U, path.size());
            }
            else
            {
                FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
                FT_ASSERT_EQ(1U + distance[row][goal], path.size());
                FT_ASSERT_EQ(row, path[0]);
                FT_ASSERT_EQ(goal, path[path.size() - 1U]);
                ft_size_t step = 1U;
                while (step < path.size())
                {
                    FT_ASSERT(path[step] < 4U);
                    FT_ASSERT_EQ(1U, distance[path[step - 1U]][path[step]]);
                    ++step;
                }
            }
            ++goal;
        }
        ++row;
    }
    return (1);
}

FT_TEST(test_game_pathfinding_route_topology_0_loops_0)
{
    return (check_route_topology(0U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_1_loops_0)
{
    return (check_route_topology(1U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_2_loops_0)
{
    return (check_route_topology(2U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_3_loops_0)
{
    return (check_route_topology(3U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_4_loops_0)
{
    return (check_route_topology(4U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_5_loops_0)
{
    return (check_route_topology(5U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_6_loops_0)
{
    return (check_route_topology(6U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_7_loops_0)
{
    return (check_route_topology(7U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_8_loops_0)
{
    return (check_route_topology(8U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_9_loops_0)
{
    return (check_route_topology(9U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_10_loops_0)
{
    return (check_route_topology(10U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_11_loops_0)
{
    return (check_route_topology(11U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_12_loops_0)
{
    return (check_route_topology(12U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_13_loops_0)
{
    return (check_route_topology(13U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_14_loops_0)
{
    return (check_route_topology(14U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_15_loops_0)
{
    return (check_route_topology(15U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_16_loops_0)
{
    return (check_route_topology(16U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_17_loops_0)
{
    return (check_route_topology(17U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_18_loops_0)
{
    return (check_route_topology(18U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_19_loops_0)
{
    return (check_route_topology(19U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_20_loops_0)
{
    return (check_route_topology(20U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_21_loops_0)
{
    return (check_route_topology(21U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_22_loops_0)
{
    return (check_route_topology(22U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_23_loops_0)
{
    return (check_route_topology(23U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_24_loops_0)
{
    return (check_route_topology(24U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_25_loops_0)
{
    return (check_route_topology(25U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_26_loops_0)
{
    return (check_route_topology(26U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_27_loops_0)
{
    return (check_route_topology(27U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_28_loops_0)
{
    return (check_route_topology(28U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_29_loops_0)
{
    return (check_route_topology(29U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_30_loops_0)
{
    return (check_route_topology(30U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_31_loops_0)
{
    return (check_route_topology(31U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_32_loops_0)
{
    return (check_route_topology(32U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_33_loops_0)
{
    return (check_route_topology(33U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_34_loops_0)
{
    return (check_route_topology(34U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_35_loops_0)
{
    return (check_route_topology(35U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_36_loops_0)
{
    return (check_route_topology(36U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_37_loops_0)
{
    return (check_route_topology(37U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_38_loops_0)
{
    return (check_route_topology(38U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_39_loops_0)
{
    return (check_route_topology(39U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_40_loops_0)
{
    return (check_route_topology(40U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_41_loops_0)
{
    return (check_route_topology(41U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_42_loops_0)
{
    return (check_route_topology(42U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_43_loops_0)
{
    return (check_route_topology(43U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_44_loops_0)
{
    return (check_route_topology(44U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_45_loops_0)
{
    return (check_route_topology(45U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_46_loops_0)
{
    return (check_route_topology(46U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_47_loops_0)
{
    return (check_route_topology(47U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_48_loops_0)
{
    return (check_route_topology(48U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_49_loops_0)
{
    return (check_route_topology(49U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_50_loops_0)
{
    return (check_route_topology(50U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_51_loops_0)
{
    return (check_route_topology(51U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_52_loops_0)
{
    return (check_route_topology(52U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_53_loops_0)
{
    return (check_route_topology(53U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_54_loops_0)
{
    return (check_route_topology(54U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_55_loops_0)
{
    return (check_route_topology(55U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_56_loops_0)
{
    return (check_route_topology(56U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_57_loops_0)
{
    return (check_route_topology(57U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_58_loops_0)
{
    return (check_route_topology(58U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_59_loops_0)
{
    return (check_route_topology(59U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_60_loops_0)
{
    return (check_route_topology(60U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_61_loops_0)
{
    return (check_route_topology(61U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_62_loops_0)
{
    return (check_route_topology(62U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_63_loops_0)
{
    return (check_route_topology(63U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_64_loops_0)
{
    return (check_route_topology(64U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_65_loops_0)
{
    return (check_route_topology(65U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_66_loops_0)
{
    return (check_route_topology(66U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_67_loops_0)
{
    return (check_route_topology(67U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_68_loops_0)
{
    return (check_route_topology(68U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_69_loops_0)
{
    return (check_route_topology(69U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_70_loops_0)
{
    return (check_route_topology(70U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_71_loops_0)
{
    return (check_route_topology(71U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_72_loops_0)
{
    return (check_route_topology(72U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_73_loops_0)
{
    return (check_route_topology(73U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_74_loops_0)
{
    return (check_route_topology(74U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_75_loops_0)
{
    return (check_route_topology(75U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_76_loops_0)
{
    return (check_route_topology(76U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_77_loops_0)
{
    return (check_route_topology(77U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_78_loops_0)
{
    return (check_route_topology(78U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_79_loops_0)
{
    return (check_route_topology(79U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_80_loops_0)
{
    return (check_route_topology(80U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_81_loops_0)
{
    return (check_route_topology(81U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_82_loops_0)
{
    return (check_route_topology(82U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_83_loops_0)
{
    return (check_route_topology(83U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_84_loops_0)
{
    return (check_route_topology(84U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_85_loops_0)
{
    return (check_route_topology(85U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_86_loops_0)
{
    return (check_route_topology(86U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_87_loops_0)
{
    return (check_route_topology(87U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_88_loops_0)
{
    return (check_route_topology(88U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_89_loops_0)
{
    return (check_route_topology(89U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_90_loops_0)
{
    return (check_route_topology(90U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_91_loops_0)
{
    return (check_route_topology(91U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_92_loops_0)
{
    return (check_route_topology(92U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_93_loops_0)
{
    return (check_route_topology(93U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_94_loops_0)
{
    return (check_route_topology(94U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_95_loops_0)
{
    return (check_route_topology(95U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_96_loops_0)
{
    return (check_route_topology(96U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_97_loops_0)
{
    return (check_route_topology(97U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_98_loops_0)
{
    return (check_route_topology(98U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_99_loops_0)
{
    return (check_route_topology(99U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_100_loops_0)
{
    return (check_route_topology(100U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_101_loops_0)
{
    return (check_route_topology(101U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_102_loops_0)
{
    return (check_route_topology(102U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_103_loops_0)
{
    return (check_route_topology(103U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_104_loops_0)
{
    return (check_route_topology(104U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_105_loops_0)
{
    return (check_route_topology(105U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_106_loops_0)
{
    return (check_route_topology(106U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_107_loops_0)
{
    return (check_route_topology(107U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_108_loops_0)
{
    return (check_route_topology(108U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_109_loops_0)
{
    return (check_route_topology(109U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_110_loops_0)
{
    return (check_route_topology(110U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_111_loops_0)
{
    return (check_route_topology(111U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_112_loops_0)
{
    return (check_route_topology(112U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_113_loops_0)
{
    return (check_route_topology(113U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_114_loops_0)
{
    return (check_route_topology(114U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_115_loops_0)
{
    return (check_route_topology(115U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_116_loops_0)
{
    return (check_route_topology(116U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_117_loops_0)
{
    return (check_route_topology(117U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_118_loops_0)
{
    return (check_route_topology(118U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_119_loops_0)
{
    return (check_route_topology(119U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_120_loops_0)
{
    return (check_route_topology(120U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_121_loops_0)
{
    return (check_route_topology(121U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_122_loops_0)
{
    return (check_route_topology(122U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_123_loops_0)
{
    return (check_route_topology(123U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_124_loops_0)
{
    return (check_route_topology(124U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_125_loops_0)
{
    return (check_route_topology(125U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_126_loops_0)
{
    return (check_route_topology(126U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_0)
{
    return (check_route_topology(127U, 0U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_1)
{
    return (check_route_topology(127U, 1U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_2)
{
    return (check_route_topology(127U, 2U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_3)
{
    return (check_route_topology(127U, 3U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_4)
{
    return (check_route_topology(127U, 4U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_5)
{
    return (check_route_topology(127U, 5U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_6)
{
    return (check_route_topology(127U, 6U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_7)
{
    return (check_route_topology(127U, 7U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_8)
{
    return (check_route_topology(127U, 8U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_9)
{
    return (check_route_topology(127U, 9U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_10)
{
    return (check_route_topology(127U, 10U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_11)
{
    return (check_route_topology(127U, 11U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_12)
{
    return (check_route_topology(127U, 12U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_13)
{
    return (check_route_topology(127U, 13U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_14)
{
    return (check_route_topology(127U, 14U));
}

FT_TEST(test_game_pathfinding_route_topology_127_loops_15)
{
    return (check_route_topology(127U, 15U));
}
