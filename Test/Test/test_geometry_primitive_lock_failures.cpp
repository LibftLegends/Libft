#include "test_geometry_primitive_fixture.hpp"

template <typename Shape, typename Setter, typename... Values>
static int32_t check_setter_lock_failure(Setter setter, Values... expected)
{
    Shape shape;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(shape));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.enable_thread_safety());
    const int32_t previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_INTERNAL);
    const uint32_t status = setter(shape);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(static_cast<uint32_t>(FT_ERR_INTERNAL), status);
    FT_ASSERT(check_sample(shape));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setter(shape));
    return (check_values(shape, expected...));
}

template <typename Shape>
static int32_t check_getter_lock_failure(double (Shape::*getter)() const,
    double expected)
{
    Shape shape;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(shape));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.enable_thread_safety());
    const int32_t previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_INTERNAL);
    const double result = (shape.*getter)();
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_DOUBLE_EQ(0, result);
    FT_ASSERT_DOUBLE_EQ(expected, (shape.*getter)());
    return (check_sample(shape));
}

FT_TEST(test_geometry_aabb_set_bounds_lock_failure)
{
    return (check_setter_lock_failure<aabb>([](aabb &shape)
    {
        return (shape.set_bounds(3, 4, 9, 10));
    }, 3, 4, 9, 10));
}

FT_TEST(test_geometry_aabb_set_minimum_lock_failure)
{
    return (check_setter_lock_failure<aabb>([](aabb &shape)
    {
        return (shape.set_minimum(3, 4));
    }, 3, 4, 7, 8));
}

FT_TEST(test_geometry_aabb_set_maximum_lock_failure)
{
    return (check_setter_lock_failure<aabb>([](aabb &shape)
    {
        return (shape.set_maximum(9, 10));
    }, 1, 2, 9, 10));
}

FT_TEST(test_geometry_aabb_set_minimum_x_lock_failure)
{
    return (check_setter_lock_failure<aabb>([](aabb &shape)
    {
        return (shape.set_minimum_x(3));
    }, 3, 2, 7, 8));
}

FT_TEST(test_geometry_aabb_set_minimum_y_lock_failure)
{
    return (check_setter_lock_failure<aabb>([](aabb &shape)
    {
        return (shape.set_minimum_y(4));
    }, 1, 4, 7, 8));
}

FT_TEST(test_geometry_aabb_set_maximum_x_lock_failure)
{
    return (check_setter_lock_failure<aabb>([](aabb &shape)
    {
        return (shape.set_maximum_x(9));
    }, 1, 2, 9, 8));
}

FT_TEST(test_geometry_aabb_set_maximum_y_lock_failure)
{
    return (check_setter_lock_failure<aabb>([](aabb &shape)
    {
        return (shape.set_maximum_y(10));
    }, 1, 2, 7, 10));
}

FT_TEST(test_geometry_aabb_get_minimum_x_lock_failure)
{
    return (check_getter_lock_failure(&aabb::get_minimum_x, 1));
}

FT_TEST(test_geometry_aabb_get_minimum_y_lock_failure)
{
    return (check_getter_lock_failure(&aabb::get_minimum_y, 2));
}

FT_TEST(test_geometry_aabb_get_maximum_x_lock_failure)
{
    return (check_getter_lock_failure(&aabb::get_maximum_x, 7));
}

FT_TEST(test_geometry_aabb_get_maximum_y_lock_failure)
{
    return (check_getter_lock_failure(&aabb::get_maximum_y, 8));
}

FT_TEST(test_geometry_circle_set_center_lock_failure)
{
    return (check_setter_lock_failure<circle>([](circle &shape)
    {
        return (shape.set_center(5, 6));
    }, 5, 6, 3));
}

FT_TEST(test_geometry_circle_set_center_x_lock_failure)
{
    return (check_setter_lock_failure<circle>([](circle &shape)
    {
        return (shape.set_center_x(5));
    }, 5, 2, 3));
}

FT_TEST(test_geometry_circle_set_center_y_lock_failure)
{
    return (check_setter_lock_failure<circle>([](circle &shape)
    {
        return (shape.set_center_y(6));
    }, 1, 6, 3));
}

FT_TEST(test_geometry_circle_set_radius_lock_failure)
{
    return (check_setter_lock_failure<circle>([](circle &shape)
    {
        return (shape.set_radius(7));
    }, 1, 2, 7));
}

FT_TEST(test_geometry_circle_get_center_x_lock_failure)
{
    return (check_getter_lock_failure(&circle::get_center_x, 1));
}

FT_TEST(test_geometry_circle_get_center_y_lock_failure)
{
    return (check_getter_lock_failure(&circle::get_center_y, 2));
}

FT_TEST(test_geometry_circle_get_radius_lock_failure)
{
    return (check_getter_lock_failure(&circle::get_radius, 3));
}

FT_TEST(test_geometry_sphere_set_center_lock_failure)
{
    return (check_setter_lock_failure<sphere>([](sphere &shape)
    {
        return (shape.set_center(5, 6, 7));
    }, 5, 6, 7, 4));
}

FT_TEST(test_geometry_sphere_set_center_x_lock_failure)
{
    return (check_setter_lock_failure<sphere>([](sphere &shape)
    {
        return (shape.set_center_x(5));
    }, 5, 2, 3, 4));
}

FT_TEST(test_geometry_sphere_set_center_y_lock_failure)
{
    return (check_setter_lock_failure<sphere>([](sphere &shape)
    {
        return (shape.set_center_y(6));
    }, 1, 6, 3, 4));
}

FT_TEST(test_geometry_sphere_set_center_z_lock_failure)
{
    return (check_setter_lock_failure<sphere>([](sphere &shape)
    {
        return (shape.set_center_z(7));
    }, 1, 2, 7, 4));
}

FT_TEST(test_geometry_sphere_set_radius_lock_failure)
{
    return (check_setter_lock_failure<sphere>([](sphere &shape)
    {
        return (shape.set_radius(8));
    }, 1, 2, 3, 8));
}

FT_TEST(test_geometry_sphere_get_center_x_lock_failure)
{
    return (check_getter_lock_failure(&sphere::get_center_x, 1));
}

FT_TEST(test_geometry_sphere_get_center_y_lock_failure)
{
    return (check_getter_lock_failure(&sphere::get_center_y, 2));
}

FT_TEST(test_geometry_sphere_get_center_z_lock_failure)
{
    return (check_getter_lock_failure(&sphere::get_center_z, 3));
}

FT_TEST(test_geometry_sphere_get_radius_lock_failure)
{
    return (check_getter_lock_failure(&sphere::get_radius, 4));
}
