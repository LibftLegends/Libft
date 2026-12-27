#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CPP_class/class_big_number.hpp"

// BNLK-01
FT_TEST(test_cpp_number_sum_lock_1)
{
    ft_big_number values[2];
    ft_big_number &right = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number &left = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    math_lock_trace trace(right._mutex, left._mutex, right._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    auto failed = left + right;
    const auto diagnostic = left.get_error();
    trace.stop();
    FT_ASSERT(!left._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!right._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed.get_error());
    FT_ASSERT_EQ(0, std::strcmp(failed._value.c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "25"));
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "7"));
    auto retry = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "32"));
    return (1);
}

// BNLK-02
FT_TEST(test_cpp_number_sum_lock_2)
{
    ft_big_number values[2];
    ft_big_number &right = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number &left = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    math_lock_trace trace(right._mutex, left._mutex, left._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    auto failed = left + right;
    const auto diagnostic = left.get_error();
    trace.stop();
    FT_ASSERT(!left._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!right._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed.get_error());
    FT_ASSERT_EQ(0, std::strcmp(failed._value.c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "25"));
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "7"));
    auto retry = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "32"));
    return (1);
}

// BNLK-03
FT_TEST(test_cpp_number_sum_alias)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    math_lock_trace trace(value._mutex, ft_nullptr, ft_nullptr);
    auto answer = value + value;
    trace.stop();
    FT_ASSERT(trace.matches("aA1"));
    FT_ASSERT(!value._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer.get_error());
    FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "14"));
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BNLK-04
FT_TEST(test_cpp_number_difference_lock_1)
{
    ft_big_number values[2];
    ft_big_number &right = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number &left = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    math_lock_trace trace(right._mutex, left._mutex, right._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    auto failed = left - right;
    const auto diagnostic = left.get_error();
    trace.stop();
    FT_ASSERT(!left._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!right._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed.get_error());
    FT_ASSERT_EQ(0, std::strcmp(failed._value.c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "25"));
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "7"));
    auto retry = left - right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "18"));
    return (1);
}

// BNLK-05
FT_TEST(test_cpp_number_difference_lock_2)
{
    ft_big_number values[2];
    ft_big_number &right = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number &left = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    math_lock_trace trace(right._mutex, left._mutex, left._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    auto failed = left - right;
    const auto diagnostic = left.get_error();
    trace.stop();
    FT_ASSERT(!left._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!right._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed.get_error());
    FT_ASSERT_EQ(0, std::strcmp(failed._value.c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "25"));
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "7"));
    auto retry = left - right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "18"));
    return (1);
}

// BNLK-06
FT_TEST(test_cpp_number_difference_alias)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    math_lock_trace trace(value._mutex, ft_nullptr, ft_nullptr);
    auto answer = value - value;
    trace.stop();
    FT_ASSERT(trace.matches("aA1"));
    FT_ASSERT(!value._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer.get_error());
    FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BNLK-07
FT_TEST(test_cpp_number_product_lock_1)
{
    ft_big_number values[2];
    ft_big_number &right = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number &left = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    math_lock_trace trace(right._mutex, left._mutex, right._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    auto failed = left * right;
    const auto diagnostic = left.get_error();
    trace.stop();
    FT_ASSERT(!left._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!right._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed.get_error());
    FT_ASSERT_EQ(0, std::strcmp(failed._value.c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "25"));
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "7"));
    auto retry = left * right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "175"));
    return (1);
}

// BNLK-08
FT_TEST(test_cpp_number_product_lock_2)
{
    ft_big_number values[2];
    ft_big_number &right = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number &left = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    math_lock_trace trace(right._mutex, left._mutex, left._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    auto failed = left * right;
    const auto diagnostic = left.get_error();
    trace.stop();
    FT_ASSERT(!left._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!right._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed.get_error());
    FT_ASSERT_EQ(0, std::strcmp(failed._value.c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "25"));
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "7"));
    auto retry = left * right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "175"));
    return (1);
}

// BNLK-09
FT_TEST(test_cpp_number_product_alias)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    math_lock_trace trace(value._mutex, ft_nullptr, ft_nullptr);
    auto answer = value * value;
    trace.stop();
    FT_ASSERT(trace.matches("aA1"));
    FT_ASSERT(!value._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer.get_error());
    FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "49"));
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BNLK-10
FT_TEST(test_cpp_number_quotient_lock_1)
{
    ft_big_number values[2];
    ft_big_number &right = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number &left = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    math_lock_trace trace(right._mutex, left._mutex, right._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    auto failed = left / right;
    const auto diagnostic = left.get_error();
    trace.stop();
    FT_ASSERT(!left._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!right._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed.get_error());
    FT_ASSERT_EQ(0, std::strcmp(failed._value.c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "25"));
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "7"));
    auto retry = left / right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "3"));
    return (1);
}

// BNLK-11
FT_TEST(test_cpp_number_quotient_lock_2)
{
    ft_big_number values[2];
    ft_big_number &right = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number &left = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    math_lock_trace trace(right._mutex, left._mutex, left._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    auto failed = left / right;
    const auto diagnostic = left.get_error();
    trace.stop();
    FT_ASSERT(!left._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!right._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed.get_error());
    FT_ASSERT_EQ(0, std::strcmp(failed._value.c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "25"));
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "7"));
    auto retry = left / right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "3"));
    return (1);
}

// BNLK-12
FT_TEST(test_cpp_number_quotient_alias)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    math_lock_trace trace(value._mutex, ft_nullptr, ft_nullptr);
    auto answer = value / value;
    trace.stop();
    FT_ASSERT(trace.matches("aA1"));
    FT_ASSERT(!value._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer.get_error());
    FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "1"));
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BNLK-13
FT_TEST(test_cpp_number_remainder_lock_1)
{
    ft_big_number values[2];
    ft_big_number &right = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number &left = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    math_lock_trace trace(right._mutex, left._mutex, right._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    auto failed = left % right;
    const auto diagnostic = left.get_error();
    trace.stop();
    FT_ASSERT(!left._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!right._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed.get_error());
    FT_ASSERT_EQ(0, std::strcmp(failed._value.c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "25"));
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "7"));
    auto retry = left % right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "4"));
    return (1);
}

// BNLK-14
FT_TEST(test_cpp_number_remainder_lock_2)
{
    ft_big_number values[2];
    ft_big_number &right = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number &left = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.enable_thread_safety());
    math_lock_trace trace(right._mutex, left._mutex, left._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    auto failed = left % right;
    const auto diagnostic = left.get_error();
    trace.stop();
    FT_ASSERT(!left._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!right._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed.get_error());
    FT_ASSERT_EQ(0, std::strcmp(failed._value.c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "25"));
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "7"));
    auto retry = left % right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "4"));
    return (1);
}

// BNLK-15
FT_TEST(test_cpp_number_remainder_alias)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    math_lock_trace trace(value._mutex, ft_nullptr, ft_nullptr);
    auto answer = value % value;
    trace.stop();
    FT_ASSERT(trace.matches("aA1"));
    FT_ASSERT(!value._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer.get_error());
    FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// BNLK-16
FT_TEST(test_cpp_number_mod_pow_lock_16)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number values[2];
    ft_big_number &exponent = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number &modulus = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.enable_thread_safety());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    math_lock_trace trace(exponent._mutex, modulus._mutex, exponent._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED, 1U);
    auto *answer = base.mod_pow(exponent, modulus);
    const auto diagnostic = base.get_error();
    trace.stop();
    FT_ASSERT(answer != ft_nullptr);
    FT_ASSERT(!exponent._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!modulus._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, answer->_initialised_state);
    FT_ASSERT_EQ(0, std::strcmp((*answer).c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->destroy());
    delete answer;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    answer = base.mod_pow(exponent, modulus);
    FT_ASSERT(answer != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*answer).c_str(), "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->destroy());
    delete answer;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BNLK-17
FT_TEST(test_cpp_number_mod_pow_lock_17)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number values[2];
    ft_big_number &exponent = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number &modulus = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.enable_thread_safety());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    math_lock_trace trace(exponent._mutex, modulus._mutex, modulus._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED, 1U);
    auto *answer = base.mod_pow(exponent, modulus);
    const auto diagnostic = base.get_error();
    trace.stop();
    FT_ASSERT(answer != ft_nullptr);
    FT_ASSERT(!exponent._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!modulus._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, answer->_initialised_state);
    FT_ASSERT_EQ(0, std::strcmp((*answer).c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->destroy());
    delete answer;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    answer = base.mod_pow(exponent, modulus);
    FT_ASSERT(answer != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*answer).c_str(), "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->destroy());
    delete answer;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BNLK-18
FT_TEST(test_cpp_number_mod_pow_lock_18)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number values[2];
    ft_big_number &exponent = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number &modulus = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.enable_thread_safety());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    math_lock_trace trace(exponent._mutex, modulus._mutex, exponent._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED, 2U);
    auto *answer = base.mod_pow(exponent, modulus);
    const auto diagnostic = base.get_error();
    trace.stop();
    FT_ASSERT(answer != ft_nullptr);
    FT_ASSERT(!exponent._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!modulus._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("aAbBa21"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, answer->_initialised_state);
    FT_ASSERT_EQ(0, std::strcmp((*answer).c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->destroy());
    delete answer;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    answer = base.mod_pow(exponent, modulus);
    FT_ASSERT(answer != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*answer).c_str(), "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->destroy());
    delete answer;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BNLK-19
FT_TEST(test_cpp_number_mod_pow_lock_19)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number values[2];
    ft_big_number &exponent = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number &modulus = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.enable_thread_safety());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    math_lock_trace trace(exponent._mutex, modulus._mutex, modulus._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED, 2U);
    auto *answer = base.mod_pow(exponent, modulus);
    const auto diagnostic = base.get_error();
    trace.stop();
    FT_ASSERT(answer != ft_nullptr);
    FT_ASSERT(!exponent._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(!modulus._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("aAbBaA1b21"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, answer->_initialised_state);
    FT_ASSERT_EQ(0, std::strcmp((*answer).c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->destroy());
    delete answer;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    answer = base.mod_pow(exponent, modulus);
    FT_ASSERT(answer != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*answer).c_str(), "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->destroy());
    delete answer;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BNLK-20
FT_TEST(test_cpp_number_mod_pow_lock_20)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number values[2];
    ft_big_number &exponent = values[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number &modulus = values[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.enable_thread_safety());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    math_lock_trace trace(base._mutex, ft_nullptr, base._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED, 1U);
    auto *answer = base.mod_pow(exponent, modulus);
    const auto diagnostic = base.get_error();
    trace.stop();
    FT_ASSERT(answer != ft_nullptr);
    FT_ASSERT(!base._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, answer->_initialised_state);
    FT_ASSERT_EQ(0, std::strcmp((*answer).c_str(), "0"));
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(4U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->destroy());
    delete answer;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    answer = base.mod_pow(exponent, modulus);
    FT_ASSERT(answer != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*answer).c_str(), "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->destroy());
    delete answer;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BNLK-21
FT_TEST(test_cpp_number_mod_pow_lock_21)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number &modulus = exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.enable_thread_safety());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    math_lock_trace trace(exponent._mutex, ft_nullptr, ft_nullptr, FT_ERR_SYS_MUTEX_LOCK_FAILED, 1U);
    auto *answer = base.mod_pow(exponent, modulus);
    const auto diagnostic = base.get_error();
    trace.stop();
    FT_ASSERT(answer != ft_nullptr);
    FT_ASSERT(!exponent._mutex->is_owned_by_thread(pt_thread_self()));
    FT_ASSERT(trace.matches("aAaA1aA11"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, diagnostic);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, answer->_initialised_state);
    FT_ASSERT_EQ(0, std::strcmp((*answer).c_str(), "2"));
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "3"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, answer->destroy());
    delete answer;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
