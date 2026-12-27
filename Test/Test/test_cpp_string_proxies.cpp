#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"

// PC-04
FT_TEST(test_cpp_string_proxy_owning_conversion)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    ft_string_proxy source(left, FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    ft_string *copy = source;
    FT_ASSERT(copy != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, copy->_initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->get_error());
    FT_ASSERT_EQ(0, std::strcmp(copy->c_str(), "a"));
    FT_ASSERT(copy->_data != source._value._data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->destroy());
    delete copy;
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "a"));
    return (1);
}

// PC-05
FT_TEST(test_cpp_string_proxy_error_conversion)
{
    ft_string_proxy source(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.get_error());
    ft_string *copy = source;
    FT_ASSERT(copy != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, copy->_initialised_state);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, copy->get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->destroy());
    delete copy;
    return (1);
}

// PC-06
FT_TEST(test_cpp_string_proxy_conversion_denied_6)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    ft_string_proxy source(left, FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
        ft_string *result = source;
        FT_ASSERT(result == ft_nullptr);
        FT_ASSERT_EQ(sizeof(ft_string), heap.control.request_bytes[0]);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "a"));
    ft_string *copy = source;
    FT_ASSERT(copy != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, copy->_initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->get_error());
    FT_ASSERT_EQ(0, std::strcmp(copy->c_str(), "a"));
    FT_ASSERT(copy->_data != source._value._data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->destroy());
    delete copy;
    return (1);
}

// PC-07
FT_TEST(test_cpp_string_proxy_conversion_denied_7)
{
    ft_string_proxy source(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        ft_string *result = source;
        FT_ASSERT(result == ft_nullptr);
        FT_ASSERT_EQ(sizeof(ft_string), heap.control.request_bytes[0]);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.get_error());
    return (1);
}

// PC-22
FT_TEST(test_cpp_string_proxy_conversion_denied_22)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    ft_string_proxy source(left, FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        ft_string *result = source;
        FT_ASSERT(result == ft_nullptr);
        FT_ASSERT_EQ(sizeof(ft_string), heap.control.request_bytes[0]);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "a"));
    ft_string *copy = source;
    FT_ASSERT(copy != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, copy->_initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->get_error());
    FT_ASSERT_EQ(0, std::strcmp(copy->c_str(), "a"));
    FT_ASSERT(copy->_data != source._value._data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->destroy());
    delete copy;
    return (1);
}

// PC-11
FT_TEST(test_cpp_string_proxy_move_source_empty)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    ft_string_proxy source(static_cast<ft_string &&>(left), FT_ERR_SUCCESS);
    ft_string_proxy moved(static_cast<ft_string_proxy &&>(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._value._initialised_state);
    FT_ASSERT(source._value._data == ft_nullptr && source._value._length == 0U);
    ft_string *copy = moved;
    FT_ASSERT(copy != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, copy->_initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->get_error());
    FT_ASSERT_EQ(0, std::strcmp(copy->c_str(), "a"));
    FT_ASSERT(copy->_data != moved._value._data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->destroy());
    delete copy;
    return (1);
}

// PC-18
FT_TEST(test_cpp_string_proxy_free_success_0)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    ft_string right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize("b"));
    auto first = left + "x";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    auto result = ::operator+(first, right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.get_error());
    ft_string *copy = result;
    FT_ASSERT(copy != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, copy->_initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->get_error());
    FT_ASSERT_EQ(0, std::strcmp(copy->c_str(), "axb"));
    FT_ASSERT(copy->_data != result._value._data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->destroy());
    delete copy;
    return (1);
}

// PC-21a
FT_TEST(test_cpp_string_proxy_free_error_0)
{
    ft_string_proxy source(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.get_error());
    ft_string right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize("b"));
    auto result = ::operator+(source, right);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result.get_error());
    return (1);
}

// PC-19
FT_TEST(test_cpp_string_proxy_free_success_1)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    auto first = left + "x";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    auto result = ::operator+(first, "b");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.get_error());
    ft_string *copy = result;
    FT_ASSERT(copy != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, copy->_initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->get_error());
    FT_ASSERT_EQ(0, std::strcmp(copy->c_str(), "axb"));
    FT_ASSERT(copy->_data != result._value._data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->destroy());
    delete copy;
    return (1);
}

// PC-21b
FT_TEST(test_cpp_string_proxy_free_error_1)
{
    ft_string_proxy source(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.get_error());
    auto result = ::operator+(source, "x");
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result.get_error());
    return (1);
}

// PC-20
FT_TEST(test_cpp_string_proxy_free_success_2)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    auto first = left + "x";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    auto result = ::operator+(first, '!');
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.get_error());
    ft_string *copy = result;
    FT_ASSERT(copy != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, copy->_initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->get_error());
    FT_ASSERT_EQ(0, std::strcmp(copy->c_str(), "ax!"));
    FT_ASSERT(copy->_data != result._value._data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->destroy());
    delete copy;
    return (1);
}

// PC-21c
FT_TEST(test_cpp_string_proxy_free_error_2)
{
    ft_string_proxy source(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.get_error());
    auto result = ::operator+(source, 'x');
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result.get_error());
    return (1);
}

// PC-27
FT_TEST(test_cpp_string_proxy_construct_denied_27)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    ft_string_proxy denied(left, FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, denied.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "a"));
    return (1);
}

// PC-28
FT_TEST(test_cpp_string_proxy_construct_denied_28)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    ft_string_proxy source(left, FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    ft_string_proxy denied(source);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, denied.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "a"));
    return (1);
}

// PC-30
FT_TEST(test_cpp_string_proxy_construct_denied_30)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    ft_string_proxy denied;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, denied.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.denied_size);
    return (1);
}

// PC-31
FT_TEST(test_cpp_string_proxy_construct_denied_31)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    ft_string_proxy denied(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, denied.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.denied_size);
    return (1);
}

// PC-29
FT_TEST(test_cpp_string_proxy_independent_copy)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    ft_string_proxy source(left, FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    {
        ft_string_proxy copy(source);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.get_error());
        FT_ASSERT(copy._value._data != source._value._data);
        FT_ASSERT_EQ(0, std::strcmp(copy._value.c_str(), "a"));
    }
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "a"));
    return (1);
}

// PC-32
FT_TEST(test_cpp_string_proxy_move_lock_retry)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    ft_string_proxy source(left, FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._value.enable_thread_safety());
    const auto *original = source._value._data;
    {
        parser_lock_error reject;
        ft_string_proxy blocked(static_cast<ft_string_proxy &&>(source));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, blocked.get_error());
    }
    FT_ASSERT(original == source._value._data);
    FT_ASSERT_EQ(0, std::strcmp(source._value.c_str(), "a"));
    ft_string_proxy moved(static_cast<ft_string_proxy &&>(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.get_error());
    ft_string *copy = moved;
    FT_ASSERT(copy != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, copy->_initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->get_error());
    FT_ASSERT_EQ(0, std::strcmp(copy->c_str(), "a"));
    FT_ASSERT(copy->_data != moved._value._data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->destroy());
    delete copy;
    return (1);
}

// SPF-01
FT_TEST(test_cpp_string_member_proxy_success)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    auto first = left + "-";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    ft_string right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize("b"));
    auto result = first.operator+(right);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.get_error());
    ft_string *copy = result;
    FT_ASSERT(copy != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, copy->_initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->get_error());
    FT_ASSERT_EQ(0, std::strcmp(copy->c_str(), "a-b"));
    FT_ASSERT(copy->_data != result._value._data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy->destroy());
    delete copy;
    FT_ASSERT_EQ(0, std::strcmp(left.c_str(), "a"));
    FT_ASSERT_EQ(0, std::strcmp(right.c_str(), "b"));
    return (1);
}

// SPF-02
FT_TEST(test_cpp_string_member_proxy_forward_denied_2)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    ft_string right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize("b"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    auto error = left + "-";
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error.get_error());
    auto result = error.operator+(right);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result.get_error());
    output = result;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, output.get_error());
    return (1);
}

// SPF-03
FT_TEST(test_cpp_string_member_proxy_forward_denied_3)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    auto error = left + "-";
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error.get_error());
    auto result = error.operator+("b");
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result.get_error());
    output = result;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, output.get_error());
    return (1);
}

// SPF-04
FT_TEST(test_cpp_string_member_proxy_forward_denied_4)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    auto error = left + "-";
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error.get_error());
    auto result = error.operator+('b');
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result.get_error());
    output = result;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, output.get_error());
    return (1);
}

// SPF-05
FT_TEST(test_cpp_string_member_proxy_inactive_uninitialised)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    auto first = left + "-";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    ft_string right;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::append",
        "operator+", [&]() { (void)first.operator+(right); },
        [&]() { return (first._value._length == 2U); }));
    return (1);
}

// SPF-06
FT_TEST(test_cpp_string_member_proxy_inactive_destroyed)
{
    ft_string left;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize("a"));
    auto first = left + "-";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    ft_string right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::append",
        "operator+", [&]() { (void)first.operator+(right); },
        [&]() { return (first._value._length == 2U); }));
    return (1);
}
