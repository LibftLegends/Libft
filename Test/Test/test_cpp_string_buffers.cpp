#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CPP_class/class_stringbuf.hpp"

// CSB-01
FT_TEST(test_cpp_stringbuf_csb_1)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._position);
    FT_ASSERT(!owner._mutex && !owner._storage._data);
    return (1);
}

// CSB-02
FT_TEST(test_cpp_stringbuf_csb_2)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_stringbuf::initialize",
        "ft_stringbuf::initialize", [&]() { (void)owner.initialize(input); },
        [&]() { return (owner._storage._length == 6U); }));
    return (1);
}

// CSB-03
FT_TEST(test_cpp_stringbuf_csb_3)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(1, owner.read(bytes, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *data = owner._storage._data;
    const auto *mutex = owner._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    FT_ASSERT(owner._storage._data == data && owner._mutex == mutex);
    return (1);
}

// CSB-04
FT_TEST(test_cpp_stringbuf_csb_4)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._position);
    FT_ASSERT(!owner._mutex && !owner._storage._data);
    return (1);
}

// CSB-05
FT_TEST(test_cpp_stringbuf_csb_5)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    ft_stringbuf source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._position);
    FT_ASSERT(!owner._mutex && !owner._storage._data);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._position);
    FT_ASSERT(!source._mutex && !source._storage._data);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// CSB-08
FT_TEST(test_cpp_stringbuf_csb_8)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    ft_stringbuf source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_stringbuf::move",
        "ft_stringbuf::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._position == 0U); }));
    return (1);
}

// CSB-06
FT_TEST(test_cpp_stringbuf_csb_6)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    char bytes[8] = {};
    FT_ASSERT_EQ(1, owner.read(bytes, 1U));
    ft_stringbuf source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._position);
    FT_ASSERT(!owner._mutex && !owner._storage._data);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._position);
    FT_ASSERT(!source._mutex && !source._storage._data);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// CSB-09
FT_TEST(test_cpp_stringbuf_csb_9)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    char bytes[8] = {};
    FT_ASSERT_EQ(1, owner.read(bytes, 1U));
    ft_stringbuf source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_stringbuf::move",
        "ft_stringbuf::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._position == 1U && owner._storage._length == 6U && std::memcmp(owner._storage._data, "abcdef", 6U) == 0); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    return (1);
}

// CSB-07
FT_TEST(test_cpp_stringbuf_csb_7)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_stringbuf source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._position);
    FT_ASSERT(!owner._mutex && !owner._storage._data);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._position);
    FT_ASSERT(!source._mutex && !source._storage._data);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// CSB-10
FT_TEST(test_cpp_stringbuf_csb_10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_stringbuf source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_stringbuf::move",
        "ft_stringbuf::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._position == 0U); }));
    return (1);
}

// CSB-11
FT_TEST(test_cpp_stringbuf_csb_11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(1, source.read(bytes, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._storage.enable_thread_safety());
    ft_stringbuf owner;
    math_lock_trace trace(source._storage._mutex, ft_nullptr, source._storage._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._position);
    FT_ASSERT(!owner._mutex && !owner._storage._data);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(1U, source._position);
    FT_ASSERT_EQ(0, std::strcmp(source._storage.c_str(), "abcdef"));
    FT_ASSERT_EQ(3U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._position);
    FT_ASSERT(!source._mutex && !source._storage._data);
    return (1);
}

// CSB-12
FT_TEST(test_cpp_stringbuf_csb_12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(1, source.read(bytes, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    ft_string other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize("abc"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(other));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    math_lock_trace trace(source._mutex, ft_nullptr, source._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._position);
    FT_ASSERT(!owner._mutex && !owner._storage._data);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(1U, source._position);
    FT_ASSERT_EQ(0, std::strcmp(source._storage.c_str(), "abcdef"));
    FT_ASSERT_EQ(4U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._position);
    FT_ASSERT(!source._mutex && !source._storage._data);
    return (1);
}

// CSB-13
FT_TEST(test_cpp_stringbuf_csb_13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto allocations = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(input));
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._position);
    FT_ASSERT(!owner._mutex && !owner._storage._data);
    FT_ASSERT_EQ(0, std::strcmp(input.c_str(), "abcdef"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    return (1);
}

// CSMB-L01
FT_TEST(test_cpp_stringbuf_csmb_l1)
{
    ft_string input;
    ft_stringbuf owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::assign",
        "ft_string::assign", [&]() { (void)owner.initialize(input); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CSMB-L03
FT_TEST(test_cpp_stringbuf_csmb_l3)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    ft_string output;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::assign",
        "ft_string::assign", [&]() { (void)owner.get_string(output); },
        [&]() { return (owner._position == 0U); }));
    return (1);
}

// CSMB-L02
FT_TEST(test_cpp_stringbuf_csmb_l2)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    ft_stringbuf owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::assign",
        "ft_string::assign", [&]() { (void)owner.initialize(input); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CSMB-L04
FT_TEST(test_cpp_stringbuf_csmb_l4)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::assign",
        "ft_string::assign", [&]() { (void)owner.get_string(output); },
        [&]() { return (owner._position == 0U); }));
    return (1);
}

// CSMB-L05
FT_TEST(test_cpp_stringbuf_csmb_l5)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(1, owner.read(bytes, 1U));
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    return (1);
}

// CSMB-L06
FT_TEST(test_cpp_stringbuf_csmb_l6)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(1, owner.read(bytes, 1U));
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    return (1);
}

// CSMB-L07
FT_TEST(test_cpp_stringbuf_csmb_l7)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(1, owner.read(bytes, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *previous = owner._mutex;
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(previous && owner._mutex == previous);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    return (1);
}

// CSMB-L08
FT_TEST(test_cpp_stringbuf_csmb_l8)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(1, owner.read(bytes, 1U));
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    return (1);
}

// CSMB-L09
FT_TEST(test_cpp_stringbuf_csmb_l9)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(1, owner.read(bytes, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    static thread_local const pt_recursive_mutex *target;
    target = owner._mutex;
    pt_recursive_mutex_after_destroy_for_test = [](const pt_recursive_mutex *mutex) -> int32_t {
        if (target != mutex)
            return (FT_ERR_SUCCESS);
        target = ft_nullptr;
        return (FT_ERR_INTERNAL);
    };
    const auto status = owner.disable_thread_safety();
    pt_recursive_mutex_after_destroy_for_test = prior;
    FT_ASSERT(target == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    return (1);
}

// CSMB-L10
FT_TEST(test_cpp_stringbuf_csmb_l10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(1, owner.read(bytes, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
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
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._position);
    FT_ASSERT(!owner._mutex && !owner._storage._data);
    return (1);
}

// CSMB-L11
FT_TEST(test_cpp_stringbuf_csmb_l11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    {
        ft_stringbuf owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT_EQ(3U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// CSMB-01
FT_TEST(test_cpp_stringbuf_csmb_1)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(-1, owner.read(ft_nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    return (1);
}

// CSMB-02
FT_TEST(test_cpp_stringbuf_csmb_2)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(6, owner.read(bytes, 6U));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_string(output));
    FT_ASSERT_EQ(0U, output.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(6U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    return (1);
}

// CSMB-03
FT_TEST(test_cpp_stringbuf_csmb_3)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.assign("aB\0C", 4U));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(1, owner.read(bytes, 1U));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_string(output));
    FT_ASSERT_EQ(3U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.data(), "B\0C", 3U));
    FT_ASSERT_EQ(1U, owner._position);
    return (1);
}

// CSMB-04
FT_TEST(test_cpp_stringbuf_csmb_4)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(1, owner.read(bytes, 1U));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.enable_thread_safety());
    math_lock_trace trace(output._mutex, ft_nullptr, output._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.get_string(output);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "x"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_string(output));
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "bcdef"));
    return (1);
}

// SB-IO10
FT_TEST(test_cpp_stringbuf_sb_io10)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(1, owner.read(bytes, 1U));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.get_string(output);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "x"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_string(output));
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "bcdef"));
    return (1);
}

// CSMB-05
FT_TEST(test_cpp_stringbuf_csmb_5)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    (void)owner.set_error(FT_ERR_INTERNAL);
    FT_ASSERT(owner.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// CSMB-06
FT_TEST(test_cpp_stringbuf_csmb_6)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.assign("xyz", 3U));
    char bytes[8] = {};
    FT_ASSERT_EQ(6, owner.read(bytes, 6U));
    FT_ASSERT_EQ(0, std::memcmp(bytes, "abcdef", 6U));
    return (1);
}

// SB-IO04
FT_TEST(test_cpp_stringbuf_sb_io4)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char test_octet = 73;
    FT_ASSERT_EQ(0, owner.read(&test_octet, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(73, test_octet);
    FT_ASSERT_EQ(0U, owner._position);
    FT_ASSERT_EQ(1, owner.read(&test_octet, 1U));
    FT_ASSERT_EQ('a', test_octet);
    return (1);
}

// SB-IO09
FT_TEST(test_cpp_stringbuf_sb_io9)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("abcdef"));
    ft_stringbuf owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    char bytes[8] = {};
    FT_ASSERT_EQ(1, owner.read(bytes, 1U));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_string(output));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._position);
    FT_ASSERT_EQ(0, std::strcmp(owner._storage.c_str(), "abcdef"));
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_string(output));
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "bcdef"));
    return (1);
}
