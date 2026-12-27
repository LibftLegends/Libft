#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"

// CSM-01
FT_TEST(test_cpp_string_mutation_1)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.append('x'));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(3U, heap.control.denied_size);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._length == 0U && owner._data == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append('x'));
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "x"));
    return (1);
}

// CSM-07
FT_TEST(test_cpp_string_mutation_7)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.assign(0U, 'x'));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(1U, heap.control.denied_size);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._length == 0U && owner._data == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.reallocation_attempts);
    return (1);
}

// CSM-02
FT_TEST(test_cpp_string_mutation_2)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.append('x'));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 1U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(13U, heap.control.denied_size);
    return (1);
}

// CSM-11
FT_TEST(test_cpp_string_mutation_11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("abcdefgh"));
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.assign(peer));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 1U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(9U, heap.control.denied_size);
    FT_ASSERT_EQ(0, std::strcmp(peer.c_str(), "abcdefgh"));
    return (1);
}

// CSM-19
FT_TEST(test_cpp_string_mutation_19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.resize_length(12U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 1U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-21
FT_TEST(test_cpp_string_mutation_21)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.push_back('x'));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 1U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-03
FT_TEST(test_cpp_string_mutation_3)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    (void)owner.set_error(FT_ERR_INTERNAL);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append("x", 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-04
FT_TEST(test_cpp_string_mutation_4)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    (void)owner.set_error(FT_ERR_INTERNAL);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(static_cast<const char *>(ft_nullptr), 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-08
FT_TEST(test_cpp_string_mutation_8)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    (void)owner.set_error(FT_ERR_INTERNAL);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.assign(3U, '\0'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned && owner._length == 3U);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "\0\0\0", 4U));
    return (1);
}

// CSM-09
FT_TEST(test_cpp_string_mutation_9)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    (void)owner.set_error(FT_ERR_INTERNAL);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.assign(static_cast<const char *>(ft_nullptr), 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-10
FT_TEST(test_cpp_string_mutation_10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    (void)owner.set_error(FT_ERR_INTERNAL);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.assign("x", 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(0U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "", 1U));
    return (1);
}

// CSM-13
FT_TEST(test_cpp_string_mutation_13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    (void)owner.set_error(FT_ERR_INTERNAL);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.clear());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(0U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "", 1U));
    return (1);
}

// CSM-15
FT_TEST(test_cpp_string_mutation_15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    (void)owner.set_error(FT_ERR_INTERNAL);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.erase(6U, 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-16
FT_TEST(test_cpp_string_mutation_16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    (void)owner.set_error(FT_ERR_INTERNAL);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.erase(2U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(4U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abef", 5U));
    return (1);
}

// CSM-17
FT_TEST(test_cpp_string_mutation_17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    (void)owner.set_error(FT_ERR_INTERNAL);
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.erase(2U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-05
FT_TEST(test_cpp_string_mutation_5)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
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
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    math_lock_trace trace(first, second, first, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.append(peer);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(0, std::strcmp(peer.c_str(), "abc"));
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abcdef"));
    return (1);
}

// CSM-06
FT_TEST(test_cpp_string_mutation_6)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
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
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    math_lock_trace trace(first, second, second, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.append(peer);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(0, std::strcmp(peer.c_str(), "abc"));
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abcdef"));
    return (1);
}

// CSM-12
FT_TEST(test_cpp_string_mutation_12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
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
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    math_lock_trace trace(first, second, second, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.assign(peer);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(0, std::strcmp(peer.c_str(), "abc"));
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abcdef"));
    return (1);
}

// CSM-14
FT_TEST(test_cpp_string_mutation_14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.clear();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-18
FT_TEST(test_cpp_string_mutation_18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.erase(2U, 1U);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-20
FT_TEST(test_cpp_string_mutation_20)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.resize_length(4U);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-22
FT_TEST(test_cpp_string_mutation_22)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.append('x');
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-23
FT_TEST(test_cpp_string_mutation_23)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.append("x", 1U);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-24
FT_TEST(test_cpp_string_mutation_24)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.assign(3U, 'x');
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-25
FT_TEST(test_cpp_string_mutation_25)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.assign("abc", 3U);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSM-26
FT_TEST(test_cpp_string_mutation_26)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    char *owned = static_cast<char *>(cma_malloc(7U));
    FT_ASSERT(owned != ft_nullptr);
    std::memcpy(owned, "abcdef", 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT(owner._data == owned);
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
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    math_lock_trace trace(first, second, first, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.assign(peer);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(0, std::strcmp(peer.c_str(), "abc"));
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abcdef"));
    return (1);
}
