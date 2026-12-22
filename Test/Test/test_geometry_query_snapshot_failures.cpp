#include "../test_internal.hpp"
#include "../../Modules/Geometry/geometry.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <atomic>

extern std::atomic<int32_t> pt_recursive_mutex_lock_override_error_code;

template <typename Input, typename Query>
static int32_t check_snapshot_failure(Input &input, Query query)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.enable_thread_safety());
    const int32_t previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_INTERNAL);
    const ft_bool result = query();
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_FALSE, result);
    FT_ASSERT_EQ(FT_TRUE, query());
    return (1);
}

FT_TEST(test_geometry_plane_snapshot_ray_direction)
{
    geometry_ray ray = {{0.25, 0.25, 0}, {0, 0, 1}};
    geometry_plane plane = {{0, 0, 1}, -5};

    return (check_snapshot_failure(ray.direction, [&]()
    {
        return (geometry_ray_intersect_plane(ray, plane, ft_nullptr));
    }));
}

FT_TEST(test_geometry_plane_snapshot_plane_normal)
{
    geometry_ray ray = {{0.25, 0.25, 0}, {0, 0, 1}};
    geometry_plane plane = {{0, 0, 1}, -5};

    return (check_snapshot_failure(plane.normal, [&]()
    {
        return (geometry_ray_intersect_plane(ray, plane, ft_nullptr));
    }));
}

FT_TEST(test_geometry_plane_snapshot_ray_origin)
{
    geometry_ray ray = {{0.25, 0.25, 0}, {0, 0, 1}};
    geometry_plane plane = {{0, 0, 1}, -5};

    return (check_snapshot_failure(ray.origin, [&]()
    {
        return (geometry_ray_intersect_plane(ray, plane, ft_nullptr));
    }));
}

FT_TEST(test_geometry_triangle_snapshot_ray_direction)
{
    geometry_ray ray = {{0.25, 0.25, 0}, {0, 0, 1}};
    vector3 first(0, 0, 5);
    vector3 second(1, 0, 5);
    vector3 third(0, 1, 5);

    return (check_snapshot_failure(ray.direction, [&]()
    {
        return (geometry_ray_intersect_triangle(ray, first, second,
            third, ft_nullptr));
    }));
}

FT_TEST(test_geometry_triangle_snapshot_first)
{
    geometry_ray ray = {{0.25, 0.25, 0}, {0, 0, 1}};
    vector3 first(0, 0, 5);
    vector3 second(1, 0, 5);
    vector3 third(0, 1, 5);

    return (check_snapshot_failure(first, [&]()
    {
        return (geometry_ray_intersect_triangle(ray, first, second,
            third, ft_nullptr));
    }));
}

FT_TEST(test_geometry_triangle_snapshot_second)
{
    geometry_ray ray = {{0.25, 0.25, 0}, {0, 0, 1}};
    vector3 first(0, 0, 5);
    vector3 second(1, 0, 5);
    vector3 third(0, 1, 5);

    return (check_snapshot_failure(second, [&]()
    {
        return (geometry_ray_intersect_triangle(ray, first, second,
            third, ft_nullptr));
    }));
}

FT_TEST(test_geometry_triangle_snapshot_third)
{
    geometry_ray ray = {{0.25, 0.25, 0}, {0, 0, 1}};
    vector3 first(0, 0, 5);
    vector3 second(1, 0, 5);
    vector3 third(0, 1, 5);

    return (check_snapshot_failure(third, [&]()
    {
        return (geometry_ray_intersect_triangle(ray, first, second,
            third, ft_nullptr));
    }));
}

FT_TEST(test_geometry_triangle_snapshot_ray_origin)
{
    geometry_ray ray = {{0.25, 0.25, 0}, {0, 0, 1}};
    vector3 first(0, 0, 5);
    vector3 second(1, 0, 5);
    vector3 third(0, 1, 5);

    return (check_snapshot_failure(ray.origin, [&]()
    {
        return (geometry_ray_intersect_triangle(ray, first, second,
            third, ft_nullptr));
    }));
}

FT_TEST(test_geometry_ray_box_snapshot_ray_origin)
{
    geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    geometry_ray ray = {{-2, 0, 0}, {1, 0, 0}};

    return (check_snapshot_failure(ray.origin, [&]()
    {
        return (geometry_ray_intersect_aabb3(ray, box, ft_nullptr));
    }));
}

FT_TEST(test_geometry_ray_box_snapshot_ray_direction)
{
    geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    geometry_ray ray = {{-2, 0, 0}, {1, 0, 0}};

    return (check_snapshot_failure(ray.direction, [&]()
    {
        return (geometry_ray_intersect_aabb3(ray, box, ft_nullptr));
    }));
}

FT_TEST(test_geometry_ray_box_snapshot_box_minimum)
{
    geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    geometry_ray ray = {{-2, 0, 0}, {1, 0, 0}};

    return (check_snapshot_failure(box.minimum, [&]()
    {
        return (geometry_ray_intersect_aabb3(ray, box, ft_nullptr));
    }));
}

FT_TEST(test_geometry_ray_box_snapshot_box_maximum)
{
    geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    geometry_ray ray = {{-2, 0, 0}, {1, 0, 0}};

    return (check_snapshot_failure(box.maximum, [&]()
    {
        return (geometry_ray_intersect_aabb3(ray, box, ft_nullptr));
    }));
}

FT_TEST(test_geometry_sphere_box_snapshot_shape)
{
    geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    sphere shape;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize(0, 0, 0, 1));

    return (check_snapshot_failure(shape, [&]()
    {
        return (geometry_sphere_intersect_aabb3(shape, box));
    }));
}

FT_TEST(test_geometry_sphere_box_snapshot_box_minimum)
{
    geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    sphere shape;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize(0, 0, 0, 1));

    return (check_snapshot_failure(box.minimum, [&]()
    {
        return (geometry_sphere_intersect_aabb3(shape, box));
    }));
}

FT_TEST(test_geometry_sphere_box_snapshot_box_maximum)
{
    geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    sphere shape;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize(0, 0, 0, 1));

    return (check_snapshot_failure(box.maximum, [&]()
    {
        return (geometry_sphere_intersect_aabb3(shape, box));
    }));
}

FT_TEST(test_geometry_sweep_snapshot_shape)
{
    geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    vector3 velocity(4, 0, 0);
    sphere shape;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize(-4, 0, 0, 1));

    return (check_snapshot_failure(shape, [&]()
    {
        return (geometry_swept_sphere_intersect_aabb3(shape, velocity,
            box, ft_nullptr));
    }));
}

FT_TEST(test_geometry_sweep_snapshot_box_minimum)
{
    geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    vector3 velocity(4, 0, 0);
    sphere shape;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize(-4, 0, 0, 1));

    return (check_snapshot_failure(box.minimum, [&]()
    {
        return (geometry_swept_sphere_intersect_aabb3(shape, velocity,
            box, ft_nullptr));
    }));
}

FT_TEST(test_geometry_sweep_snapshot_box_maximum)
{
    geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    vector3 velocity(4, 0, 0);
    sphere shape;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize(-4, 0, 0, 1));

    return (check_snapshot_failure(box.maximum, [&]()
    {
        return (geometry_swept_sphere_intersect_aabb3(shape, velocity,
            box, ft_nullptr));
    }));
}

FT_TEST(test_geometry_sweep_snapshot_velocity)
{
    geometry_aabb3 box = {{-1, -1, -1}, {1, 1, 1}};
    vector3 velocity(4, 0, 0);
    sphere shape;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize(-4, 0, 0, 1));

    return (check_snapshot_failure(velocity, [&]()
    {
        return (geometry_swept_sphere_intersect_aabb3(shape, velocity,
            box, ft_nullptr));
    }));
}

static geometry_frustum unit_frustum()
{
    return (geometry_frustum{{
        {{1, 0, 0}, 1}, {{-1, 0, 0}, 1},
        {{0, 1, 0}, 1}, {{0, -1, 0}, 1},
        {{0, 0, 1}, 1}, {{0, 0, -1}, 1}
    }});
}

FT_TEST(test_geometry_frustum_snapshot_point)
{
    geometry_frustum frustum = unit_frustum();
    vector3 point(0, 0, 0);

    return (check_snapshot_failure(point, [&]()
    {
        return (geometry_frustum_contains_point(frustum, point));
    }));
}

static int32_t check_frustum_point_plane(ft_size_t index)
{
    geometry_frustum frustum = unit_frustum();
    vector3 point(0, 0, 0);

    return (check_snapshot_failure(frustum.planes[index].normal, [&]()
    {
        return (geometry_frustum_contains_point(frustum, point));
    }));
}

FT_TEST(test_geometry_frustum_point_snapshot_plane_0)
{
    return (check_frustum_point_plane(0));
}

FT_TEST(test_geometry_frustum_point_snapshot_plane_1)
{
    return (check_frustum_point_plane(1));
}

FT_TEST(test_geometry_frustum_point_snapshot_plane_2)
{
    return (check_frustum_point_plane(2));
}

FT_TEST(test_geometry_frustum_point_snapshot_plane_3)
{
    return (check_frustum_point_plane(3));
}

FT_TEST(test_geometry_frustum_point_snapshot_plane_4)
{
    return (check_frustum_point_plane(4));
}

FT_TEST(test_geometry_frustum_point_snapshot_plane_5)
{
    return (check_frustum_point_plane(5));
}

FT_TEST(test_geometry_frustum_snapshot_box_minimum)
{
    geometry_frustum frustum = unit_frustum();
    geometry_aabb3 box = {{-0.5, -0.5, -0.5}, {0.5, 0.5, 0.5}};

    return (check_snapshot_failure(box.minimum, [&]()
    {
        return (geometry_frustum_intersect_aabb3(frustum, box));
    }));
}

FT_TEST(test_geometry_frustum_snapshot_box_maximum)
{
    geometry_frustum frustum = unit_frustum();
    geometry_aabb3 box = {{-0.5, -0.5, -0.5}, {0.5, 0.5, 0.5}};

    return (check_snapshot_failure(box.maximum, [&]()
    {
        return (geometry_frustum_intersect_aabb3(frustum, box));
    }));
}

static int32_t check_frustum_box_plane(ft_size_t index)
{
    geometry_frustum frustum = unit_frustum();
    geometry_aabb3 box = {{-0.5, -0.5, -0.5}, {0.5, 0.5, 0.5}};

    return (check_snapshot_failure(frustum.planes[index].normal, [&]()
    {
        return (geometry_frustum_intersect_aabb3(frustum, box));
    }));
}

FT_TEST(test_geometry_frustum_box_snapshot_plane_0)
{
    return (check_frustum_box_plane(0));
}

FT_TEST(test_geometry_frustum_box_snapshot_plane_1)
{
    return (check_frustum_box_plane(1));
}

FT_TEST(test_geometry_frustum_box_snapshot_plane_2)
{
    return (check_frustum_box_plane(2));
}

FT_TEST(test_geometry_frustum_box_snapshot_plane_3)
{
    return (check_frustum_box_plane(3));
}

FT_TEST(test_geometry_frustum_box_snapshot_plane_4)
{
    return (check_frustum_box_plane(4));
}

FT_TEST(test_geometry_frustum_box_snapshot_plane_5)
{
    return (check_frustum_box_plane(5));
}
