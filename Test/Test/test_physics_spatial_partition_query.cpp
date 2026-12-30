#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/SpatialPartition/spatial_partition.hpp"
#include <limits>

FT_TEST(test_physics_spatial_partition_query_touch)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT(indices[0] == 0U && indices[1] == 1U && indices[2] == 2U);
    return (1);
}

FT_TEST(test_physics_spatial_partition_query_empty)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query({}, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(0U, count);
    FT_ASSERT_EQ(99U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_query_outside)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    bodies[2].center.y = 3;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(0U, count);
    return (1);
}

FT_TEST(test_physics_spatial_partition_query_negative)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[3], indices, 4U, count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(3U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_query_bad_shape)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    bodies[2].half_extent.y = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(66U, count);
    return (1);
}

FT_TEST(test_physics_spatial_partition_query_capacity)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_FULL, physics_partition_query(tree, bodies[2], indices, 1U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(99U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_query_measure)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_FULL, physics_partition_query(tree, bodies[2], nullptr, 0U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(99U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_query_null_output)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_query(tree, bodies[2], nullptr, 1U, count));
    FT_ASSERT_EQ(99U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_query_null_tree)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    tree.nodes = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(99U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_query_excess)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    tree.count = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(99U, indices[0]);
    return (1);
}
