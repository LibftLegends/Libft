#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/math.hpp"
#include "test_math_lock_trace.hpp"
#include <cmath>

#include "../../Modules/Math/ft_dual_number.hpp"
#include "../../Modules/Template/move.hpp"
#include <memory>

namespace
{
int32_t check_proxy_conversion(const ft_dual_number_proxy &proxy,
    int32_t error, double expected, double slope)
{
    FT_ASSERT_EQ(error, proxy.get_error());
    ft_dual_number *raw = proxy;
    std::unique_ptr<ft_dual_number> value(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(error, value->get_error());
    FT_ASSERT_DOUBLE_EQ(expected, value->value());
    FT_ASSERT_DOUBLE_EQ(slope, value->derivative());
    return (1);
}
}

// MATH-DP-01
FT_TEST(test_math_dual_proxy_default)
{
    ft_dual_number_proxy proxy;
    FT_ASSERT_EQ(1, check_proxy_conversion(proxy, FT_ERR_SUCCESS, 0, 0));
    return (1);
}

// MATH-DP-02
FT_TEST(test_math_dual_proxy_error)
{
    ft_dual_number_proxy proxy(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(1, check_proxy_conversion(proxy, FT_ERR_INVALID_ARGUMENT, 0, 0));
    return (1);
}

// MATH-DP-03
FT_TEST(test_math_dual_proxy_value_with_error)
{
    ft_dual_number input(2, 3);
    ft_dual_number_proxy proxy(input, FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(1, check_proxy_conversion(proxy, FT_ERR_INVALID_ARGUMENT, 2, 3));
    return (1);
}

// MATH-DP-04
FT_TEST(test_math_dual_proxy_copy)
{
    ft_dual_number input(2, 3);
    ft_dual_number_proxy proxy(input, FT_ERR_SUCCESS);
    ft_dual_number_proxy copy(proxy);
    FT_ASSERT_EQ(1, check_proxy_conversion(copy, FT_ERR_SUCCESS, 2, 3));
    FT_ASSERT_EQ(1, check_proxy_conversion(proxy, FT_ERR_SUCCESS, 2, 3));
    return (1);
}

// MATH-DP-05
FT_TEST(test_math_dual_proxy_copy_error)
{
    ft_dual_number_proxy proxy(FT_ERR_INVALID_ARGUMENT);
    ft_dual_number_proxy copy(proxy);
    FT_ASSERT_EQ(1, check_proxy_conversion(copy, FT_ERR_INVALID_ARGUMENT, 0, 0));
    FT_ASSERT_EQ(1, check_proxy_conversion(proxy, FT_ERR_INVALID_ARGUMENT, 0, 0));
    return (1);
}

// MATH-DP-06
FT_TEST(test_math_dual_proxy_move_error)
{
    ft_dual_number input(2, 3);
    ft_dual_number_proxy proxy(input, FT_ERR_INVALID_ARGUMENT);
    ft_dual_number_proxy moved(ft_move(proxy));
    FT_ASSERT_EQ(1, check_proxy_conversion(moved, FT_ERR_INVALID_ARGUMENT, 2, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
    return (1);
}

// MATH-DP-07
FT_TEST(test_math_dual_proxy_add)
{
    ft_dual_number input(2, 3);
    ft_dual_number_proxy proxy(input, FT_ERR_SUCCESS);
    ft_dual_number other(5, 7);
    const auto result = proxy + other;
    FT_ASSERT_EQ(1, check_proxy_conversion(result, FT_ERR_SUCCESS, 7, 10));
    return (1);
}

// MATH-DP-11
FT_TEST(test_math_dual_proxy_add_propagates)
{
    ft_dual_number_proxy proxy(FT_ERR_INVALID_ARGUMENT);
    ft_dual_number other(5, 7);
    const auto result = proxy + other;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result.get_error());
    return (1);
}

// MATH-DP-08
FT_TEST(test_math_dual_proxy_subtract)
{
    ft_dual_number input(5, 7);
    ft_dual_number_proxy proxy(input, FT_ERR_SUCCESS);
    ft_dual_number other(2, 3);
    const auto result = proxy - other;
    FT_ASSERT_EQ(1, check_proxy_conversion(result, FT_ERR_SUCCESS, 3, 4));
    return (1);
}

// MATH-DP-12
FT_TEST(test_math_dual_proxy_subtract_propagates)
{
    ft_dual_number_proxy proxy(FT_ERR_INVALID_ARGUMENT);
    ft_dual_number other(2, 3);
    const auto result = proxy - other;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result.get_error());
    return (1);
}

// MATH-DP-09
FT_TEST(test_math_dual_proxy_multiply)
{
    ft_dual_number input(2, 3);
    ft_dual_number_proxy proxy(input, FT_ERR_SUCCESS);
    ft_dual_number other(5, 7);
    const auto result = proxy * other;
    FT_ASSERT_EQ(1, check_proxy_conversion(result, FT_ERR_SUCCESS, 10, 29));
    return (1);
}

// MATH-DP-13
FT_TEST(test_math_dual_proxy_multiply_propagates)
{
    ft_dual_number_proxy proxy(FT_ERR_INVALID_ARGUMENT);
    ft_dual_number other(5, 7);
    const auto result = proxy * other;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result.get_error());
    return (1);
}

// MATH-DP-10
FT_TEST(test_math_dual_proxy_divide)
{
    ft_dual_number input(6, 4);
    ft_dual_number_proxy proxy(input, FT_ERR_SUCCESS);
    ft_dual_number other(2, 1);
    const auto result = proxy / other;
    FT_ASSERT_EQ(1, check_proxy_conversion(result, FT_ERR_SUCCESS, 3, 0.5));
    return (1);
}

// MATH-DP-14
FT_TEST(test_math_dual_proxy_divide_propagates)
{
    ft_dual_number_proxy proxy(FT_ERR_INVALID_ARGUMENT);
    ft_dual_number other(2, 1);
    const auto result = proxy / other;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result.get_error());
    return (1);
}

// MATH-DP-16
FT_TEST(test_math_dual_proxy_move_live)
{
    ft_dual_number input(2, 3);
    ft_dual_number_proxy proxy(input, FT_ERR_SUCCESS);
    ft_dual_number_proxy moved(ft_move(proxy));
    FT_ASSERT_EQ(1, check_proxy_conversion(moved, FT_ERR_SUCCESS, 2, 3));
    FT_ASSERT_EQ(1, check_proxy_conversion(proxy, FT_ERR_SUCCESS, 0, 0));
    return (1);
}

// MATH-DP-17
FT_TEST(test_math_dual_proxy_value_denied)
{
    ft_dual_number input(2, 3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.enable_thread_safety());
    FT_ASSERT(input._mutex);
    const auto *mutex = input._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    ft_dual_number_proxy failed(input, FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, failed.get_error());
    FT_ASSERT(input._mutex == mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, input._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, input.value());
    FT_ASSERT_DOUBLE_EQ(3, input.derivative());
    ft_dual_number_proxy retry(input, FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(1, check_proxy_conversion(retry, FT_ERR_INVALID_ARGUMENT, 2, 3));
    return (1);
}

// MATH-DP-18
FT_TEST(test_math_dual_proxy_copy_denied)
{
    ft_dual_number input(2, 3);
    ft_dual_number_proxy proxy(input, FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy._value.enable_thread_safety());
    FT_ASSERT(proxy._value._mutex);
    const auto *mutex = proxy._value._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    ft_dual_number_proxy failed(proxy);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, failed.get_error());
    FT_ASSERT(proxy._value._mutex == mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, proxy._value._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, proxy._value.value());
    FT_ASSERT_DOUBLE_EQ(3, proxy._value.derivative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
    ft_dual_number_proxy retry(proxy);
    FT_ASSERT_EQ(1, check_proxy_conversion(retry, FT_ERR_SUCCESS, 2, 3));
    return (1);
}

// MATH-DP-19
FT_TEST(test_math_dual_proxy_move_denied)
{
    ft_dual_number input(2, 3);
    ft_dual_number_proxy proxy(input, FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy._value.enable_thread_safety());
    FT_ASSERT(proxy._value._mutex);
    const auto *mutex = proxy._value._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    ft_dual_number_proxy failed(ft_move(proxy));
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, failed.get_error());
    FT_ASSERT(proxy._value._mutex == mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, proxy._value._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2, proxy._value.value());
    FT_ASSERT_DOUBLE_EQ(3, proxy._value.derivative());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, proxy.get_error());
    ft_dual_number_proxy retry(ft_move(proxy));
    FT_ASSERT_EQ(1, check_proxy_conversion(retry, FT_ERR_INVALID_ARGUMENT, 2, 3));
    return (1);
}
