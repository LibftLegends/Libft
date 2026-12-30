#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/SpatialPartition/spatial_partition.hpp"
#include <limits>
#include "../../Modules/Memory/CMA/CMA.hpp"

FT_TEST(test_physics_spatial_partition_pairs_all)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_spatial_pair pairs[6] = {{99U, 99U}};
    ft_size_t count = 77U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_pairs(tree, pairs, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT(pairs[0].first == 0U && pairs[0].second == 2U);
    FT_ASSERT(pairs[1].first == 1U && pairs[1].second == 2U);
    return (1);
}

FT_TEST(test_physics_spatial_partition_pairs_duplicates)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_spatial_pair pairs[6] = {{99U, 99U}};
    ft_size_t count = 77U;
    bodies[3] = bodies[2];
    bodies[1] = bodies[2];
    bodies[0] = bodies[2];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_pairs(tree, pairs, 6U, count));
    FT_ASSERT_EQ(6U, count);
    FT_ASSERT(pairs[5].first == 2U && pairs[5].second == 3U);
    return (1);
}

FT_TEST(test_physics_spatial_partition_pairs_single)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_spatial_pair pairs[6] = {{99U, 99U}};
    ft_size_t count = 77U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 1U, nodes, 4U, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_pairs(tree, pairs, 6U, count));
    FT_ASSERT_EQ(0U, count);
    return (1);
}

FT_TEST(test_physics_spatial_partition_pairs_limit)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_spatial_pair pairs[6] = {{99U, 99U}};
    ft_size_t count = 77U;
    cma_set_alloc_limit(1U);
    const int32_t status = physics_partition_build(bodies, 4U, nodes, 4U, tree);
    const int32_t result = physics_partition_pairs(tree, pairs, 6U, count);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(2U, count);
    return (1);
}

FT_TEST(test_physics_spatial_partition_pairs_capacity)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_spatial_pair pairs[6] = {{99U, 99U}};
    ft_size_t count = 77U;
    FT_ASSERT_EQ(FT_ERR_FULL, physics_partition_pairs(tree, pairs, 1U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(99U, pairs[0].first);
    return (1);
}

FT_TEST(test_physics_spatial_partition_pairs_measure)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_spatial_pair pairs[6] = {{99U, 99U}};
    ft_size_t count = 77U;
    FT_ASSERT_EQ(FT_ERR_FULL, physics_partition_pairs(tree, nullptr, 0U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(99U, pairs[0].first);
    return (1);
}

FT_TEST(test_physics_spatial_partition_pairs_null_output)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_spatial_pair pairs[6] = {{99U, 99U}};
    ft_size_t count = 77U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_pairs(tree, nullptr, 1U, count));
    FT_ASSERT_EQ(99U, pairs[0].first);
    return (1);
}

FT_TEST(test_physics_spatial_partition_pairs_null_tree)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_spatial_pair pairs[6] = {{99U, 99U}};
    ft_size_t count = 77U;
    tree.nodes = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_pairs(tree, pairs, 6U, count));
    FT_ASSERT_EQ(99U, pairs[0].first);
    return (1);
}

FT_TEST(test_physics_spatial_partition_pairs_excess)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_spatial_pair pairs[6] = {{99U, 99U}};
    ft_size_t count = 77U;
    tree.count = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_partition_pairs(tree, pairs, 6U, count));
    FT_ASSERT_EQ(99U, pairs[0].first);
    return (1);
}
