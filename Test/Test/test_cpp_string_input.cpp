#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CPP_class/class_istringstream.hpp"

// ISF-L01
FT_TEST(test_cpp_istringstream_l01)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_istream::initialize",
        "ft_istream::initialize", [&]() { (void)owner.initialize(input); },
        [&]() { return (owner._buffer._storage._length == 3U); }));
    return (1);
}

// ISF-L02
FT_TEST(test_cpp_istringstream_l02)
{
    ft_istringstream owner;
    ft_string input;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::assign",
        "ft_string::assign", [&]() { (void)owner.initialize(input); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ISF-L03
FT_TEST(test_cpp_istringstream_l03)
{
    ft_istringstream owner;
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::assign",
        "ft_string::assign", [&]() { (void)owner.initialize(input); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ISF-L04
FT_TEST(test_cpp_istringstream_l04)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    ft_istringstream source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_istringstream::move",
        "ft_istringstream::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._buffer._position == 1U && owner._buffer._storage._length == 3U); }));
    return (1);
}

// ISF-L05
FT_TEST(test_cpp_istringstream_l05)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_istringstream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_istringstream owner;
    const auto diagnostic = source.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(diagnostic, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// ISF-L06
FT_TEST(test_cpp_istringstream_l06)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_istringstream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto diagnostic = source.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(diagnostic, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// ISF-L07
FT_TEST(test_cpp_istringstream_l07)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// ISF-L08
FT_TEST(test_cpp_istringstream_l08)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_istringstream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(input));
    char test_octet = 0;
    FT_ASSERT_EQ(1, source.read(&test_octet, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    ft_istringstream owner;
    const auto *mutex = source._mutex;
    const auto *data = source._buffer._storage._data;
    math_lock_trace trace(source._mutex, ft_nullptr, source._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(mutex == source._mutex && data == source._buffer._storage._data);
    FT_ASSERT_EQ(1U, source._buffer._position);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(mutex == owner._mutex && data == owner._buffer._storage._data);
    FT_ASSERT_EQ(1U, owner._buffer._position);
    return (1);
}

// ISF-L09
FT_TEST(test_cpp_istringstream_l09)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto allocations = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer._initialised_state);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// ISF-L10
FT_TEST(test_cpp_istringstream_l10)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        ft_istringstream owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// ISF-L11
FT_TEST(test_cpp_istringstream_l11)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._buffer.enable_thread_safety());
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    static thread_local const pt_recursive_mutex *target;
    target = owner._mutex;
    pt_recursive_mutex_after_destroy_for_test = [](const pt_recursive_mutex *mutex) -> int32_t {
        if (target != mutex)
            return (FT_ERR_SUCCESS);
        target = ft_nullptr;
        return (FT_ERR_INTERNAL);
    };
    const auto status = owner.destroy();
    pt_recursive_mutex_after_destroy_for_test = prior;
    FT_ASSERT(target == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer._initialised_state);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// ISF-L12
FT_TEST(test_cpp_istringstream_l12)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._buffer.enable_thread_safety());
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    static thread_local const pt_recursive_mutex *target;
    target = owner._buffer._mutex;
    pt_recursive_mutex_after_destroy_for_test = [](const pt_recursive_mutex *mutex) -> int32_t {
        if (target != mutex)
            return (FT_ERR_SUCCESS);
        target = ft_nullptr;
        return (FT_ERR_INTERNAL);
    };
    const auto status = owner.destroy();
    pt_recursive_mutex_after_destroy_for_test = prior;
    FT_ASSERT(target == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer._initialised_state);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// ISF-L13
FT_TEST(test_cpp_istringstream_l13)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    ft_istringstream owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("kept"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_istringstream::operator>>",
        "ft_istringstream::operator>>", [&]() { (void)(owner >> output); },
        [&]() { return (output._length == 4U && std::memcmp(output._data, "kept", 4U) == 0); }));
    return (1);
}

// ISF-L14
FT_TEST(test_cpp_istringstream_l14)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("kept"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_istringstream::operator>>",
        "ft_istringstream::operator>>", [&]() { (void)(owner >> output); },
        [&]() { return (output._length == 4U && std::memcmp(output._data, "kept", 4U) == 0); }));
    return (1);
}

// ISF-01
FT_TEST(test_cpp_istringstream_01)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(""));
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char test_octet = 73;
    FT_ASSERT_EQ(0, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(0U, owner.gcount());
    FT_ASSERT(owner.is_valid());
    return (1);
}

// ISF-02
FT_TEST(test_cpp_istringstream_02)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    auto *text = owner.get_string();
    FT_ASSERT(text == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(sizeof(ft_string), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner._buffer._position);
    return (1);
}

// ISF-03
FT_TEST(test_cpp_istringstream_03)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    auto *text = owner.get_string();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT(text == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(sizeof(ft_string), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner._buffer._position);
    return (1);
}

// ISF-09
FT_TEST(test_cpp_istringstream_09)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._buffer.enable_thread_safety());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    math_lock_trace trace(owner._buffer._mutex, ft_nullptr, owner._buffer._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    auto *text = owner.get_string();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT(text == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(sizeof(ft_string), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner._buffer._position);
    return (1);
}

// ISF-04
FT_TEST(test_cpp_istringstream_04)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char buffer[3];
    FT_ASSERT_EQ(3, owner.read(buffer, 3U));
    auto *text = owner.get_string();
    FT_ASSERT(text != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, text->_initialised_state);
    FT_ASSERT_EQ(0U, text->size());
    FT_ASSERT_EQ(3U, owner._buffer._position);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text->destroy());
    delete text;
    return (1);
}

// ISF-05
FT_TEST(test_cpp_istringstream_05)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.assign("ab\0c", 4U));
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    auto *text = owner.get_string();
    FT_ASSERT(text != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, text->_initialised_state);
    FT_ASSERT_EQ(3U, text->size());
    FT_ASSERT_EQ(0, std::memcmp(text->c_str(), "b\0c", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text->destroy());
    delete text;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ('b', test_octet);
    return (1);
}

// ISF-06
FT_TEST(test_cpp_istringstream_06)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("kept"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner >> output;
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "kept"));
    FT_ASSERT_EQ(1U, owner._buffer._position);
    return (1);
}

// ISF-07
FT_TEST(test_cpp_istringstream_07)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char test_octet = 0;
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("kept"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    owner >> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "bc"));
    FT_ASSERT_EQ(1U, owner._buffer._position);
    return (1);
}

// ISF-08
FT_TEST(test_cpp_istringstream_08)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abc"));
    ft_istringstream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._buffer.enable_thread_safety());
    char test_octet = 73;
    math_lock_trace trace(owner._buffer._mutex, ft_nullptr, owner._buffer._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.read(&test_octet, 1U);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(-1, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(73, test_octet);
    FT_ASSERT_EQ(0U, owner.gcount());
    FT_ASSERT_EQ(0U, owner._buffer._position);
    FT_ASSERT(!owner.is_valid());
    return (1);
}
