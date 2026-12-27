#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"

// SA-01
FT_TEST(test_cpp_string_at_middle)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    const char *found = owner.at(1U);
    FT_ASSERT(found == owner._data + 1U);
    FT_ASSERT_EQ('b', *found);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// SA-02
FT_TEST(test_cpp_string_empty_terminated)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.c_str() != ft_nullptr && owner.c_str()[0] == 0);
    return (1);
}

// SA-03
FT_TEST(test_cpp_string_mutable_storage)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT(owner.data() == owner._data);
    FT_ASSERT_EQ(0, std::memcmp(owner.data(), "abc", 4U));
    return (1);
}

// SA-04
FT_TEST(test_cpp_string_back_empty)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.back());
    return (1);
}

// SA-05
FT_TEST(test_cpp_string_back_nonempty)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ('c', owner.back());
    return (1);
}

// SA-06
FT_TEST(test_cpp_string_find_null)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(ft_string::npos, owner.find(static_cast<const char *>(ft_nullptr)));
    return (1);
}

// SA-07
FT_TEST(test_cpp_string_find_absent_c_string)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(ft_string::npos, owner.find("z"));
    return (1);
}

// SA-08
FT_TEST(test_cpp_string_substring_beyond)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    ft_string *result = owner.substr(4U, ft_string::npos);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
    FT_ASSERT_EQ(0U, result->size());
    FT_ASSERT_EQ(0, std::strcmp(result->c_str(), ""));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// SA-09
FT_TEST(test_cpp_string_substring_end)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    ft_string *result = owner.substr(3U, ft_string::npos);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
    FT_ASSERT_EQ(0U, result->size());
    FT_ASSERT_EQ(0, std::strcmp(result->c_str(), ""));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// SA-10
FT_TEST(test_cpp_string_substring_single)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    ft_string *result = owner.substr(1U, 1U);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
    FT_ASSERT_EQ(1U, result->size());
    FT_ASSERT_EQ(0, std::strcmp(result->c_str(), "b"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// SA-11
FT_TEST(test_cpp_string_at_lock_error)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.at(0U);
    trace.stop();
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    return (1);
}

// SA-12
FT_TEST(test_cpp_string_size_lock_error)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.size();
    trace.stop();
    FT_ASSERT(result == 0U);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    return (1);
}

// SA-13
FT_TEST(test_cpp_string_c_str_lock_error)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.c_str();
    trace.stop();
    FT_ASSERT(result != ft_nullptr && result[0] == 0);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    return (1);
}

// SA-14
FT_TEST(test_cpp_string_data_lock_error)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.data();
    trace.stop();
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    return (1);
}

// SA-15
FT_TEST(test_cpp_string_first_equal_lock_error)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.enable_thread_safety());
    auto *first = owner._mutex;
    auto *second = peer._mutex;
    if (reinterpret_cast<uintptr_t>(first) > reinterpret_cast<uintptr_t>(second))
    {
        first = peer._mutex;
        second = owner._mutex;
    }
    math_lock_trace trace(first, second, first, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner == peer;
    trace.stop();
    FT_ASSERT(!result);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT_EQ(0, std::strcmp(peer.c_str(), "abc"));
    return (1);
}

// SA-16
FT_TEST(test_cpp_string_second_equal_lock_error)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.enable_thread_safety());
    auto *first = owner._mutex;
    auto *second = peer._mutex;
    if (reinterpret_cast<uintptr_t>(first) > reinterpret_cast<uintptr_t>(second))
    {
        first = peer._mutex;
        second = owner._mutex;
    }
    math_lock_trace trace(first, second, second, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner == peer;
    trace.stop();
    FT_ASSERT(!result);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT_EQ(0, std::strcmp(peer.c_str(), "abc"));
    return (1);
}

// SA-19
FT_TEST(test_cpp_string_equal_text_lock_error)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner == "abc";
    trace.stop();
    FT_ASSERT(!result);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    return (1);
}

// SA-20
FT_TEST(test_cpp_string_only_equal_lock_error)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner == peer;
    trace.stop();
    FT_ASSERT(!result);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abc"));
    FT_ASSERT_EQ(0, std::strcmp(peer.c_str(), "abc"));
    return (1);
}

// SA-17
FT_TEST(test_cpp_string_null_comparison_17)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_FALSE, (owner == static_cast<const char *>(ft_nullptr)));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    return (1);
}

// SA-18
FT_TEST(test_cpp_string_null_comparison_18)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_TRUE, (owner != static_cast<const char *>(ft_nullptr)));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    return (1);
}

// SA-21
FT_TEST(test_cpp_string_inactive_accessor_21)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::at",
        "ft_string::at", [&]() { (void)owner.at(0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-31
FT_TEST(test_cpp_string_inactive_accessor_31)
{
    ft_string owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::at",
        "ft_string::at", [&]() { (void)owner.at(0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-22
FT_TEST(test_cpp_string_inactive_accessor_22)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::c_str",
        "ft_string::c_str", [&]() { (void)owner.c_str(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-32
FT_TEST(test_cpp_string_inactive_accessor_32)
{
    ft_string owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::c_str",
        "ft_string::c_str", [&]() { (void)owner.c_str(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-23
FT_TEST(test_cpp_string_inactive_accessor_23)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::data",
        "ft_string::data", [&]() { (void)owner.data(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-33
FT_TEST(test_cpp_string_inactive_accessor_33)
{
    ft_string owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::data",
        "ft_string::data", [&]() { (void)owner.data(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-24
FT_TEST(test_cpp_string_inactive_accessor_24)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::size",
        "ft_string::size", [&]() { (void)owner.size(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-34
FT_TEST(test_cpp_string_inactive_accessor_34)
{
    ft_string owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::size",
        "ft_string::size", [&]() { (void)owner.size(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-25
FT_TEST(test_cpp_string_inactive_accessor_25)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::back",
        "ft_string::back", [&]() { (void)owner.back(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-35
FT_TEST(test_cpp_string_inactive_accessor_35)
{
    ft_string owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::back",
        "ft_string::back", [&]() { (void)owner.back(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-26
FT_TEST(test_cpp_string_inactive_accessor_26)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::find",
        "ft_string::find", [&]() { (void)owner.find("a"); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-36
FT_TEST(test_cpp_string_inactive_accessor_36)
{
    ft_string owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::find",
        "ft_string::find", [&]() { (void)owner.find("a"); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-27
FT_TEST(test_cpp_string_inactive_accessor_27)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::substr",
        "ft_string::substr", [&]() { (void)owner.substr(0U, 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-37
FT_TEST(test_cpp_string_inactive_accessor_37)
{
    ft_string owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::substr",
        "ft_string::substr", [&]() { (void)owner.substr(0U, 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-28
FT_TEST(test_cpp_string_inactive_accessor_28)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::operator[]",
        "ft_string::operator[]", [&]() { (void)owner.operator[](0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-38
FT_TEST(test_cpp_string_inactive_accessor_38)
{
    ft_string owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::operator[]",
        "ft_string::operator[]", [&]() { (void)owner.operator[](0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-29
FT_TEST(test_cpp_string_inactive_accessor_29)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::operator==",
        "ft_string::operator==", [&]() { (void)owner.operator==(peer); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-39
FT_TEST(test_cpp_string_inactive_accessor_39)
{
    ft_string owner;
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abc"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::operator==",
        "ft_string::operator==", [&]() { (void)owner.operator==(peer); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-30
FT_TEST(test_cpp_string_inactive_accessor_30)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::operator==",
        "ft_string::operator==", [&]() { (void)owner.operator==("abc"); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-40
FT_TEST(test_cpp_string_inactive_accessor_40)
{
    ft_string owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::operator==",
        "ft_string::operator==", [&]() { (void)owner.operator==("abc"); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-41
FT_TEST(test_cpp_string_inactive_operand_41)
{
    ft_string inactive;
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::find",
        "ft_string::find", [&]() { (void)owner.find(inactive); },
        [&]() { return (owner._length == 3U && owner._data[0] == 97); }));
    return (1);
}

// SA-42
FT_TEST(test_cpp_string_inactive_operand_42)
{
    ft_string inactive;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inactive.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inactive.destroy());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::find",
        "ft_string::find", [&]() { (void)owner.find(inactive); },
        [&]() { return (owner._length == 3U && owner._data[0] == 97); }));
    return (1);
}

// SA-43
FT_TEST(test_cpp_string_inactive_operand_43)
{
    ft_string inactive;
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::operator==",
        "ft_string::operator==", [&]() { (void)owner.operator==(inactive); },
        [&]() { return (owner._length == 3U && owner._data[0] == 97); }));
    return (1);
}

// SA-44
FT_TEST(test_cpp_string_inactive_operand_44)
{
    ft_string inactive;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inactive.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inactive.destroy());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::operator==",
        "ft_string::operator==", [&]() { (void)owner.operator==(inactive); },
        [&]() { return (owner._length == 3U && owner._data[0] == 97); }));
    return (1);
}

// SA-51
FT_TEST(test_cpp_string_inactive_operand_51)
{
    ft_string inactive;
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::find",
        "ft_string::find", [&]() { (void)inactive.find(owner); },
        [&]() { return (owner._length == 3U && owner._data[0] == 97); }));
    return (1);
}

// SA-52
FT_TEST(test_cpp_string_inactive_operand_52)
{
    ft_string inactive;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inactive.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inactive.destroy());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::find",
        "ft_string::find", [&]() { (void)inactive.find(owner); },
        [&]() { return (owner._length == 3U && owner._data[0] == 97); }));
    return (1);
}

// SA-45
FT_TEST(test_cpp_string_at_logical_end)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT(owner.at(3U) == ft_nullptr);
    return (1);
}

// SA-46
FT_TEST(test_cpp_string_at_size_max)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT(owner.at(FT_SYSTEM_SIZE_MAX) == ft_nullptr);
    return (1);
}

// SA-47
FT_TEST(test_cpp_string_empty_conversion)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const char *result = owner;
    FT_ASSERT(result != ft_nullptr && result[0] == 0);
    return (1);
}

// SA-48
FT_TEST(test_cpp_string_empty_mutable_data)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.data() == ft_nullptr && owner._data == ft_nullptr);
    return (1);
}

// SA-49
FT_TEST(test_cpp_string_substr_staging_49)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abcd"));
    const auto baseline = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    auto *result = owner.substr(1U, 2U);
    FT_ASSERT_EQ(5U, heap.control.denied_size);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abcd"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append('e'));
    return (1);
}

// SA-50
FT_TEST(test_cpp_string_substr_staging_50)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abcd"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto baseline = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    auto *result = owner.substr(1U, 2U);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abcd"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append('e'));
    return (1);
}

// SA-53
FT_TEST(test_cpp_string_diagnostic_53)
{
    ft_string owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::get_error",
        "ft_string::get_error", [&]() { (void)owner.get_error(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-54
FT_TEST(test_cpp_string_diagnostic_54)
{
    ft_string owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::get_error_str",
        "ft_string::get_error_str", [&]() { (void)owner.get_error_str(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SA-55
FT_TEST(test_cpp_string_diagnostic_55)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    (void)owner.set_error(FT_ERR_INTERNAL);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    return (1);
}

// SA-56
FT_TEST(test_cpp_string_diagnostic_56)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    (void)owner.set_error(FT_ERR_INTERNAL);
    FT_ASSERT_EQ(0, std::strcmp(owner.get_error_str(), ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    return (1);
}
