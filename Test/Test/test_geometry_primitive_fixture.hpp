#ifndef TEST_GEOMETRY_PRIMITIVE_FIXTURE_HPP
# define TEST_GEOMETRY_PRIMITIVE_FIXTURE_HPP

#include "../test_internal.hpp"
#include "../../Modules/Geometry/geometry.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include <atomic>

extern std::atomic<int32_t> pt_recursive_mutex_lock_override_error_code;

static int32_t initialize_sample(aabb &shape)
{
    return (shape.initialize(1, 2, 7, 8));
}

static int32_t check_values(const aabb &shape, double minimum_x,
    double minimum_y,
    double maximum_x,
    double maximum_y)
{
    FT_ASSERT_DOUBLE_EQ(minimum_x, shape.get_minimum_x());
    FT_ASSERT_DOUBLE_EQ(minimum_y, shape.get_minimum_y());
    FT_ASSERT_DOUBLE_EQ(maximum_x, shape.get_maximum_x());
    FT_ASSERT_DOUBLE_EQ(maximum_y, shape.get_maximum_y());
    return (1);
}

static int32_t check_sample(const aabb &shape)
{
    return (check_values(shape, 1, 2, 7, 8));
}

static int32_t initialize_sample(circle &shape)
{
    return (shape.initialize(1, 2, 3));
}

static int32_t check_values(const circle &shape, double center_x,
    double center_y,
    double radius)
{
    FT_ASSERT_DOUBLE_EQ(center_x, shape.get_center_x());
    FT_ASSERT_DOUBLE_EQ(center_y, shape.get_center_y());
    FT_ASSERT_DOUBLE_EQ(radius, shape.get_radius());
    return (1);
}

static int32_t check_sample(const circle &shape)
{
    return (check_values(shape, 1, 2, 3));
}

static int32_t initialize_sample(sphere &shape)
{
    return (shape.initialize(1, 2, 3, 4));
}

static int32_t check_values(const sphere &shape, double center_x,
    double center_y,
    double center_z,
    double radius)
{
    FT_ASSERT_DOUBLE_EQ(center_x, shape.get_center_x());
    FT_ASSERT_DOUBLE_EQ(center_y, shape.get_center_y());
    FT_ASSERT_DOUBLE_EQ(center_z, shape.get_center_z());
    FT_ASSERT_DOUBLE_EQ(radius, shape.get_radius());
    return (1);
}

static int32_t check_sample(const sphere &shape)
{
    return (check_values(shape, 1, 2, 3, 4));
}

#endif
