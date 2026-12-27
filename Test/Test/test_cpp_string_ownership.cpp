#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"

// CSW-01
FT_TEST(test_cpp_string_fill_zero)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(0U, 'x'));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._data != ft_nullptr && owner._length == 0U && owner._data[0] == 0);
    FT_ASSERT_EQ(1U, heap.control.request_bytes[0]);
    return (1);
}

// CSW-02
FT_TEST(test_cpp_string_fill_denied_0)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(0U, 'x'));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(0U, 'x'));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

// CSW-03
FT_TEST(test_cpp_string_fill_denied_3)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(3U, 'x'));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(17U, heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U, 'x'));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(3U, owner.size());
    return (1);
}

// CSW-04
FT_TEST(test_cpp_string_destroyed_fill)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U, 'x'));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "xxx", 4U));
    return (1);
}

// CSW-05
FT_TEST(test_cpp_string_duplicate_overload_5)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_string::initialize",
        "ft_string::initialize", [&]() { (void)owner.initialize(3U, 'x'); },
        [&]() { return (owner._length == 3U && std::memcmp(owner._data, "abc", 4U) == 0); }));
    return (1);
}

// CSW-06
FT_TEST(test_cpp_string_duplicate_overload_6)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_string::initialize",
        "ft_string::initialize", [&]() { (void)owner.initialize("new"); },
        [&]() { return (owner._length == 3U && std::memcmp(owner._data, "abc", 4U) == 0); }));
    return (1);
}

// CSW-07
FT_TEST(test_cpp_string_reset_destroyed_storage)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(owner._data == ft_nullptr && owner._length == 0U);
    return (1);
}

// CSW-08
FT_TEST(test_cpp_string_from_error_owner_8)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string *value = ft_string::from_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(ft_string), heap.control.request_bytes[0]);
    FT_ASSERT(value != ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, value->_initialised_state);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, value->get_error());
    FT_ASSERT_EQ(0U, value->size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value->destroy());
    delete value;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CSW-09
FT_TEST(test_cpp_string_from_error_owner_9)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    ft_string *value = ft_string::from_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(ft_string), heap.control.request_bytes[0]);
    FT_ASSERT(value == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CSW-10
FT_TEST(test_cpp_string_mutex_denied_10)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const auto status = owner.enable_thread_safety();
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(status, owner.get_error());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    return (1);
}

// CSW-11
FT_TEST(test_cpp_string_mutex_denied_11)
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
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const auto status = owner.enable_thread_safety();
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(status, owner.get_error());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    return (1);
}

// CSW-12
FT_TEST(test_cpp_string_enable_idempotent)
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
    const auto *original = owner._mutex;
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(original != ft_nullptr && original == owner._mutex);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSW-13
FT_TEST(test_cpp_string_disable_absent)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

// CSW-14
FT_TEST(test_cpp_string_enable_destroyed)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::enable_thread_safety",
        "ft_string::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CSW-15
FT_TEST(test_cpp_string_disable_destroyed)
{
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::disable_thread_safety",
        "ft_string::disable_thread_safety", [&]() { (void)owner.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// CSW-16
FT_TEST(test_cpp_string_scope_release)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    {
        ft_string owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CSW-17
FT_TEST(test_cpp_string_destroy_reported_error)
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
    const auto previous = pt_recursive_mutex_after_destroy_for_test;
    static thread_local const pt_recursive_mutex *target;
    target = owner._mutex;
    pt_recursive_mutex_after_destroy_for_test = [](const pt_recursive_mutex *mutex) -> int32_t {
        if (mutex != target)
            return (FT_ERR_SUCCESS);
        target = ft_nullptr;
        return (FT_ERR_INTERNAL);
    };
    const auto result = owner.destroy();
    pt_recursive_mutex_after_destroy_for_test = previous;
    FT_ASSERT(target == ft_nullptr && owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(result, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(owner._data == ft_nullptr && !owner._capacity && !owner._length);
    return (1);
}

// CSW-18
FT_TEST(test_cpp_string_disable_thread_safety_reported_error)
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
    const auto previous = pt_recursive_mutex_after_destroy_for_test;
    static thread_local const pt_recursive_mutex *target;
    target = owner._mutex;
    pt_recursive_mutex_after_destroy_for_test = [](const pt_recursive_mutex *mutex) -> int32_t {
        if (mutex != target)
            return (FT_ERR_SUCCESS);
        target = ft_nullptr;
        return (FT_ERR_INTERNAL);
    };
    const auto result = owner.disable_thread_safety();
    pt_recursive_mutex_after_destroy_for_test = previous;
    FT_ASSERT(target == ft_nullptr && owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(result, owner.get_error());
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// CSW-19
FT_TEST(test_cpp_string_adopt_buffer_19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    char *incoming = static_cast<char *>(cma_malloc(4U));
    FT_ASSERT(incoming != ft_nullptr);
    std::memcpy(incoming, "xyz", 4U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, incoming, 3U));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._data == incoming && owner._length == 3U);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "xyz", 4U));
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CSW-20
FT_TEST(test_cpp_string_adopt_buffer_20)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    char *incoming = static_cast<char *>(cma_malloc(4U));
    FT_ASSERT(incoming != ft_nullptr);
    std::memcpy(incoming, "xyz", 4U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, incoming, 3U));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._data == incoming && owner._length == 3U);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "xyz", 4U));
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CSW-21
FT_TEST(test_cpp_string_adopt_buffer_21)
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
    char *incoming = static_cast<char *>(cma_malloc(4U));
    FT_ASSERT(incoming != ft_nullptr);
    std::memcpy(incoming, "xyz", 4U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, incoming, 3U));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._data == incoming && owner._length == 3U);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "xyz", 4U));
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CSW-22
FT_TEST(test_cpp_string_adopt_buffer_22)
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
    char *incoming = static_cast<char *>(cma_malloc(4U));
    FT_ASSERT(incoming != ft_nullptr);
    std::memcpy(incoming, "xyz", 4U);
    char *previous = owned;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, incoming, 3U, &previous));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._data == incoming && owner._length == 3U);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "xyz", 4U));
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT(previous == owned);
    cma_free(previous);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CSW-23
FT_TEST(test_cpp_string_adopt_buffer_23)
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
    char *previous = owned;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U, &previous));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT(previous == ft_nullptr);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CSW-24
FT_TEST(test_cpp_string_adopt_buffer_24)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_string_take_owned_buffer(owner, owned, 6U));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CSW-25
FT_TEST(test_cpp_string_adopt_buffer_25)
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
    char *previous = owned;
    const auto status = ft_string_take_owned_buffer(owner, ft_nullptr, 3U, &previous);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT(previous == owned);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CSW-26
FT_TEST(test_cpp_string_adopt_buffer_26)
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
    char *incoming = static_cast<char *>(cma_malloc(4U));
    FT_ASSERT(incoming != ft_nullptr);
    std::memcpy(incoming, "xyz", 4U);
    char *previous = owned;
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex);
    const auto status = ft_string_take_owned_buffer(owner, incoming, 3U, &previous);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT(previous == owned);
    FT_ASSERT_EQ(3U, heap.control.allocation_slots);
    cma_free(incoming);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// CSW-27
FT_TEST(test_cpp_string_adopt_buffer_27)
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
    char *incoming = static_cast<char *>(cma_malloc(4U));
    FT_ASSERT(incoming != ft_nullptr);
    std::memcpy(incoming, "xyz", 4U);
    char *previous = owned;
    const auto status = ft_string_take_owned_buffer(owner, incoming, FT_SYSTEM_SIZE_MAX, &previous);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT(previous == owned);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    cma_free(incoming);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
