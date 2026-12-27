#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/math.hpp"
#include "test_math_lock_trace.hpp"
#include <cmath>


// MLK-01
FT_TEST(test_math_vector2_add_first_lock_denied)
{
    vector2 operands[2] = {vector2(2, 1), vector2(1, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.add(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    const auto result = left.add(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(3, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    return (1);
}

// MLK-02
FT_TEST(test_math_vector2_add_second_lock_denied)
{
    vector2 operands[2] = {vector2(2, 1), vector2(1, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.add(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    const auto result = left.add(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(3, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    return (1);
}

// MLK-03
FT_TEST(test_math_vector2_add_one_contention)
{
    vector2 operands[2] = {vector2(2, 1), vector2(1, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.add(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(3, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    return (1);
}

// MLK-04
FT_TEST(test_math_vector2_subtract_first_lock_denied)
{
    vector2 operands[2] = {vector2(2, 1), vector2(1, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.subtract(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    const auto result = left.subtract(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(-1, result.get_x());
    FT_ASSERT_DOUBLE_EQ(1, result.get_y());
    return (1);
}

// MLK-05
FT_TEST(test_math_vector2_subtract_second_lock_denied)
{
    vector2 operands[2] = {vector2(2, 1), vector2(1, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.subtract(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    const auto result = left.subtract(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(-1, result.get_x());
    FT_ASSERT_DOUBLE_EQ(1, result.get_y());
    return (1);
}

// MLK-06
FT_TEST(test_math_vector2_subtract_one_contention)
{
    vector2 operands[2] = {vector2(2, 1), vector2(1, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.subtract(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(-1, result.get_x());
    FT_ASSERT_DOUBLE_EQ(1, result.get_y());
    return (1);
}

// MLK-07
FT_TEST(test_math_vector2_dot_first_lock_denied)
{
    vector2 operands[2] = {vector2(2, 1), vector2(1, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.dot(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0.0, failed);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    const auto result = left.dot(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_DOUBLE_EQ(4, result);
    return (1);
}

// MLK-08
FT_TEST(test_math_vector2_dot_second_lock_denied)
{
    vector2 operands[2] = {vector2(2, 1), vector2(1, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.dot(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0.0, failed);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    const auto result = left.dot(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_DOUBLE_EQ(4, result);
    return (1);
}

// MLK-09
FT_TEST(test_math_vector2_dot_one_contention)
{
    vector2 operands[2] = {vector2(2, 1), vector2(1, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.dot(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(4, result);
    return (1);
}

// MLK-10
FT_TEST(test_math_vector3_add_first_lock_denied)
{
    vector3 operands[2] = {vector3(2, 1, 1), vector3(1, 2, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.add(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    const auto result = left.add(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(3, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(3, result.get_z());
    return (1);
}

// MLK-11
FT_TEST(test_math_vector3_add_second_lock_denied)
{
    vector3 operands[2] = {vector3(2, 1, 1), vector3(1, 2, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.add(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    const auto result = left.add(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(3, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(3, result.get_z());
    return (1);
}

// MLK-12
FT_TEST(test_math_vector3_add_one_contention)
{
    vector3 operands[2] = {vector3(2, 1, 1), vector3(1, 2, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.add(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(3, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(3, result.get_z());
    return (1);
}

// MLK-13
FT_TEST(test_math_vector3_subtract_first_lock_denied)
{
    vector3 operands[2] = {vector3(2, 1, 1), vector3(1, 2, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.subtract(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    const auto result = left.subtract(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(-1, result.get_x());
    FT_ASSERT_DOUBLE_EQ(1, result.get_y());
    FT_ASSERT_DOUBLE_EQ(1, result.get_z());
    return (1);
}

// MLK-14
FT_TEST(test_math_vector3_subtract_second_lock_denied)
{
    vector3 operands[2] = {vector3(2, 1, 1), vector3(1, 2, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.subtract(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    const auto result = left.subtract(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(-1, result.get_x());
    FT_ASSERT_DOUBLE_EQ(1, result.get_y());
    FT_ASSERT_DOUBLE_EQ(1, result.get_z());
    return (1);
}

// MLK-15
FT_TEST(test_math_vector3_subtract_one_contention)
{
    vector3 operands[2] = {vector3(2, 1, 1), vector3(1, 2, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.subtract(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(-1, result.get_x());
    FT_ASSERT_DOUBLE_EQ(1, result.get_y());
    FT_ASSERT_DOUBLE_EQ(1, result.get_z());
    return (1);
}

// MLK-16
FT_TEST(test_math_vector3_dot_first_lock_denied)
{
    vector3 operands[2] = {vector3(2, 1, 1), vector3(1, 2, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.dot(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0.0, failed);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    const auto result = left.dot(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_DOUBLE_EQ(6, result);
    return (1);
}

// MLK-17
FT_TEST(test_math_vector3_dot_second_lock_denied)
{
    vector3 operands[2] = {vector3(2, 1, 1), vector3(1, 2, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.dot(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0.0, failed);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    const auto result = left.dot(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_DOUBLE_EQ(6, result);
    return (1);
}

// MLK-18
FT_TEST(test_math_vector3_dot_one_contention)
{
    vector3 operands[2] = {vector3(2, 1, 1), vector3(1, 2, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.dot(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    FT_ASSERT_DOUBLE_EQ(6, result);
    return (1);
}

// MLK-19
FT_TEST(test_math_vector3_cross_first_lock_denied)
{
    vector3 operands[2] = {vector3(2, 1, 1), vector3(1, 2, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.cross(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    const auto result = left.cross(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(-3, result.get_z());
    return (1);
}

// MLK-20
FT_TEST(test_math_vector3_cross_second_lock_denied)
{
    vector3 operands[2] = {vector3(2, 1, 1), vector3(1, 2, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.cross(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    const auto result = left.cross(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(-3, result.get_z());
    return (1);
}

// MLK-21
FT_TEST(test_math_vector3_cross_one_contention)
{
    vector3 operands[2] = {vector3(2, 1, 1), vector3(1, 2, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.cross(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(-3, result.get_z());
    return (1);
}

// MLK-22
FT_TEST(test_math_vector4_add_first_lock_denied)
{
    vector4 operands[2] = {vector4(2, 1, 1, 2), vector4(1, 2, 2, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.add(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(4, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    const auto result = left.add(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(3, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(3, result.get_z());
    FT_ASSERT_DOUBLE_EQ(6, result.get_w());
    return (1);
}

// MLK-23
FT_TEST(test_math_vector4_add_second_lock_denied)
{
    vector4 operands[2] = {vector4(2, 1, 1, 2), vector4(1, 2, 2, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.add(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(4, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    const auto result = left.add(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(3, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(3, result.get_z());
    FT_ASSERT_DOUBLE_EQ(6, result.get_w());
    return (1);
}

// MLK-24
FT_TEST(test_math_vector4_add_one_contention)
{
    vector4 operands[2] = {vector4(2, 1, 1, 2), vector4(1, 2, 2, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.add(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(4, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(3, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(3, result.get_z());
    FT_ASSERT_DOUBLE_EQ(6, result.get_w());
    return (1);
}

// MLK-25
FT_TEST(test_math_vector4_subtract_first_lock_denied)
{
    vector4 operands[2] = {vector4(2, 1, 1, 2), vector4(1, 2, 2, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.subtract(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(4, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    const auto result = left.subtract(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(-1, result.get_x());
    FT_ASSERT_DOUBLE_EQ(1, result.get_y());
    FT_ASSERT_DOUBLE_EQ(1, result.get_z());
    FT_ASSERT_DOUBLE_EQ(2, result.get_w());
    return (1);
}

// MLK-26
FT_TEST(test_math_vector4_subtract_second_lock_denied)
{
    vector4 operands[2] = {vector4(2, 1, 1, 2), vector4(1, 2, 2, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.subtract(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(4, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    const auto result = left.subtract(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(-1, result.get_x());
    FT_ASSERT_DOUBLE_EQ(1, result.get_y());
    FT_ASSERT_DOUBLE_EQ(1, result.get_z());
    FT_ASSERT_DOUBLE_EQ(2, result.get_w());
    return (1);
}

// MLK-27
FT_TEST(test_math_vector4_subtract_one_contention)
{
    vector4 operands[2] = {vector4(2, 1, 1, 2), vector4(1, 2, 2, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.subtract(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(4, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(-1, result.get_x());
    FT_ASSERT_DOUBLE_EQ(1, result.get_y());
    FT_ASSERT_DOUBLE_EQ(1, result.get_z());
    FT_ASSERT_DOUBLE_EQ(2, result.get_w());
    return (1);
}

// MLK-28
FT_TEST(test_math_vector4_dot_first_lock_denied)
{
    vector4 operands[2] = {vector4(2, 1, 1, 2), vector4(1, 2, 2, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.dot(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0.0, failed);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(4, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    const auto result = left.dot(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_DOUBLE_EQ(14, result);
    return (1);
}

// MLK-29
FT_TEST(test_math_vector4_dot_second_lock_denied)
{
    vector4 operands[2] = {vector4(2, 1, 1, 2), vector4(1, 2, 2, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.dot(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0.0, failed);
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(4, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    const auto result = left.dot(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_DOUBLE_EQ(14, result);
    return (1);
}

// MLK-30
FT_TEST(test_math_vector4_dot_one_contention)
{
    vector4 operands[2] = {vector4(2, 1, 1, 2), vector4(1, 2, 2, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.dot(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, left.get_x());
    FT_ASSERT_DOUBLE_EQ(2, left.get_y());
    FT_ASSERT_DOUBLE_EQ(2, left.get_z());
    FT_ASSERT_DOUBLE_EQ(4, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, right.get_x());
    FT_ASSERT_DOUBLE_EQ(1, right.get_y());
    FT_ASSERT_DOUBLE_EQ(1, right.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    FT_ASSERT_DOUBLE_EQ(14, result);
    return (1);
}

// MLK-31
FT_TEST(test_math_matrix2_multiply_first_lock_denied)
{
    matrix2 operands[2] = {matrix2(3, 0, 0, 3), matrix2(2, 0, 0, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.multiply(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, left._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[1][1]);
    const auto result = left.multiply(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(6, result._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[1][1]);
    return (1);
}

// MLK-32
FT_TEST(test_math_matrix2_multiply_second_lock_denied)
{
    matrix2 operands[2] = {matrix2(3, 0, 0, 3), matrix2(2, 0, 0, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.multiply(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, left._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[1][1]);
    const auto result = left.multiply(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(6, result._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[1][1]);
    return (1);
}

// MLK-33
FT_TEST(test_math_matrix2_multiply_one_contention)
{
    matrix2 operands[2] = {matrix2(3, 0, 0, 3), matrix2(2, 0, 0, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.multiply(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(2, left._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[1][1]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(6, result._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[1][1]);
    return (1);
}

// MLK-34
FT_TEST(test_math_matrix3_multiply_first_lock_denied)
{
    matrix3 operands[2] = {matrix3(3, 0, 0, 0, 3, 0, 0, 0, 3), matrix3(2, 0, 0, 0, 2, 0, 0, 0, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.multiply(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, left._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[2][2]);
    const auto result = left.multiply(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(6, result._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[2][2]);
    return (1);
}

// MLK-35
FT_TEST(test_math_matrix3_multiply_second_lock_denied)
{
    matrix3 operands[2] = {matrix3(3, 0, 0, 0, 3, 0, 0, 0, 3), matrix3(2, 0, 0, 0, 2, 0, 0, 0, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.multiply(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, left._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[2][2]);
    const auto result = left.multiply(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(6, result._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[2][2]);
    return (1);
}

// MLK-36
FT_TEST(test_math_matrix3_multiply_one_contention)
{
    matrix3 operands[2] = {matrix3(3, 0, 0, 0, 3, 0, 0, 0, 3), matrix3(2, 0, 0, 0, 2, 0, 0, 0, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.multiply(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(2, left._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[2][2]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(6, result._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[2][2]);
    return (1);
}

// MLK-37
FT_TEST(test_math_matrix4_multiply_first_lock_denied)
{
    matrix4 operands[2] = {matrix4(3, 0, 0, 0, 0, 3, 0, 0, 0, 0, 3, 0, 0, 0, 0, 3), matrix4(2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.multiply(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, left._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[3][3]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[3][3]);
    const auto result = left.multiply(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(6, result._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[3][3]);
    return (1);
}

// MLK-38
FT_TEST(test_math_matrix4_multiply_second_lock_denied)
{
    matrix4 operands[2] = {matrix4(3, 0, 0, 0, 0, 3, 0, 0, 0, 0, 3, 0, 0, 0, 0, 3), matrix4(2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.multiply(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, left._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[3][3]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[3][3]);
    const auto result = left.multiply(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(6, result._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[3][3]);
    return (1);
}

// MLK-39
FT_TEST(test_math_matrix4_multiply_one_contention)
{
    matrix4 operands[2] = {matrix4(3, 0, 0, 0, 0, 3, 0, 0, 0, 0, 3, 0, 0, 0, 0, 3), matrix4(2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.multiply(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(2, left._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, left._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(2, left._m[3][3]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, right._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(3, right._m[3][3]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(6, result._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(6, result._m[3][3]);
    return (1);
}

// MLK-40
FT_TEST(test_math_quaternion_add_first_lock_denied)
{
    quaternion operands[2] = {quaternion(2, 0, 0, 0), quaternion(1, 2, 3, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.add(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, left.get_x());
    FT_ASSERT_DOUBLE_EQ(3, left.get_y());
    FT_ASSERT_DOUBLE_EQ(4, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    FT_ASSERT_DOUBLE_EQ(0, right.get_x());
    FT_ASSERT_DOUBLE_EQ(0, right.get_y());
    FT_ASSERT_DOUBLE_EQ(0, right.get_z());
    const auto result = left.add(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(3, result.get_w());
    FT_ASSERT_DOUBLE_EQ(2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(4, result.get_z());
    return (1);
}

// MLK-41
FT_TEST(test_math_quaternion_add_second_lock_denied)
{
    quaternion operands[2] = {quaternion(2, 0, 0, 0), quaternion(1, 2, 3, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.add(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, left.get_x());
    FT_ASSERT_DOUBLE_EQ(3, left.get_y());
    FT_ASSERT_DOUBLE_EQ(4, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    FT_ASSERT_DOUBLE_EQ(0, right.get_x());
    FT_ASSERT_DOUBLE_EQ(0, right.get_y());
    FT_ASSERT_DOUBLE_EQ(0, right.get_z());
    const auto result = left.add(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(3, result.get_w());
    FT_ASSERT_DOUBLE_EQ(2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(4, result.get_z());
    return (1);
}

// MLK-42
FT_TEST(test_math_quaternion_add_one_contention)
{
    quaternion operands[2] = {quaternion(2, 0, 0, 0), quaternion(1, 2, 3, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.add(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, left.get_x());
    FT_ASSERT_DOUBLE_EQ(3, left.get_y());
    FT_ASSERT_DOUBLE_EQ(4, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    FT_ASSERT_DOUBLE_EQ(0, right.get_x());
    FT_ASSERT_DOUBLE_EQ(0, right.get_y());
    FT_ASSERT_DOUBLE_EQ(0, right.get_z());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(3, result.get_w());
    FT_ASSERT_DOUBLE_EQ(2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(3, result.get_y());
    FT_ASSERT_DOUBLE_EQ(4, result.get_z());
    return (1);
}

// MLK-43
FT_TEST(test_math_quaternion_multiply_first_lock_denied)
{
    quaternion operands[2] = {quaternion(2, 0, 0, 0), quaternion(1, 2, 3, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, right._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.multiply(right);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, left.get_x());
    FT_ASSERT_DOUBLE_EQ(3, left.get_y());
    FT_ASSERT_DOUBLE_EQ(4, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    FT_ASSERT_DOUBLE_EQ(0, right.get_x());
    FT_ASSERT_DOUBLE_EQ(0, right.get_y());
    FT_ASSERT_DOUBLE_EQ(0, right.get_z());
    const auto result = left.multiply(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, result.get_w());
    FT_ASSERT_DOUBLE_EQ(4, result.get_x());
    FT_ASSERT_DOUBLE_EQ(6, result.get_y());
    FT_ASSERT_DOUBLE_EQ(8, result.get_z());
    return (1);
}

// MLK-44
FT_TEST(test_math_quaternion_multiply_second_lock_denied)
{
    quaternion operands[2] = {quaternion(2, 0, 0, 0), quaternion(1, 2, 3, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_INTERNAL);
    const auto failed = left.multiply(right);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, left.get_x());
    FT_ASSERT_DOUBLE_EQ(3, left.get_y());
    FT_ASSERT_DOUBLE_EQ(4, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    FT_ASSERT_DOUBLE_EQ(0, right.get_x());
    FT_ASSERT_DOUBLE_EQ(0, right.get_y());
    FT_ASSERT_DOUBLE_EQ(0, right.get_z());
    const auto result = left.multiply(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, result.get_w());
    FT_ASSERT_DOUBLE_EQ(4, result.get_x());
    FT_ASSERT_DOUBLE_EQ(6, result.get_y());
    FT_ASSERT_DOUBLE_EQ(8, result.get_z());
    return (1);
}

// MLK-45
FT_TEST(test_math_quaternion_multiply_one_contention)
{
    quaternion operands[2] = {quaternion(2, 0, 0, 0), quaternion(1, 2, 3, 4)};
    auto &left = operands[1];
    auto &right = operands[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT(left._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    FT_ASSERT(right._mutex);
    math_lock_trace trace(right._mutex, left._mutex, left._mutex,
        FT_ERR_MUTEX_ALREADY_LOCKED);
    const auto result = left.multiply(right);
    FT_ASSERT(trace.matches("aAb1aAbB21"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(0U, left._mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, right._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, left.get_w());
    FT_ASSERT_DOUBLE_EQ(2, left.get_x());
    FT_ASSERT_DOUBLE_EQ(3, left.get_y());
    FT_ASSERT_DOUBLE_EQ(4, left.get_z());
    FT_ASSERT_DOUBLE_EQ(2, right.get_w());
    FT_ASSERT_DOUBLE_EQ(0, right.get_x());
    FT_ASSERT_DOUBLE_EQ(0, right.get_y());
    FT_ASSERT_DOUBLE_EQ(0, right.get_z());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, result.get_w());
    FT_ASSERT_DOUBLE_EQ(4, result.get_x());
    FT_ASSERT_DOUBLE_EQ(6, result.get_y());
    FT_ASSERT_DOUBLE_EQ(8, result.get_z());
    return (1);
}
