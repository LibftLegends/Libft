#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CPP_class/class_big_number.hpp"

// BNAR-01
FT_TEST(test_cpp_arithmetic_checkpoint_1)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("0");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("12345678901234567890");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        {
            auto answer = left + right;
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, left.get_error());
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, answer.get_error());
            FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
            FT_ASSERT_EQ(FT_FALSE, answer._value.is_negative());
        }
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(21U, heap.control.request_bytes[0]);
    }
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "0"));
    FT_ASSERT_EQ(FT_FALSE, left.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "12345678901234567890"));
    FT_ASSERT_EQ(FT_FALSE, right.is_negative());
    auto retry = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "12345678901234567890"));
    FT_ASSERT_EQ(FT_FALSE, retry._value.is_negative());
    return (1);
}

// BNAR-02
FT_TEST(test_cpp_arithmetic_checkpoint_2)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("12345678901234567890");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("0");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        {
            auto answer = left + right;
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, left.get_error());
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, answer.get_error());
            FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
            FT_ASSERT_EQ(FT_FALSE, answer._value.is_negative());
        }
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(21U, heap.control.request_bytes[0]);
    }
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "12345678901234567890"));
    FT_ASSERT_EQ(FT_FALSE, left.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "0"));
    FT_ASSERT_EQ(FT_FALSE, right.is_negative());
    auto retry = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "12345678901234567890"));
    FT_ASSERT_EQ(FT_FALSE, retry._value.is_negative());
    return (1);
}

// BNAR-03
FT_TEST(test_cpp_arithmetic_checkpoint_3)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("-12345678901234567890");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("0");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        {
            auto answer = left - right;
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, left.get_error());
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, answer.get_error());
            FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
            FT_ASSERT_EQ(FT_FALSE, answer._value.is_negative());
        }
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(21U, heap.control.request_bytes[0]);
    }
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "12345678901234567890"));
    FT_ASSERT_EQ(FT_TRUE, left.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "0"));
    FT_ASSERT_EQ(FT_FALSE, right.is_negative());
    auto retry = left - right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "12345678901234567890"));
    FT_ASSERT_EQ(FT_TRUE, retry._value.is_negative());
    return (1);
}

// BNAR-04
FT_TEST(test_cpp_arithmetic_checkpoint_4)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("12345678901234567890");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        {
            auto answer = left * right;
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, left.get_error());
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, answer.get_error());
            FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
            FT_ASSERT_EQ(FT_FALSE, answer._value.is_negative());
        }
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(22U, heap.control.request_bytes[0]);
    }
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "12345678901234567890"));
    FT_ASSERT_EQ(FT_FALSE, left.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, right.is_negative());
    auto retry = left * right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "24691357802469135780"));
    FT_ASSERT_EQ(FT_FALSE, retry._value.is_negative());
    return (1);
}

// BNAR-05
FT_TEST(test_cpp_arithmetic_checkpoint_5)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("1");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("-12345678901234567890");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        {
            auto answer = left * right;
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, left.get_error());
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, answer.get_error());
            FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
            FT_ASSERT_EQ(FT_FALSE, answer._value.is_negative());
        }
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(21U, heap.control.request_bytes[0]);
    }
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "1"));
    FT_ASSERT_EQ(FT_FALSE, left.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "12345678901234567890"));
    FT_ASSERT_EQ(FT_TRUE, right.is_negative());
    auto retry = left * right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "12345678901234567890"));
    FT_ASSERT_EQ(FT_TRUE, retry._value.is_negative());
    return (1);
}

// BNAR-06
FT_TEST(test_cpp_arithmetic_checkpoint_6)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("10000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("10000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
        {
            auto answer = left * right;
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, left.get_error());
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, answer.get_error());
            FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
            FT_ASSERT_EQ(FT_FALSE, answer._value.is_negative());
        }
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(641U, heap.control.request_bytes[0]);
        FT_ASSERT_EQ(576U, heap.control.request_bytes[1]);
    }
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "10000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001"));
    FT_ASSERT_EQ(FT_FALSE, left.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "10000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001"));
    FT_ASSERT_EQ(FT_FALSE, right.is_negative());
    auto retry = left * right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "100000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000020000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001"));
    FT_ASSERT_EQ(FT_FALSE, retry._value.is_negative());
    return (1);
}

// BNAR-07
FT_TEST(test_cpp_arithmetic_checkpoint_7)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("12345678901234567890");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("12");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
        {
            auto answer = left / right;
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, left.get_error());
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, answer.get_error());
            FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
            FT_ASSERT_EQ(FT_FALSE, answer._value.is_negative());
        }
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(21U, heap.control.request_bytes[0]);
        FT_ASSERT_EQ(16U, heap.control.request_bytes[1]);
    }
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "12345678901234567890"));
    FT_ASSERT_EQ(FT_FALSE, left.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "12"));
    FT_ASSERT_EQ(FT_FALSE, right.is_negative());
    auto retry = left / right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "1028806575102880657"));
    FT_ASSERT_EQ(FT_FALSE, retry._value.is_negative());
    return (1);
}

// BNAR-08
FT_TEST(test_cpp_arithmetic_checkpoint_8)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("-12345678901234567890");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("12345678901234567891");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        {
            auto answer = left % right;
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, left.get_error());
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, answer.get_error());
            FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
            FT_ASSERT_EQ(FT_FALSE, answer._value.is_negative());
        }
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(21U, heap.control.request_bytes[0]);
    }
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "12345678901234567890"));
    FT_ASSERT_EQ(FT_TRUE, left.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "12345678901234567891"));
    FT_ASSERT_EQ(FT_FALSE, right.is_negative());
    auto retry = left % right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "12345678901234567890"));
    FT_ASSERT_EQ(FT_TRUE, retry._value.is_negative());
    return (1);
}

// BNAR-09
FT_TEST(test_cpp_arithmetic_checkpoint_9)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("100");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        {
            auto answer = left % right;
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, left.get_error());
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, answer.get_error());
            FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
            FT_ASSERT_EQ(FT_FALSE, answer._value.is_negative());
        }
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(16U, heap.control.request_bytes[0]);
    }
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "100"));
    FT_ASSERT_EQ(FT_FALSE, left.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "7"));
    FT_ASSERT_EQ(FT_FALSE, right.is_negative());
    auto retry = left % right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, retry._value.is_negative());
    return (1);
}

// BNAR-10
FT_TEST(test_cpp_arithmetic_checkpoint_10)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("-1234");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("1234");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        {
            auto answer = left / right;
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, left.get_error());
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, answer.get_error());
            FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
            FT_ASSERT_EQ(FT_FALSE, answer._value.is_negative());
        }
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(16U, heap.control.request_bytes[0]);
    }
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "1234"));
    FT_ASSERT_EQ(FT_TRUE, left.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "1234"));
    FT_ASSERT_EQ(FT_FALSE, right.is_negative());
    auto retry = left / right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "1"));
    FT_ASSERT_EQ(FT_TRUE, retry._value.is_negative());
    return (1);
}

// BNAR-11
FT_TEST(test_cpp_arithmetic_checkpoint_11)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("-1234");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("1234");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        {
            auto answer = left % right;
            FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
            FT_ASSERT_EQ(FT_ERR_SUCCESS, answer.get_error());
            FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
            FT_ASSERT_EQ(FT_FALSE, answer._value.is_negative());
        }
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    }
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "1234"));
    FT_ASSERT_EQ(FT_TRUE, left.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "1234"));
    FT_ASSERT_EQ(FT_FALSE, right.is_negative());
    return (1);
}

// BNAR-12
FT_TEST(test_cpp_arithmetic_checkpoint_12)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("-3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("10");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        {
            auto answer = left / right;
            FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
            FT_ASSERT_EQ(FT_ERR_SUCCESS, answer.get_error());
            FT_ASSERT_EQ(0, std::strcmp(answer._value.c_str(), "0"));
            FT_ASSERT_EQ(FT_FALSE, answer._value.is_negative());
        }
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    }
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "3"));
    FT_ASSERT_EQ(FT_TRUE, left.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "10"));
    FT_ASSERT_EQ(FT_FALSE, right.is_negative());
    return (1);
}

// BNAR-13
FT_TEST(test_cpp_arithmetic_checkpoint_13)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("-7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
        auto *result = base.mod_pow(exponent, modulus);
        FT_ASSERT(result != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, base.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
        FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
        FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
        delete result;
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
    }
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, base.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(FT_FALSE, exponent.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(FT_TRUE, modulus.is_negative());
    return (1);
}

// BNAR-14
FT_TEST(test_cpp_arithmetic_checkpoint_14)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("14");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        auto *result = base.mod_pow(exponent, modulus);
        FT_ASSERT(result != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
        FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
        FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
        delete result;
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(4U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
    }
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "14"));
    FT_ASSERT_EQ(FT_FALSE, base.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(FT_FALSE, exponent.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(FT_FALSE, modulus.is_negative());
    return (1);
}

// BNAR-15
FT_TEST(test_cpp_arithmetic_checkpoint_15)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
        auto *result = base.mod_pow(exponent, modulus);
        FT_ASSERT(result != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, base.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
        FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
        FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
        delete result;
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(3U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
        FT_ASSERT_EQ(16U, heap.control.denied_size);
    }
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, base.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(FT_FALSE, exponent.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(FT_FALSE, modulus.is_negative());
    auto *result = base.mod_pow(exponent, modulus);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "1"));
    FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// BNAR-16
FT_TEST(test_cpp_arithmetic_checkpoint_16)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(4U));
        auto *result = base.mod_pow(exponent, modulus);
        FT_ASSERT(result != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, base.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
        FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
        FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
        delete result;
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(4U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
        FT_ASSERT_EQ(16U, heap.control.denied_size);
    }
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, base.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(FT_FALSE, exponent.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(FT_FALSE, modulus.is_negative());
    auto *result = base.mod_pow(exponent, modulus);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "1"));
    FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// BNAR-17
FT_TEST(test_cpp_arithmetic_checkpoint_17)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(5U));
        auto *result = base.mod_pow(exponent, modulus);
        FT_ASSERT(result != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, base.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
        FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
        FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
        delete result;
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(5U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
        FT_ASSERT_EQ(16U, heap.control.denied_size);
    }
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, base.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(FT_FALSE, exponent.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(FT_FALSE, modulus.is_negative());
    auto *result = base.mod_pow(exponent, modulus);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "1"));
    FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// BNAR-18
FT_TEST(test_cpp_arithmetic_checkpoint_18)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(6U));
        auto *result = base.mod_pow(exponent, modulus);
        FT_ASSERT(result != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, base.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
        FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
        FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
        delete result;
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(6U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
        FT_ASSERT_EQ(16U, heap.control.denied_size);
    }
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, base.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(FT_FALSE, exponent.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(FT_FALSE, modulus.is_negative());
    auto *result = base.mod_pow(exponent, modulus);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "1"));
    FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// BNAR-19
FT_TEST(test_cpp_arithmetic_checkpoint_19)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(7U));
        auto *result = base.mod_pow(exponent, modulus);
        FT_ASSERT(result != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, base.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
        FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
        FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
        delete result;
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(7U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
        FT_ASSERT_EQ(16U, heap.control.denied_size);
    }
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, base.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(FT_FALSE, exponent.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(FT_FALSE, modulus.is_negative());
    auto *result = base.mod_pow(exponent, modulus);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "1"));
    FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// BNAR-20
FT_TEST(test_cpp_arithmetic_checkpoint_20)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(8U));
        auto *result = base.mod_pow(exponent, modulus);
        FT_ASSERT(result != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, base.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
        FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
        FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
        delete result;
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(8U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
        FT_ASSERT_EQ(16U, heap.control.denied_size);
    }
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, base.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(FT_FALSE, exponent.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(FT_FALSE, modulus.is_negative());
    auto *result = base.mod_pow(exponent, modulus);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "1"));
    FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// BNAR-21
FT_TEST(test_cpp_arithmetic_checkpoint_21)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(9U));
        auto *result = base.mod_pow(exponent, modulus);
        FT_ASSERT(result != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, base.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
        FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
        FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
        delete result;
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(9U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
        FT_ASSERT_EQ(16U, heap.control.denied_size);
    }
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, base.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(FT_FALSE, exponent.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(FT_FALSE, modulus.is_negative());
    auto *result = base.mod_pow(exponent, modulus);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "1"));
    FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// BNAR-22
FT_TEST(test_cpp_arithmetic_checkpoint_22)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("-2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("5");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(7U));
        auto *result = base.mod_pow(exponent, modulus);
        FT_ASSERT(result != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, base.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
        FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
        FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
        delete result;
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(7U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
        FT_ASSERT_EQ(16U, heap.control.denied_size);
    }
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(FT_TRUE, base.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "3"));
    FT_ASSERT_EQ(FT_FALSE, exponent.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "5"));
    FT_ASSERT_EQ(FT_FALSE, modulus.is_negative());
    auto *result = base.mod_pow(exponent, modulus);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// BNAR-23
FT_TEST(test_cpp_arithmetic_checkpoint_23)
{
    ft_big_number base;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    ft_big_number exponent;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(7U));
        auto *result = base.mod_pow(exponent, modulus);
        FT_ASSERT(result != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, base.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
        FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
        FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
        delete result;
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(7U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
        FT_ASSERT_EQ(16U, heap.control.denied_size);
    }
    FT_ASSERT_EQ(0, std::strcmp(base.c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, base.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(exponent.c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, exponent.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(modulus.c_str(), "7"));
    FT_ASSERT_EQ(FT_FALSE, modulus.is_negative());
    auto *result = base.mod_pow(exponent, modulus);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "4"));
    FT_ASSERT_EQ(FT_FALSE, (*result).is_negative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// BNAR-24
FT_TEST(test_cpp_arithmetic_checkpoint_24)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    operand.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.get_error());
    ft_big_number destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    auto first = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT_EQ(0, std::strcmp(first._value.c_str(), "5"));
    auto chained = first.operator+(operand);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chained.get_error());
    destination = chained;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());
    FT_ASSERT_EQ(0, std::strcmp(destination.c_str(), "7"));
    FT_ASSERT_EQ(FT_FALSE, destination.is_negative());
    return (1);
}

// BNAR-25
FT_TEST(test_cpp_arithmetic_checkpoint_25)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    operand.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.get_error());
    ft_big_number destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    auto first = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT_EQ(0, std::strcmp(first._value.c_str(), "5"));
    auto chained = first.operator-(operand);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chained.get_error());
    destination = chained;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());
    FT_ASSERT_EQ(0, std::strcmp(destination.c_str(), "3"));
    FT_ASSERT_EQ(FT_FALSE, destination.is_negative());
    return (1);
}

// BNAR-26
FT_TEST(test_cpp_arithmetic_checkpoint_26)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    operand.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.get_error());
    ft_big_number destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    auto first = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT_EQ(0, std::strcmp(first._value.c_str(), "5"));
    auto chained = first.operator*(operand);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chained.get_error());
    destination = chained;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());
    FT_ASSERT_EQ(0, std::strcmp(destination.c_str(), "10"));
    FT_ASSERT_EQ(FT_FALSE, destination.is_negative());
    return (1);
}

// BNAR-27
FT_TEST(test_cpp_arithmetic_checkpoint_27)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    operand.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.get_error());
    ft_big_number destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    auto first = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT_EQ(0, std::strcmp(first._value.c_str(), "5"));
    auto chained = first.operator/(operand);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chained.get_error());
    destination = chained;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());
    FT_ASSERT_EQ(0, std::strcmp(destination.c_str(), "2"));
    FT_ASSERT_EQ(FT_FALSE, destination.is_negative());
    return (1);
}

// BNAR-28
FT_TEST(test_cpp_arithmetic_checkpoint_28)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    operand.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.get_error());
    ft_big_number destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    auto first = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT_EQ(0, std::strcmp(first._value.c_str(), "5"));
    auto chained = first.operator%(operand);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chained.get_error());
    destination = chained;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());
    FT_ASSERT_EQ(0, std::strcmp(destination.c_str(), "1"));
    FT_ASSERT_EQ(FT_FALSE, destination.is_negative());
    return (1);
}

// BNAR-29
FT_TEST(test_cpp_arithmetic_checkpoint_29)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("0");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    operand.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.get_error());
    auto first = left / right;
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, first.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    auto chained = first.operator-(operand);
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, left.get_error());
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, chained.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// BNAR-30
FT_TEST(test_cpp_arithmetic_checkpoint_30)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("0");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    operand.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.get_error());
    auto first = left / right;
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, first.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    auto chained = first.operator*(operand);
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, left.get_error());
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, chained.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// BNAR-31
FT_TEST(test_cpp_arithmetic_checkpoint_31)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("0");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    operand.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.get_error());
    auto first = left / right;
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, first.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    auto chained = first.operator/(operand);
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, left.get_error());
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, chained.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// BNAR-32
FT_TEST(test_cpp_arithmetic_checkpoint_32)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("0");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    ft_big_number operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    operand.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.get_error());
    auto first = left / right;
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, first.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    auto chained = first.operator%(operand);
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, left.get_error());
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, chained.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}
