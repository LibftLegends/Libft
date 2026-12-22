#include "../test_internal.hpp"
#include <limits>
#include "../../Modules/Geometry/geometry.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"

static int32_t check_circle_separation(double radius)
{
    circle first;
    circle second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(0, 0, radius));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(3 * radius, 0, radius));
    FT_ASSERT_EQ(FT_FALSE, intersect_circle(first, second));
    FT_ASSERT_EQ(FT_FALSE, intersect_circle(second, first));
    return (1);
}

FT_TEST(test_geometry_circle_ordinary_x_separation)
{
    return (check_circle_separation(1.0));
}

FT_TEST(test_geometry_circle_large_x_separation)
{
    return (check_circle_separation(1e200));
}

FT_TEST(test_geometry_circle_tiny_x_separation)
{
    return (check_circle_separation(1e-200));
}

static int32_t check_sphere_separation(double radius)
{
    sphere first;
    sphere second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(0, 0, 0, radius));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(3 * radius, 0, 0, radius));
    FT_ASSERT_EQ(FT_FALSE, intersect_sphere(first, second));
    FT_ASSERT_EQ(FT_FALSE, intersect_sphere(second, first));
    return (1);
}

FT_TEST(test_geometry_sphere_ordinary_x_separation)
{
    return (check_sphere_separation(1.0));
}

FT_TEST(test_geometry_sphere_large_x_separation)
{
    return (check_sphere_separation(1e200));
}

FT_TEST(test_geometry_sphere_tiny_x_separation)
{
    return (check_sphere_separation(1e-200));
}

FT_TEST(test_geometry_aabb_synchronized_self_overlap)
{
    aabb shape;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize(0, 0, 1, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, intersect_aabb(shape, shape));
    return (1);
}

FT_TEST(test_geometry_circle_synchronized_self_overlap)
{
    circle shape;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize(0, 0, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, intersect_circle(shape, shape));
    return (1);
}

FT_TEST(test_geometry_sphere_synchronized_self_overlap)
{
    sphere shape;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize(0, 0, 0, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, intersect_sphere(shape, shape));
    return (1);
}

FT_TEST(test_geometry_aabb_first_below)
{
    aabb lower;
    aabb upper;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, lower.initialize(0, 0, 2, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, upper.initialize(0, 2, 2, 3));
    FT_ASSERT_EQ(FT_FALSE, intersect_aabb(lower, upper));
    return (1);
}

FT_TEST(test_geometry_aabb_first_above)
{
    aabb lower;
    aabb upper;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, lower.initialize(0, 0, 2, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, upper.initialize(0, 2, 2, 3));
    FT_ASSERT_EQ(FT_FALSE, intersect_aabb(upper, lower));
    return (1);
}

static int32_t check_circle_contact(double radius, double offset)
{
    circle first;
    circle second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(0, 0, radius));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(0, offset, radius));
    FT_ASSERT_EQ(FT_TRUE, intersect_circle(first, second));
    FT_ASSERT_EQ(FT_TRUE, intersect_circle(second, first));
    return (1);
}

FT_TEST(test_geometry_circle_large_tangent)
{
    return (check_circle_contact(1e200, 2 * 1e200));
}

FT_TEST(test_geometry_circle_large_overlap)
{
    return (check_circle_contact(1e200, 1 * 1e200));
}

FT_TEST(test_geometry_circle_tiny_tangent)
{
    return (check_circle_contact(1e-200, 2 * 1e-200));
}

FT_TEST(test_geometry_circle_tiny_overlap)
{
    return (check_circle_contact(1e-200, 1 * 1e-200));
}

FT_TEST(test_geometry_circle_overflowing_sum_separation)
{
    const double maximum = std::numeric_limits<double>::max();
    const double radius = 0.75 * maximum;
    circle first;
    circle second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(-maximum, 0, radius));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(maximum, 0, radius));
    FT_ASSERT_EQ(FT_FALSE, intersect_circle(first, second));
    return (1);
}

FT_TEST(test_geometry_circle_overflowing_sum_tangency)
{
    const double maximum = std::numeric_limits<double>::max();
    const double radius = 1.0 * maximum;
    circle first;
    circle second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(-maximum, 0, radius));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(maximum, 0, radius));
    FT_ASSERT_EQ(FT_TRUE, intersect_circle(first, second));
    return (1);
}

static int32_t check_sphere_contact(double radius, double offset)
{
    sphere first;
    sphere second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(0, 0, 0, radius));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(0, 0, offset, radius));
    FT_ASSERT_EQ(FT_TRUE, intersect_sphere(first, second));
    FT_ASSERT_EQ(FT_TRUE, intersect_sphere(second, first));
    return (1);
}

FT_TEST(test_geometry_sphere_large_tangent)
{
    return (check_sphere_contact(1e200, 2 * 1e200));
}

FT_TEST(test_geometry_sphere_large_overlap)
{
    return (check_sphere_contact(1e200, 1 * 1e200));
}

FT_TEST(test_geometry_sphere_tiny_tangent)
{
    return (check_sphere_contact(1e-200, 2 * 1e-200));
}

FT_TEST(test_geometry_sphere_tiny_overlap)
{
    return (check_sphere_contact(1e-200, 1 * 1e-200));
}

FT_TEST(test_geometry_sphere_overflowing_sum_separation)
{
    const double maximum = std::numeric_limits<double>::max();
    const double radius = 0.75 * maximum;
    sphere first;
    sphere second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(-maximum, 0, 0, radius));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(maximum, 0, 0, radius));
    FT_ASSERT_EQ(FT_FALSE, intersect_sphere(first, second));
    return (1);
}

FT_TEST(test_geometry_sphere_overflowing_sum_tangency)
{
    const double maximum = std::numeric_limits<double>::max();
    const double radius = 1.0 * maximum;
    sphere first;
    sphere second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(-maximum, 0, 0, radius));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(maximum, 0, 0, radius));
    FT_ASSERT_EQ(FT_TRUE, intersect_sphere(first, second));
    return (1);
}

FT_TEST(test_geometry_circle_large_diagonal_separation)
{
    const double radius = 1e200;
    const double offset = 1.5 * radius;
    circle first;
    circle second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(0, 0, radius));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(offset, offset, radius));
    FT_ASSERT_EQ(FT_FALSE, intersect_circle(first, second));
    FT_ASSERT_EQ(FT_FALSE, intersect_circle(second, first));
    return (1);
}

FT_TEST(test_geometry_circle_tiny_diagonal_separation)
{
    const double radius = 1e-200;
    const double offset = 1.5 * radius;
    circle first;
    circle second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(0, 0, radius));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(offset, offset, radius));
    FT_ASSERT_EQ(FT_FALSE, intersect_circle(first, second));
    FT_ASSERT_EQ(FT_FALSE, intersect_circle(second, first));
    return (1);
}

FT_TEST(test_geometry_sphere_large_diagonal_separation)
{
    const double radius = 1e200;
    const double offset = 1.25 * radius;
    sphere first;
    sphere second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(0, 0, 0, radius));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(offset, offset, offset, radius));
    FT_ASSERT_EQ(FT_FALSE, intersect_sphere(first, second));
    FT_ASSERT_EQ(FT_FALSE, intersect_sphere(second, first));
    return (1);
}

FT_TEST(test_geometry_sphere_tiny_diagonal_separation)
{
    const double radius = 1e-200;
    const double offset = 1.25 * radius;
    sphere first;
    sphere second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(0, 0, 0, radius));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(offset, offset, offset, radius));
    FT_ASSERT_EQ(FT_FALSE, intersect_sphere(first, second));
    FT_ASSERT_EQ(FT_FALSE, intersect_sphere(second, first));
    return (1);
}
