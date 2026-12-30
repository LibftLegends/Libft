#include "test_physics_helpers.hpp"
#include <limits>
#include "../../Modules/Physics/Raycast/raycast.hpp"

FT_TEST(test_physics_raycast_visibility_clear)
{
    geometry_aabb3 boxes[2];
    ft_bool visible = FT_TRUE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_visible({0, 3, 3}, {1, 3, 3}, boxes, 1U, visible));
    FT_ASSERT(visible);
    return (1);
}

FT_TEST(test_physics_raycast_visibility_blocked)
{
    geometry_aabb3 boxes[2];
    ft_bool visible = FT_TRUE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_visible({0, 3, 3}, {7, 3, 3}, boxes, 1U, visible));
    FT_ASSERT(!visible);
    return (1);
}

FT_TEST(test_physics_raycast_visibility_reverse)
{
    geometry_aabb3 boxes[2];
    ft_bool visible = FT_TRUE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_visible({7, 3, 3}, {0, 3, 3}, boxes, 1U, visible));
    FT_ASSERT(!visible);
    return (1);
}

FT_TEST(test_physics_raycast_visibility_endpoint)
{
    geometry_aabb3 boxes[2];
    ft_bool visible = FT_TRUE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_visible({0, 3, 3}, {2, 3, 3}, boxes, 1U, visible));
    FT_ASSERT(!visible);
    return (1);
}

FT_TEST(test_physics_raycast_visibility_same)
{
    geometry_aabb3 boxes[2];
    ft_bool visible = FT_TRUE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_visible({0, 3, 3}, {0, 3, 3}, boxes, 1U, visible));
    FT_ASSERT(visible);
    return (1);
}

FT_TEST(test_physics_raycast_visibility_same_inside)
{
    geometry_aabb3 boxes[2];
    ft_bool visible = FT_TRUE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_visible({3, 3, 3}, {3, 3, 3}, boxes, 1U, visible));
    FT_ASSERT(!visible);
    return (1);
}

FT_TEST(test_physics_raycast_visibility_edge)
{
    geometry_aabb3 boxes[2];
    ft_bool visible = FT_TRUE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_visible({0, 4, 4}, {8, 4, 4}, boxes, 1U, visible));
    FT_ASSERT(!visible);
    return (1);
}

FT_TEST(test_physics_raycast_visibility_origin)
{
    geometry_aabb3 boxes[2];
    ft_bool visible = FT_TRUE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_visible({4, 3, 3}, {5, 3, 3}, boxes, 1U, visible));
    FT_ASSERT(!visible);
    return (1);
}

FT_TEST(test_physics_raycast_visibility_overflow)
{
    geometry_aabb3 boxes[2];
    ft_bool visible = FT_TRUE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_visible({-std::numeric_limits<double>::max(), 0, 0}, {std::numeric_limits<double>::max(), 0, 0}, boxes, 1U, visible));
    FT_ASSERT(visible);
    return (1);
}

FT_TEST(test_physics_raycast_visibility_invalid)
{
    geometry_aabb3 boxes[2];
    ft_bool visible = FT_TRUE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_visible({0, 3, 3}, {0, 0, std::numeric_limits<double>::quiet_NaN()}, boxes, 1U, visible));
    FT_ASSERT(visible);
    return (1);
}
