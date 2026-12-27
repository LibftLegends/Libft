#include "../test_internal.hpp"
#include "test_math_mutex_count.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_math_vector2_signed_add)
{
    const vector2 left(1.5, -2);
    const vector2 right(3, 4.5);
    const vector2 result = left.add(right);

    FT_ASSERT_DOUBLE_EQ(4.5, result.get_x());
    FT_ASSERT_DOUBLE_EQ(2.5, result.get_y());
    return (1);
}

FT_TEST(test_math_vector2_signed_subtract)
{
    const vector2 left(1.5, -2);
    const vector2 right(3, 4.5);
    const vector2 result = left.subtract(right);

    FT_ASSERT_DOUBLE_EQ(-1.5, result.get_x());
    FT_ASSERT_DOUBLE_EQ(-6.5, result.get_y());
    return (1);
}

FT_TEST(test_math_vector2_signed_dot)
{
    const vector2 left(1.5, -2);
    const vector2 right(3, 4.5);

    FT_ASSERT_DOUBLE_EQ(-4.5, left.dot(right));
    return (1);
}

FT_TEST(test_math_vector2_pythagorean_length)
{
    const vector2 value(3, 4);

    FT_ASSERT_DOUBLE_EQ(5, value.length());
    return (1);
}

FT_TEST(test_math_vector2_signed_normalize)
{
    const vector2 value(3, -4);
    const vector2 result = value.normalize();

    FT_ASSERT_DOUBLE_EQ(3.0 / 5.0, result.get_x());
    FT_ASSERT_DOUBLE_EQ(-4.0 / 5.0, result.get_y());
    FT_ASSERT_DOUBLE_EQ(1.0, result.length());
    return (1);
}

FT_TEST(test_math_vector2_aliased_pair_lock_depth)
{
    const vector2 *lower = ft_nullptr;
    const vector2 *upper = ft_nullptr;
    vector2 value(1, -2);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector2::lock_pair(value, value, lower, upper));
    const ft_size_t depth = value._mutex->_lock_depth.load();
    vector2::unlock_pair(lower, upper);
    FT_ASSERT_EQ(1U, depth);
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}

FT_TEST(test_math_vector2_synchronized_self_add)
{
    vector2 value(1, -2);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    math_mutex_count events(value._mutex);
    const vector2 result = value.add(value);
    FT_ASSERT_EQ(1U, events.acquired);
    FT_ASSERT_EQ(1U, events.released);
    FT_ASSERT_DOUBLE_EQ(2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(-4, result.get_y());
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}

FT_TEST(test_math_vector2_synchronized_self_subtract)
{
    vector2 value(1, -2);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    math_mutex_count events(value._mutex);
    const vector2 result = value.subtract(value);
    FT_ASSERT_EQ(1U, events.acquired);
    FT_ASSERT_EQ(1U, events.released);
    FT_ASSERT_DOUBLE_EQ(0, result.get_x());
    FT_ASSERT_DOUBLE_EQ(0, result.get_y());
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}

FT_TEST(test_math_vector2_synchronized_self_dot)
{
    vector2 value(1, -2);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(value._mutex != ft_nullptr);
    math_mutex_count events(value._mutex);
    FT_ASSERT_DOUBLE_EQ(5, value.dot(value));
    FT_ASSERT_EQ(1U, events.acquired);
    FT_ASSERT_EQ(1U, events.released);
    FT_ASSERT_EQ(0U, value._mutex->_lock_depth.load());
    return (1);
}
