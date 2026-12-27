#include "../test_internal.hpp"
#include "test_math_mutex_count.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cmath>

FT_TEST(test_math_quaternion_pythagorean_length)
{
    const quaternion value(1, 2, 2, 4);

    FT_ASSERT_DOUBLE_EQ(5.0, value.length());
    return (1);
}

FT_TEST(test_math_quaternion_large_finite_length)
{
    const quaternion value(1e200, 0, 0, 0);
    const double length = value.length();

    FT_ASSERT(std::isfinite(length));
    FT_ASSERT_DOUBLE_EQ(1.0, length / 1e200);
    return (1);
}

FT_TEST(test_math_quaternion_left_identity)
{
    const quaternion value(1, -2, 3, -4);
    const quaternion identity(1, 0, 0, 0);
    const quaternion result = identity.multiply(value);

    FT_ASSERT_DOUBLE_EQ(1, result.get_w());
    FT_ASSERT_DOUBLE_EQ(-2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(-4, result.get_z());
    return (1);
}

FT_TEST(test_math_quaternion_right_identity)
{
    const quaternion value(1, -2, 3, -4);
    const quaternion identity(1, 0, 0, 0);
    const quaternion result = value.multiply(identity);

    FT_ASSERT_DOUBLE_EQ(1, result.get_w());
    FT_ASSERT_DOUBLE_EQ(-2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(-4, result.get_z());
    return (1);
}

FT_TEST(test_math_quaternion_double_conjugate)
{
    const quaternion value(1, -2, 3, -4);
    const quaternion result = value.conjugate().conjugate();

    FT_ASSERT_DOUBLE_EQ(1, result.get_w());
    FT_ASSERT_DOUBLE_EQ(-2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(-4, result.get_z());
    return (1);
}

FT_TEST(test_math_quaternion_normalize_direction)
{
    const quaternion value(1, 2, 3, 4);
    const double length = std::sqrt(30.0);
    const quaternion result = value.normalize();

    FT_ASSERT_DOUBLE_EQ(1.0 / length, result.get_w());
    FT_ASSERT_DOUBLE_EQ(2.0 / length, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0 / length, result.get_y());
    FT_ASSERT_DOUBLE_EQ(4.0 / length, result.get_z());
    return (1);
}

FT_TEST(test_math_quaternion_small_valid_norm)
{
    const quaternion value(0, 1e-6, 0, 0);
    const quaternion result = value.normalize();

    FT_ASSERT_DOUBLE_EQ(0, result.get_w());
    FT_ASSERT_DOUBLE_EQ(1, result.get_x());
    FT_ASSERT_DOUBLE_EQ(0, result.get_y());
    FT_ASSERT_DOUBLE_EQ(0, result.get_z());
    return (1);
}

FT_TEST(test_math_quaternion_aliased_pair_lock_depth)
{
    const quaternion *lower = ft_nullptr;
    const quaternion *upper = ft_nullptr;
    quaternion value(1, -2, 3, -4);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, quaternion::lock_pair(value, value, lower, upper));
    const ft_size_t depth = value._mutex->_lock_depth.load();
    quaternion::unlock_pair(lower, upper);
    FT_ASSERT_EQ(1U, depth);
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}

FT_TEST(test_math_quaternion_synchronized_self_add)
{
    quaternion value(1, -2, 3, -4);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    math_mutex_count events(value._mutex);
    const quaternion result = value.add(value);
    FT_ASSERT_EQ(1U, events.acquired);
    FT_ASSERT_EQ(1U, events.released);
    FT_ASSERT_DOUBLE_EQ(2, result.get_w());
    FT_ASSERT_DOUBLE_EQ(-4, result.get_x());
    FT_ASSERT_DOUBLE_EQ(6, result.get_y());
    FT_ASSERT_DOUBLE_EQ(-8, result.get_z());
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}

FT_TEST(test_math_quaternion_synchronized_self_multiply)
{
    quaternion value(1, 2, 3, 4);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    math_mutex_count events(value._mutex);
    const quaternion result = value.multiply(value);
    FT_ASSERT_EQ(1U, events.acquired);
    FT_ASSERT_EQ(1U, events.released);
    FT_ASSERT_DOUBLE_EQ(-28, result.get_w());
    FT_ASSERT_DOUBLE_EQ(4, result.get_x());
    FT_ASSERT_DOUBLE_EQ(6, result.get_y());
    FT_ASSERT_DOUBLE_EQ(8, result.get_z());
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}
