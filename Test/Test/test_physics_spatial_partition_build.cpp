#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/SpatialPartition/spatial_partition.hpp"
#include <limits>

FT_TEST(test_physics_spatial_partition_build_empty)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(nullptr, 0U, nullptr, 0U, tree));
    FT_ASSERT_EQ(0U, tree.count);
    FT_ASSERT(tree.nodes == nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[0], indices, 4U, count));
    FT_ASSERT_EQ(0U, count);
    FT_ASSERT_EQ(99U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_build_retry)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    bodies[0].center.x = 100;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(1U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_build_snapshot)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    bodies[0].center.x = 100;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(0U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_build_zero)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    bodies[0].center.x = 99;
    bodies[3].half_extent.x = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(0U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_build_negative)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    bodies[0].center.x = 99;
    bodies[3].half_extent.z = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(0U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_build_nan)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    bodies[0].center.x = 99;
    bodies[3].center.z = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(0U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_build_infinity)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    bodies[0].center.x = 99;
    bodies[3].half_extent.y = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(0U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_build_rounding)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    bodies[0].center.x = 99;
    bodies[3].center.x = 1e100;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(0U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_build_overflow)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    bodies[0].center.x = 99;
    bodies[3].center.x = std::numeric_limits<double>::max();
    bodies[3].half_extent.x = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(0U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_build_missing)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_build(nullptr, 4U, nodes, 4U, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(0U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_build_storage)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_partition_build(bodies, 4U, nullptr, 4U, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(0U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_build_short)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_FULL, physics_partition_build(bodies, 4U, nodes, 3U, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(0U, indices[0]);
    return (1);
}

FT_TEST(test_physics_spatial_partition_build_oversize)
{
    ft_physics_body bodies[4] = {{{3, 0, 0}, {1, 1, 1}}, {{0, 0, 0}, {1, 1, 1}},
        {{1, 0, 0}, {1, 1, 1}}, {{-6, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[4] = {};
    ft_spatial_partition tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(bodies, 4U, nodes, 4U, tree));
    ft_size_t indices[4] = {99U};
    ft_size_t count = 66U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_partition_build(bodies, SIZE_MAX, nodes, 4U, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_query(tree, bodies[2], indices, 4U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(0U, indices[0]);
    return (1);
}
