#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CPP_class/class_big_number.hpp"

// PC-01
FT_TEST(test_cpp_big_proxy_convert_1)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    ft_big_number_proxy source(value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "7"));
    ft_big_number *result = static_cast<ft_big_number *>(source);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
    FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "7"));
    FT_ASSERT(result->_digits != source._value._digits);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// PC-02
FT_TEST(test_cpp_big_proxy_convert_2)
{
    ft_big_number_proxy source(FT_ERR_DIVIDE_BY_ZERO);
    ft_big_number *result = static_cast<ft_big_number *>(source);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, result->get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
    FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// PC-03
FT_TEST(test_cpp_big_proxy_convert_denied_3)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    ft_big_number_proxy source(value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "7"));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    ft_big_number *result = static_cast<ft_big_number *>(source);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, value.get_error());
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "7"));
    return (1);
}

// PC-23
FT_TEST(test_cpp_big_proxy_convert_denied_23)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    ft_big_number_proxy source(value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "7"));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    ft_big_number *result = static_cast<ft_big_number *>(source);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, value.get_error());
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "7"));
    return (1);
}

// PC-08
FT_TEST(test_cpp_big_proxy_deep_copy)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    ft_big_number_proxy source(value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "7"));
    ft_big_number_proxy copy(source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.get_error());
    FT_ASSERT_EQ(0, std::strcmp(copy._value.c_str(), "7"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "7"));
    FT_ASSERT(copy._value._digits != source._value._digits);
    return (1);
}

// PC-09
FT_TEST(test_cpp_big_proxy_transfer)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    ft_big_number_proxy source(value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "7"));
    ft_big_number_proxy moved(static_cast<ft_big_number_proxy &&>(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.get_error());
    FT_ASSERT_EQ(0, std::strcmp(moved._value.c_str(), "7"));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._value._initialised_state);
    return (1);
}

// PC-10
FT_TEST(test_cpp_big_proxy_supplied_error)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    ft_big_number_proxy source(value, FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "7"));
    return (1);
}

// PC-12
FT_TEST(test_cpp_big_proxy_free_add)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    auto first = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT_EQ(0, std::strcmp(first._value.c_str(), "5"));
    auto chained = ::operator+(first, right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chained.get_error());
    FT_ASSERT_EQ(0, std::strcmp(chained._value.c_str(), "8"));
    return (1);
}

// PC-17a
FT_TEST(test_cpp_big_proxy_failed_add)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number zero;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, zero.initialize());
    zero.assign("0");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, zero.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    auto failed = left / zero;
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, failed.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    auto chained = ::operator+(failed, right);
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, chained.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PC-13
FT_TEST(test_cpp_big_proxy_free_subtract)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    auto first = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT_EQ(0, std::strcmp(first._value.c_str(), "5"));
    auto chained = ::operator-(first, right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chained.get_error());
    FT_ASSERT_EQ(0, std::strcmp(chained._value.c_str(), "2"));
    return (1);
}

// PC-17b
FT_TEST(test_cpp_big_proxy_failed_subtract)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number zero;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, zero.initialize());
    zero.assign("0");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, zero.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    auto failed = left / zero;
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, failed.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    auto chained = ::operator-(failed, right);
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, chained.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PC-14
FT_TEST(test_cpp_big_proxy_free_multiply)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    auto first = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT_EQ(0, std::strcmp(first._value.c_str(), "5"));
    auto chained = ::operator*(first, right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chained.get_error());
    FT_ASSERT_EQ(0, std::strcmp(chained._value.c_str(), "15"));
    return (1);
}

// PC-17c
FT_TEST(test_cpp_big_proxy_failed_multiply)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number zero;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, zero.initialize());
    zero.assign("0");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, zero.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    auto failed = left / zero;
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, failed.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    auto chained = ::operator*(failed, right);
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, chained.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PC-15
FT_TEST(test_cpp_big_proxy_free_divide)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    auto first = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT_EQ(0, std::strcmp(first._value.c_str(), "5"));
    auto chained = ::operator/(first, right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chained.get_error());
    FT_ASSERT_EQ(0, std::strcmp(chained._value.c_str(), "1"));
    return (1);
}

// PC-17d
FT_TEST(test_cpp_big_proxy_failed_divide)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number zero;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, zero.initialize());
    zero.assign("0");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, zero.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    auto failed = left / zero;
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, failed.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    auto chained = ::operator/(failed, right);
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, chained.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PC-16
FT_TEST(test_cpp_big_proxy_free_remainder)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("2");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    auto first = left + right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT_EQ(0, std::strcmp(first._value.c_str(), "5"));
    auto chained = ::operator%(first, right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chained.get_error());
    FT_ASSERT_EQ(0, std::strcmp(chained._value.c_str(), "2"));
    return (1);
}

// PC-17e
FT_TEST(test_cpp_big_proxy_failed_remainder)
{
    ft_big_number left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("25");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    ft_big_number zero;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, zero.initialize());
    zero.assign("0");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, zero.get_error());
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    auto failed = left / zero;
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, failed.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    auto chained = ::operator%(failed, right);
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, chained.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PC-24
FT_TEST(test_cpp_big_proxy_copy_denied_24)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    ft_big_number_proxy failed(value);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failed.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    ft_big_number_proxy retry(value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.get_error());
    FT_ASSERT_EQ(0, std::strcmp(retry._value.c_str(), "7"));
    return (1);
}

// PC-25
FT_TEST(test_cpp_big_proxy_copy_denied_25)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    ft_big_number_proxy failed(value, FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failed.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    return (1);
}

// PC-26
FT_TEST(test_cpp_big_proxy_copy_denied_26)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    ft_big_number_proxy source(value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "7"));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    ft_big_number_proxy failed(source);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failed.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "7"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "7"));
    return (1);
}

// PC-33
FT_TEST(test_cpp_big_proxy_move_lock_retry)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("7");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    ft_big_number_proxy source(value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "7"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._value.enable_thread_safety());
    const auto *original = source._value._digits;
    {
        parser_lock_error reject;
        ft_big_number_proxy blocked(static_cast<ft_big_number_proxy &&>(source));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, blocked.get_error());
    }
    FT_ASSERT(original == source._value._digits);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "7"));
    ft_big_number_proxy moved(static_cast<ft_big_number_proxy &&>(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.get_error());
    FT_ASSERT_EQ(0, std::strcmp(moved._value.c_str(), "7"));
    return (1);
}
