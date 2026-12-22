#include "../test_internal.hpp"
#include "../../Modules/Geometry/geometry.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"

FT_TEST(test_geometry_plane_parallel)
{
    const geometry_ray ray = {{0, 0, 0}, {0, 1, 0}};
    const geometry_plane plane = {{1, 0, 0}, -5};
    double distance = 43;

    FT_ASSERT_EQ(FT_FALSE, geometry_ray_intersect_plane(ray, plane, &distance));
    FT_ASSERT_EQ(43.0, distance);
    return (1);
}

FT_TEST(test_geometry_plane_behind)
{
    const geometry_ray ray = {{0, 0, 0}, {-1, 0, 0}};
    const geometry_plane plane = {{1, 0, 0}, -5};
    double distance = 43;

    FT_ASSERT_EQ(FT_FALSE, geometry_ray_intersect_plane(ray, plane, &distance));
    FT_ASSERT_EQ(43.0, distance);
    return (1);
}

FT_TEST(test_geometry_plane_without_distance)
{
    const geometry_ray ray = {{0, 0, 0}, {1, 0, 0}};
    const geometry_plane plane = {{1, 0, 0}, -5};

    FT_ASSERT_EQ(FT_TRUE, geometry_ray_intersect_plane(ray, plane, ft_nullptr));
    return (1);
}

static int32_t check_triangle_miss(double origin_x, double origin_y,
    double origin_z, const vector3 &third)
{
    const geometry_ray ray = {{origin_x, origin_y, origin_z}, {0, 0, 1}};
    const vector3 first(0, 0, 5);
    const vector3 second(1, 0, 5);
    geometry_raycast_hit hit;

    hit.distance = 42;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, hit.point._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, hit.normal._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, geometry_ray_intersect_triangle(
        ray, first, second, third, &hit));
    FT_ASSERT_EQ(42.0, hit.distance);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, hit.point._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, hit.normal._initialised_state);
    return (1);
}

FT_TEST(test_geometry_triangle_negative_u)
{
    return (check_triangle_miss(-0.25, 0.25, 0, vector3(0, 1, 5)));
}

FT_TEST(test_geometry_triangle_u_above_one)
{
    return (check_triangle_miss(2, 0.25, 0, vector3(0, 1, 5)));
}

FT_TEST(test_geometry_triangle_negative_v)
{
    return (check_triangle_miss(0.25, -0.25, 0, vector3(0, 1, 5)));
}

FT_TEST(test_geometry_triangle_outside_diagonal)
{
    return (check_triangle_miss(0.75, 0.75, 0, vector3(0, 1, 5)));
}

FT_TEST(test_geometry_triangle_behind_origin)
{
    return (check_triangle_miss(0.25, 0.25, 6, vector3(0, 1, 5)));
}

FT_TEST(test_geometry_triangle_collinear)
{
    return (check_triangle_miss(0.25, 0, 0, vector3(2, 0, 5)));
}

FT_TEST(test_geometry_triangle_without_hit_output)
{
    const geometry_ray ray = {{0.25, 0.25, 0}, {0, 0, 1}};
    const vector3 first(0, 0, 5);
    const vector3 second(1, 0, 5);
    const vector3 third(0, 1, 5);

    FT_ASSERT_EQ(FT_TRUE, geometry_ray_intersect_triangle(
        ray, first, second, third, ft_nullptr));
    return (1);
}

FT_TEST(test_geometry_ray_box_disjoint_slab_intervals)
{
    const geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    const geometry_ray ray = {{-3, 0, 0}, {1, 1, 0}};
    geometry_raycast_hit hit;

    hit.distance = 42;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, hit.point._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, hit.normal._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, geometry_ray_intersect_aabb3(ray, box, &hit));
    FT_ASSERT_EQ(42.0, hit.distance);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, hit.point._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, hit.normal._initialised_state);
    return (1);
}

FT_TEST(test_geometry_ray_box_positive_x_entry)
{
    const geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    const geometry_ray ray = {{3, 0, 0}, {-1, 0, 0}};
    geometry_raycast_hit hit;

    FT_ASSERT_EQ(FT_TRUE, geometry_ray_intersect_aabb3(ray, box, &hit));
    FT_ASSERT_DOUBLE_EQ(2, hit.distance);
    FT_ASSERT_DOUBLE_EQ(1, hit.point.get_x());
    FT_ASSERT_DOUBLE_EQ(0, hit.point.get_y());
    FT_ASSERT_DOUBLE_EQ(0, hit.point.get_z());
    FT_ASSERT_DOUBLE_EQ(1, hit.normal.get_x());
    FT_ASSERT_DOUBLE_EQ(0, hit.normal.get_y());
    FT_ASSERT_DOUBLE_EQ(0, hit.normal.get_z());
    return (1);
}

FT_TEST(test_geometry_ray_box_without_hit_output)
{
    const geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    const geometry_ray ray = {{3, 0, 0}, {-1, 0, 0}};

    FT_ASSERT_EQ(FT_TRUE, geometry_ray_intersect_aabb3(ray, box, ft_nullptr));
    return (1);
}

FT_TEST(test_geometry_sweep_stationary_outside)
{
    const geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    const vector3 velocity(0, 0, 0);
    sphere shape;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize(-4, 0, 0, 1));
    geometry_sweep_hit hit;

    hit.time = 42;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, hit.point._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, hit.normal._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, geometry_swept_sphere_intersect_aabb3(
        shape, velocity, box, &hit));
    FT_ASSERT_EQ(42.0, hit.time);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, hit.point._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, hit.normal._initialised_state);
    return (1);
}

FT_TEST(test_geometry_sweep_entry_without_hit_output)
{
    const geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    const vector3 velocity(4, 0, 0);
    sphere shape;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize(-4, 0, 0, 1));
    FT_ASSERT_EQ(FT_TRUE, geometry_swept_sphere_intersect_aabb3(
        shape, velocity, box, ft_nullptr));
    return (1);
}

FT_TEST(test_geometry_sweep_initial_overlap_without_hit_output)
{
    const geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    const vector3 velocity(4, 0, 0);
    sphere shape;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize(0, 0, 0, 1));
    FT_ASSERT_EQ(FT_TRUE, geometry_swept_sphere_intersect_aabb3(
        shape, velocity, box, ft_nullptr));
    return (1);
}

FT_TEST(test_geometry_frustum_point_outside_positive_x)
{
    const geometry_frustum frustum = {{
        {{1, 0, 0}, 1}, {{-1, 0, 0}, 1},
        {{0, 1, 0}, 1}, {{0, -1, 0}, 1},
        {{0, 0, 1}, 1}, {{0, 0, -1}, 1}
    }};
    const vector3 point(2, 0, 0);

    FT_ASSERT_EQ(FT_FALSE, geometry_frustum_contains_point(frustum, point));
    return (1);
}
