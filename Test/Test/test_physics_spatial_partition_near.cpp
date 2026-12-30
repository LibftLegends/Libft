#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/SpatialPartition/spatial_partition.hpp"
#include <limits>

FT_TEST(test_physics_spatial_partition_near_point)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_near(tree, {}, 0.0, indices, 4U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(1U, indices[0]);
    FT_ASSERT_EQ(2U, indices[1]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_near_edge)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_near(tree, {}, 2.0, indices, 4U, count));
    FT_ASSERT_EQ(3U, count);
    return (1);
}

FT_TEST(test_physics_spatial_partition_near_corner)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_near(tree, {0, 4, 5}, 5.0, indices, 4U, count));
    FT_ASSERT_EQ(2U, count);
    return (1);
}

FT_TEST(test_physics_spatial_partition_near_sphere)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_near(tree, {0, 4, 5}, 4.9, indices, 4U, count));
    FT_ASSERT_EQ(0U, count);
    return (1);
}

FT_TEST(test_physics_spatial_partition_near_negative_radius)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_near(tree, {}, -0.1, indices, 4U, count));
    FT_ASSERT_EQ(66U, count);
    return (1);
}

FT_TEST(test_physics_spatial_partition_near_bad_point)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_near(tree, {0, std::numeric_limits<double>::quiet_NaN(), 0}, 0.0, indices, 4U, count));
    FT_ASSERT_EQ(66U, count);
    return (1);
}

FT_TEST(test_physics_spatial_partition_near_bad_radius)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_near(tree, {}, std::numeric_limits<double>::infinity(), indices, 4U, count));
    FT_ASSERT_EQ(66U, count);
    return (1);
}

FT_TEST(test_physics_spatial_partition_near_capacity)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_FULL, physics_partition_near(tree, {}, 0.0, indices, 1U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(99U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_near_measure)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_FULL, physics_partition_near(tree, {}, 0.0, nullptr, 0U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(99U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_near_null_output)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_near(tree, {}, 0.0, nullptr, 1U, count));
    FT_ASSERT_EQ(99U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_near_null_tree)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    tree.nodes = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_near(tree, {}, 0.0, indices, 4U, count));
    FT_ASSERT_EQ(99U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_near_excess)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    tree.count = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_partition_near(tree, {}, 0.0, indices, 4U, count));
    FT_ASSERT_EQ(99U, indices[0]);
    return (1);
}
