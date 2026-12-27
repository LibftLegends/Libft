#include "../test_internal.hpp"
#include "test_math_mutex_count.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_math_vector3_signed_add)
{
    const vector3 left(1, -2, 3);
    const vector3 right(4, 5, -6);
    const vector3 result = left.add(right);

    FT_ASSERT_DOUBLE_EQ(5, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(-3, result.get_z());
    return (1);
}

FT_TEST(test_math_vector3_signed_subtract)
{
    const vector3 left(1, -2, 3);
    const vector3 right(4, 5, -6);
    const vector3 result = left.subtract(right);

    FT_ASSERT_DOUBLE_EQ(-3, result.get_x());
    FT_ASSERT_DOUBLE_EQ(-7, result.get_y());
    FT_ASSERT_DOUBLE_EQ(9, result.get_z());
    return (1);
}

FT_TEST(test_math_vector3_signed_dot)
{
    const vector3 left(1, -2, 3);
    const vector3 right(4, 5, -6);

    FT_ASSERT_DOUBLE_EQ(-24, left.dot(right));
    return (1);
}

FT_TEST(test_math_vector3_pythagorean_length)
{
    const vector3 value(2, 3, 6);

    FT_ASSERT_DOUBLE_EQ(7, value.length());
    return (1);
}

FT_TEST(test_math_vector3_signed_normalize)
{
    const vector3 value(2, -3, 6);
    const vector3 result = value.normalize();

    FT_ASSERT_DOUBLE_EQ(2.0 / 7.0, result.get_x());
    FT_ASSERT_DOUBLE_EQ(-3.0 / 7.0, result.get_y());
    FT_ASSERT_DOUBLE_EQ(6.0 / 7.0, result.get_z());
    FT_ASSERT_DOUBLE_EQ(1.0, result.length());
    return (1);
}

FT_TEST(test_math_vector3_cross_non_basis)
{
    const vector3 left(1, 2, 3);
    const vector3 right(4, 5, 6);
    const vector3 result = left.cross(right);

    FT_ASSERT_DOUBLE_EQ(-3, result.get_x());
    FT_ASSERT_DOUBLE_EQ(6, result.get_y());
    FT_ASSERT_DOUBLE_EQ(-3, result.get_z());
    return (1);
}

FT_TEST(test_math_vector3_cross_reversed)
{
    const vector3 left(1, 2, 3);
    const vector3 right(4, 5, 6);
    const vector3 result = right.cross(left);

    FT_ASSERT_DOUBLE_EQ(3, result.get_x());
    FT_ASSERT_DOUBLE_EQ(-6, result.get_y());
    FT_ASSERT_DOUBLE_EQ(3, result.get_z());
    return (1);
}

FT_TEST(test_math_vector3_aliased_pair_lock_depth)
{
    const vector3 *lower = ft_nullptr;
    const vector3 *upper = ft_nullptr;
    vector3 value(1, -2, 3);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector3::lock_pair(value, value, lower, upper));
    const ft_size_t depth = value._mutex->_lock_depth.load();
    vector3::unlock_pair(lower, upper);
    FT_ASSERT_EQ(1U, depth);
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}

FT_TEST(test_math_vector3_synchronized_self_add)
{
    vector3 value(1, -2, 3);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    math_mutex_count events(value._mutex);
    const vector3 result = value.add(value);
    FT_ASSERT_EQ(1U, events.acquired);
    FT_ASSERT_EQ(1U, events.released);
    FT_ASSERT_DOUBLE_EQ(2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(-4, result.get_y());
    FT_ASSERT_DOUBLE_EQ(6, result.get_z());
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}

FT_TEST(test_math_vector3_synchronized_self_subtract)
{
    vector3 value(1, -2, 3);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    math_mutex_count events(value._mutex);
    const vector3 result = value.subtract(value);
    FT_ASSERT_EQ(1U, events.acquired);
    FT_ASSERT_EQ(1U, events.released);
    FT_ASSERT_DOUBLE_EQ(0, result.get_x());
    FT_ASSERT_DOUBLE_EQ(0, result.get_y());
    FT_ASSERT_DOUBLE_EQ(0, result.get_z());
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}

FT_TEST(test_math_vector3_synchronized_self_dot)
{
    vector3 value(1, -2, 3);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    math_mutex_count events(value._mutex);
    FT_ASSERT_DOUBLE_EQ(14, value.dot(value));
    FT_ASSERT_EQ(1U, events.acquired);
    FT_ASSERT_EQ(1U, events.released);
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}

FT_TEST(test_math_vector3_synchronized_self_cross)
{
    vector3 value(1, -2, 3);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    math_mutex_count events(value._mutex);
    const vector3 result = value.cross(value);
    FT_ASSERT_EQ(1U, events.acquired);
    FT_ASSERT_EQ(1U, events.released);
    FT_ASSERT_DOUBLE_EQ(0, result.get_x());
    FT_ASSERT_DOUBLE_EQ(0, result.get_y());
    FT_ASSERT_DOUBLE_EQ(0, result.get_z());
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}
