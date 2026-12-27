#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/math.hpp"
#include "test_math_lock_trace.hpp"
#include <cmath>


// MLK-46
FT_TEST(test_math_vector2_get_x_lock_denied)
{
    vector2 owner(1, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.get_x();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    const auto result = owner.get_x();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(1, result);
    return (1);
}

// MLK-47
FT_TEST(test_math_vector2_get_y_lock_denied)
{
    vector2 owner(1, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.get_y();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    const auto result = owner.get_y();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(2, result);
    return (1);
}

// MLK-48
FT_TEST(test_math_vector2_length_lock_denied)
{
    vector2 owner(1, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.length();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    const auto result = owner.length();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(std::sqrt(5.0), result);
    return (1);
}

// MLK-49
FT_TEST(test_math_vector2_normalize_lock_denied)
{
    vector2 owner(1, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.normalize();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    const auto result = owner.normalize();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1.0 / std::sqrt(5.0), result.get_x());
    FT_ASSERT_DOUBLE_EQ(2.0 / std::sqrt(5.0), result.get_y());
    return (1);
}

// MLK-50
FT_TEST(test_math_vector3_get_x_lock_denied)
{
    vector3 owner(1, 2, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.get_x();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    const auto result = owner.get_x();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(1, result);
    return (1);
}

// MLK-51
FT_TEST(test_math_vector3_get_y_lock_denied)
{
    vector3 owner(1, 2, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.get_y();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    const auto result = owner.get_y();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(2, result);
    return (1);
}

// MLK-52
FT_TEST(test_math_vector3_get_z_lock_denied)
{
    vector3 owner(1, 2, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.get_z();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    const auto result = owner.get_z();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(2, result);
    return (1);
}

// MLK-53
FT_TEST(test_math_vector3_length_lock_denied)
{
    vector3 owner(1, 2, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.length();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    const auto result = owner.length();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(std::sqrt(9.0), result);
    return (1);
}

// MLK-54
FT_TEST(test_math_vector3_normalize_lock_denied)
{
    vector3 owner(1, 2, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.normalize();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    const auto result = owner.normalize();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1.0 / std::sqrt(9.0), result.get_x());
    FT_ASSERT_DOUBLE_EQ(2.0 / std::sqrt(9.0), result.get_y());
    FT_ASSERT_DOUBLE_EQ(2.0 / std::sqrt(9.0), result.get_z());
    return (1);
}

// MLK-55
FT_TEST(test_math_vector4_get_y_lock_denied)
{
    vector4 owner(1, 2, 2, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.get_y();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_w());
    const auto result = owner.get_y();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(2, result);
    return (1);
}

// MLK-56
FT_TEST(test_math_vector4_get_z_lock_denied)
{
    vector4 owner(1, 2, 2, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.get_z();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_w());
    const auto result = owner.get_z();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(2, result);
    return (1);
}

// MLK-57
FT_TEST(test_math_vector4_get_w_lock_denied)
{
    vector4 owner(1, 2, 2, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.get_w();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_w());
    const auto result = owner.get_w();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(4, result);
    return (1);
}

// MLK-58
FT_TEST(test_math_vector4_length_lock_denied)
{
    vector4 owner(1, 2, 2, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.length();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_w());
    const auto result = owner.length();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(std::sqrt(25.0), result);
    return (1);
}

// MLK-59
FT_TEST(test_math_vector4_normalize_lock_denied)
{
    vector4 owner(1, 2, 2, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.normalize();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_w());
    const auto result = owner.normalize();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1.0 / std::sqrt(25.0), result.get_x());
    FT_ASSERT_DOUBLE_EQ(2.0 / std::sqrt(25.0), result.get_y());
    FT_ASSERT_DOUBLE_EQ(2.0 / std::sqrt(25.0), result.get_z());
    FT_ASSERT_DOUBLE_EQ(4.0 / std::sqrt(25.0), result.get_w());
    return (1);
}

// MLK-60
FT_TEST(test_math_vector3_get_components_lock_denied)
{
    vector3 owner(1, 2, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    double x = -7;
    double y = -8;
    double z = -9;
    const auto failed = owner.get_components(x, y, z);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_INTERNAL, failed);
    FT_ASSERT_DOUBLE_EQ(-7, x);
    FT_ASSERT_DOUBLE_EQ(-8, y);
    FT_ASSERT_DOUBLE_EQ(-9, z);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_z());
    const auto result = owner.get_components(x, y, z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_DOUBLE_EQ(1, x);
    FT_ASSERT_DOUBLE_EQ(2, y);
    FT_ASSERT_DOUBLE_EQ(2, z);
    return (1);
}

// MLK-61
FT_TEST(test_math_quaternion_get_w_lock_denied)
{
    quaternion owner(1, 2, 2, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.get_w();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_z());
    const auto result = owner.get_w();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(1, result);
    return (1);
}

// MLK-62
FT_TEST(test_math_quaternion_get_x_lock_denied)
{
    quaternion owner(1, 2, 2, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.get_x();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_z());
    const auto result = owner.get_x();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(2, result);
    return (1);
}

// MLK-63
FT_TEST(test_math_quaternion_get_y_lock_denied)
{
    quaternion owner(1, 2, 2, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.get_y();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_z());
    const auto result = owner.get_y();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(2, result);
    return (1);
}

// MLK-64
FT_TEST(test_math_quaternion_get_z_lock_denied)
{
    quaternion owner(1, 2, 2, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.get_z();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_z());
    const auto result = owner.get_z();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(4, result);
    return (1);
}

// MLK-65
FT_TEST(test_math_quaternion_conjugate_lock_denied)
{
    quaternion owner(1, 2, 2, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.conjugate();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_z());
    const auto result = owner.conjugate();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, result.get_w());
    FT_ASSERT_DOUBLE_EQ(-2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(-2, result.get_y());
    FT_ASSERT_DOUBLE_EQ(-4, result.get_z());
    return (1);
}

// MLK-66
FT_TEST(test_math_quaternion_length_lock_denied)
{
    quaternion owner(1, 2, 2, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.length();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(0, failed);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_z());
    const auto result = owner.length();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_DOUBLE_EQ(std::sqrt(25.0), result);
    return (1);
}

// MLK-67
FT_TEST(test_math_quaternion_normalize_lock_denied)
{
    quaternion owner(1, 2, 2, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.normalize();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(2, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4, owner.get_z());
    const auto result = owner.normalize();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1.0 / std::sqrt(25.0), result.get_w());
    FT_ASSERT_DOUBLE_EQ(2.0 / std::sqrt(25.0), result.get_x());
    FT_ASSERT_DOUBLE_EQ(2.0 / std::sqrt(25.0), result.get_y());
    FT_ASSERT_DOUBLE_EQ(4.0 / std::sqrt(25.0), result.get_z());
    return (1);
}

// MLK-68
FT_TEST(test_math_matrix2_invert_lock_denied)
{
    matrix2 owner(2, 0, 0, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.invert();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    const auto result = owner.invert();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.5, result._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(0.5, result._m[1][1]);
    return (1);
}

// MLK-69
FT_TEST(test_math_matrix2_transform_snapshot_denied)
{
    matrix2 owner(2, 0, 0, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    vector2 input(1, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.enable_thread_safety());
    FT_ASSERT(input._mutex);
    math_lock_trace trace(input._mutex, owner._mutex, input._mutex);
    const auto failed = owner.transform(input);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_INTERNAL, input.get_error());
    FT_ASSERT_EQ(0U, input._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, input.get_x());
    FT_ASSERT_DOUBLE_EQ(2, input.get_y());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    const auto result = owner.transform(input);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(4, result.get_y());
    return (1);
}

// MLK-70
FT_TEST(test_math_matrix2_transform_lock_denied)
{
    matrix2 owner(2, 0, 0, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    vector2 input(1, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.enable_thread_safety());
    FT_ASSERT(input._mutex);
    math_lock_trace trace(input._mutex, owner._mutex, owner._mutex);
    const auto failed = owner.transform(input);
    FT_ASSERT(trace.matches("aA1b"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.get_error());
    FT_ASSERT_EQ(0U, input._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, input.get_x());
    FT_ASSERT_DOUBLE_EQ(2, input.get_y());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    const auto result = owner.transform(input);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(4, result.get_y());
    return (1);
}

// MLK-71
FT_TEST(test_math_matrix3_invert_lock_denied)
{
    matrix3 owner(2, 0, 0, 0, 2, 0, 0, 0, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.invert();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[2][2]);
    const auto result = owner.invert();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.5, result._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(0.5, result._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(0.5, result._m[2][2]);
    return (1);
}

// MLK-72
FT_TEST(test_math_matrix3_transform_snapshot_denied)
{
    matrix3 owner(2, 0, 0, 0, 2, 0, 0, 0, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    vector3 input(1, 2, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.enable_thread_safety());
    FT_ASSERT(input._mutex);
    math_lock_trace trace(input._mutex, owner._mutex, input._mutex);
    const auto failed = owner.transform(input);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_INTERNAL, input.get_error());
    FT_ASSERT_EQ(0U, input._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, input.get_x());
    FT_ASSERT_DOUBLE_EQ(2, input.get_y());
    FT_ASSERT_DOUBLE_EQ(2, input.get_z());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[2][2]);
    const auto result = owner.transform(input);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(4, result.get_y());
    FT_ASSERT_DOUBLE_EQ(4, result.get_z());
    return (1);
}

// MLK-73
FT_TEST(test_math_matrix3_transform_lock_denied)
{
    matrix3 owner(2, 0, 0, 0, 2, 0, 0, 0, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    vector3 input(1, 2, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.enable_thread_safety());
    FT_ASSERT(input._mutex);
    math_lock_trace trace(input._mutex, owner._mutex, owner._mutex);
    const auto failed = owner.transform(input);
    FT_ASSERT(trace.matches("aA1b"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.get_error());
    FT_ASSERT_EQ(0U, input._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, input.get_x());
    FT_ASSERT_DOUBLE_EQ(2, input.get_y());
    FT_ASSERT_DOUBLE_EQ(2, input.get_z());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[2][2]);
    const auto result = owner.transform(input);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(4, result.get_y());
    FT_ASSERT_DOUBLE_EQ(4, result.get_z());
    return (1);
}

// MLK-74
FT_TEST(test_math_matrix4_invert_lock_denied)
{
    matrix4 owner(2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto failed = owner.invert();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[3][3]);
    const auto result = owner.invert();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.5, result._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(0.5, result._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(0.5, result._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, result._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(0.5, result._m[3][3]);
    return (1);
}

// MLK-75
FT_TEST(test_math_matrix4_transform_lock_denied)
{
    matrix4 owner(2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    vector4 input(1, 2, 2, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.enable_thread_safety());
    FT_ASSERT(input._mutex);
    math_lock_trace trace(input._mutex, owner._mutex, owner._mutex);
    const auto failed = owner.transform(input);
    FT_ASSERT(trace.matches("aA1b"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.get_error());
    FT_ASSERT_EQ(0U, input._mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, input.get_x());
    FT_ASSERT_DOUBLE_EQ(2, input.get_y());
    FT_ASSERT_DOUBLE_EQ(2, input.get_z());
    FT_ASSERT_DOUBLE_EQ(4, input.get_w());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, failed._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0, owner._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(2, owner._m[3][3]);
    const auto result = owner.transform(input);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, result.get_x());
    FT_ASSERT_DOUBLE_EQ(4, result.get_y());
    FT_ASSERT_DOUBLE_EQ(4, result.get_z());
    FT_ASSERT_DOUBLE_EQ(8, result.get_w());
    return (1);
}
