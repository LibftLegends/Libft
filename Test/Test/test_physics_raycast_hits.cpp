#include "test_physics_helpers.hpp"
#include <limits>
#include "../../Modules/Physics/Raycast/raycast.hpp"

FT_TEST(test_physics_raycast_x_forward)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({0, 3, 3}, {7, 0, 0}, 2.0, boxes, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(2.0, hit.point.x);
    FT_ASSERT_DOUBLE_EQ(-1.0, hit.normal.x);
    return (1);
}

FT_TEST(test_physics_raycast_x_reverse)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({6, 3, 3}, {-7, 0, 0}, 2.0, boxes, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(4.0, hit.point.x);
    FT_ASSERT_DOUBLE_EQ(1.0, hit.normal.x);
    return (1);
}

FT_TEST(test_physics_raycast_y_forward)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({3, 0, 3}, {0, 7, 0}, 2.0, boxes, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(2.0, hit.point.y);
    FT_ASSERT_DOUBLE_EQ(-1.0, hit.normal.y);
    return (1);
}

FT_TEST(test_physics_raycast_y_reverse)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({3, 6, 3}, {0, -7, 0}, 2.0, boxes, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(4.0, hit.point.y);
    FT_ASSERT_DOUBLE_EQ(1.0, hit.normal.y);
    return (1);
}

FT_TEST(test_physics_raycast_z_forward)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({3, 3, 0}, {0, 0, 7}, 2.0, boxes, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(2.0, hit.point.z);
    FT_ASSERT_DOUBLE_EQ(-1.0, hit.normal.z);
    return (1);
}

FT_TEST(test_physics_raycast_z_reverse)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({3, 3, 6}, {0, 0, -7}, 2.0, boxes, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(4.0, hit.point.z);
    FT_ASSERT_DOUBLE_EQ(1.0, hit.normal.z);
    return (1);
}

FT_TEST(test_physics_raycast_inside)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({3, 3, 3}, {1, 0, 0}, 0.0, boxes, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(0.0, hit.distance);
    FT_ASSERT_DOUBLE_EQ(0.0, hit.normal.x);
    return (1);
}

FT_TEST(test_physics_raycast_tangent)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({0, 4, 4}, {1, 0, 0}, 10.0, boxes, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    return (1);
}

FT_TEST(test_physics_raycast_corner)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({}, {1, 1, 1}, 10.0, boxes, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(-1.0, hit.normal.x);
    FT_ASSERT_DOUBLE_EQ(-1.0, hit.normal.y);
    FT_ASSERT_DOUBLE_EQ(-1.0, hit.normal.z);
    return (1);
}

FT_TEST(test_physics_raycast_short)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, physics_raycast({0, 3, 3}, {1, 0, 0}, 1.999, boxes, 1U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_behind)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, physics_raycast({0, 3, 3}, {-1, 0, 0}, 12.0, boxes, 1U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_parallel)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, physics_raycast({}, {1, 0, 0}, 10.0, boxes, 1U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_separate)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, physics_raycast({0, 1, 3}, {1, 2, 0}, 10.0, boxes, 1U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_huge)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({0, 3, 3}, {std::numeric_limits<double>::max(), 0, 0}, 10.0, boxes, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    return (1);
}

FT_TEST(test_physics_raycast_tiny)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({0, 3, 3}, {1e-300, 0, 0}, 10.0, boxes, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(2.0, hit.distance);
    return (1);
}

FT_TEST(test_physics_raycast_outward)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({4, 3, 3}, {1, 0, 0}, 0.0, boxes, 1U, hit));
    FT_ASSERT_DOUBLE_EQ(0.0, hit.distance);
    return (1);
}

FT_TEST(test_physics_raycast_nearest)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[1], {1, 2, 2}, {2, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({0, 3, 3}, {1, 0, 0}, 20.0, boxes, 2U, hit));
    FT_ASSERT_EQ(1U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_tie)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[1], {2, 2, 2}, {3, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({0, 3, 3}, {1, 0, 0}, 20.0, boxes, 2U, hit));
    FT_ASSERT_EQ(0U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_farther)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[1], {5, 2, 2}, {9, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_raycast({0, 3, 3}, {1, 0, 0}, 20.0, boxes, 2U, hit));
    FT_ASSERT_EQ(0U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_flat)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[1], {1, 2, 2}, {1, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_raycast({0, 3, 3}, {1, 0, 0}, 20.0, boxes, 2U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_inverted)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[1], {4, 2, 2}, {1, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_raycast({0, 3, 3}, {1, 0, 0}, 20.0, boxes, 2U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}
