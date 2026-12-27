#include "../test_internal.hpp"
#include "test_math_mutex_count.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_math_vector4_signed_add)
{
    const vector4 left(1, -2, 3, -4);
    const vector4 right(5, 6, -7, 8);
    const vector4 result = left.add(right);

    FT_ASSERT_DOUBLE_EQ(6, result.get_x());
    FT_ASSERT_DOUBLE_EQ(4, result.get_y());
    FT_ASSERT_DOUBLE_EQ(-4, result.get_z());
    FT_ASSERT_DOUBLE_EQ(4, result.get_w());
    return (1);
}

FT_TEST(test_math_vector4_signed_subtract)
{
    const vector4 left(1, -2, 3, -4);
    const vector4 right(5, 6, -7, 8);
    const vector4 result = left.subtract(right);

    FT_ASSERT_DOUBLE_EQ(-4, result.get_x());
    FT_ASSERT_DOUBLE_EQ(-8, result.get_y());
    FT_ASSERT_DOUBLE_EQ(10, result.get_z());
    FT_ASSERT_DOUBLE_EQ(-12, result.get_w());
    return (1);
}

FT_TEST(test_math_vector4_signed_dot)
{
    const vector4 left(1, -2, 3, -4);
    const vector4 right(5, 6, -7, 8);

    FT_ASSERT_DOUBLE_EQ(-60, left.dot(right));
    return (1);
}

FT_TEST(test_math_vector4_pythagorean_length)
{
    const vector4 value(1, 2, 2, 4);

    FT_ASSERT_DOUBLE_EQ(5, value.length());
    return (1);
}

FT_TEST(test_math_vector4_signed_normalize)
{
    const vector4 value(1, -2, 2, -4);
    const vector4 result = value.normalize();

    FT_ASSERT_DOUBLE_EQ(1.0 / 5.0, result.get_x());
    FT_ASSERT_DOUBLE_EQ(-2.0 / 5.0, result.get_y());
    FT_ASSERT_DOUBLE_EQ(2.0 / 5.0, result.get_z());
    FT_ASSERT_DOUBLE_EQ(-4.0 / 5.0, result.get_w());
    FT_ASSERT_DOUBLE_EQ(1.0, result.length());
    return (1);
}

FT_TEST(test_math_vector4_aliased_pair_lock_depth)
{
    const vector4 *lower = ft_nullptr;
    const vector4 *upper = ft_nullptr;
    vector4 value(1, -2, 3, -4);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector4::lock_pair(value, value, lower, upper));
    const ft_size_t depth = value._mutex->_lock_depth.load();
    vector4::unlock_pair(lower, upper);
    FT_ASSERT_EQ(1U, depth);
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}

FT_TEST(test_math_vector4_synchronized_self_add)
{
    vector4 value(1, -2, 3, -4);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    math_mutex_count events(value._mutex);
    const vector4 result = value.add(value);
    FT_ASSERT_EQ(1U, events.acquired);
    FT_ASSERT_EQ(1U, events.released);
    FT_ASSERT_DOUBLE_EQ(2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(-4, result.get_y());
    FT_ASSERT_DOUBLE_EQ(6, result.get_z());
    FT_ASSERT_DOUBLE_EQ(-8, result.get_w());
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}

FT_TEST(test_math_vector4_synchronized_self_subtract)
{
    vector4 value(1, -2, 3, -4);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    math_mutex_count events(value._mutex);
    const vector4 result = value.subtract(value);
    FT_ASSERT_EQ(1U, events.acquired);
    FT_ASSERT_EQ(1U, events.released);
    FT_ASSERT_DOUBLE_EQ(0, result.get_x());
    FT_ASSERT_DOUBLE_EQ(0, result.get_y());
    FT_ASSERT_DOUBLE_EQ(0, result.get_z());
    FT_ASSERT_DOUBLE_EQ(0, result.get_w());
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}

FT_TEST(test_math_vector4_synchronized_self_dot)
{
    vector4 value(1, -2, 3, -4);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    math_mutex_count events(value._mutex);
    FT_ASSERT_DOUBLE_EQ(30, value.dot(value));
    FT_ASSERT_EQ(1U, events.acquired);
    FT_ASSERT_EQ(1U, events.released);
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}
