#include "test_physics_helpers.hpp"
#include <limits>
#include "../../Modules/Physics/Raycast/raycast.hpp"

FT_TEST(test_physics_raycast_zero)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_raycast({0, 3, 3}, {}, 10.0, boxes, 1U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_negative)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_raycast({0, 3, 3}, {1, 0, 0}, -1.0, boxes, 1U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_infinite)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_raycast({0, 3, 3}, {1, 0, 0}, std::numeric_limits<double>::infinity(), boxes, 1U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_nan)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_raycast({0, 3, 3}, {1, 0, 0}, std::numeric_limits<double>::quiet_NaN(), boxes, 1U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_bad_origin)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_raycast({std::numeric_limits<double>::quiet_NaN(), 1, 2}, {1, 0, 0}, 10.0, boxes, 1U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_bad_direction)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_raycast({0, 3, 3}, {1, std::numeric_limits<double>::infinity(), 2}, 10.0, boxes, 1U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_missing)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_raycast({0, 3, 3}, {1, 0, 0}, 3.0, nullptr, 1U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_empty)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, physics_raycast({0, 3, 3}, {1, 0, 0}, 3.0, nullptr, 0U, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}

FT_TEST(test_physics_raycast_oversize)
{
    geometry_aabb3 boxes[2];
    ft_physics_hit hit = {88U, 0.0, {}, {}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(boxes[0], {2, 2, 2}, {4, 4, 4}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_raycast({0, 3, 3}, {1, 0, 0}, 3.0, boxes, SIZE_MAX, hit));
    FT_ASSERT_EQ(88U, hit.index);
    return (1);
}
