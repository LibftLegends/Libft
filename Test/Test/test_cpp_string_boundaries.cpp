#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"

// CSI-01
FT_TEST(test_cpp_string_initialize_boundary_1)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<const char *>(ft_nullptr)));
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == ft_nullptr && owner._length == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

// CSI-02
FT_TEST(test_cpp_string_initialize_boundary_2)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(""));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._data == ft_nullptr && owner._length == 0U && owner._capacity == 0U);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(""));
    FT_ASSERT(owner._data != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(owner._data, ""));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

// CSI-03
FT_TEST(test_cpp_string_initialize_boundary_3)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    char input[] = "abc";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._data == ft_nullptr && owner._length == 0U && owner._capacity == 0U);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(7U, heap.control.denied_size);
    FT_ASSERT_EQ(0, std::memcmp(input, "abc", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(input));
    FT_ASSERT(owner._data != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(owner._data, "abc"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

// CSI-04
FT_TEST(test_cpp_string_initialize_boundary_4)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize("abc"));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._data == ft_nullptr && owner._length == 0U && owner._capacity == 0U);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(7U, heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("abc"));
    FT_ASSERT(owner._data != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(owner._data, "abc"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

// CSA-01
FT_TEST(test_cpp_string_alias_growth_1)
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
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.append(owner.data() + 2U, 3U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 1U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(owner.data() + 2U, 3U));
    FT_ASSERT(owner._capacity > 6U);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abcdefcde"));
    return (1);
}

// CSA-02
FT_TEST(test_cpp_string_alias_growth_2)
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
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.append(owner.data() + 3U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 1U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(owner.data() + 3U));
    FT_ASSERT(owner._capacity > 6U);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abcdefdef"));
    return (1);
}

// CSA-03
FT_TEST(test_cpp_string_alias_growth_3)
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
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.assign(owner.data(), owner.size()));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 1U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.assign(owner.data(), owner.size()));
    FT_ASSERT(owner._capacity > 6U);
    FT_ASSERT_EQ(0, std::strcmp(owner.c_str(), "abcdef"));
    return (1);
}

// CSZ-01
FT_TEST(test_cpp_string_terminator_boundary_1)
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
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.resize(FT_SYSTEM_SIZE_MAX));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}

// CSZ-02
FT_TEST(test_cpp_string_terminator_boundary_2)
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
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.assign(FT_SYSTEM_SIZE_MAX, 'x'));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT(owner._data == owned);
    FT_ASSERT_EQ(6U, owner._capacity);
    FT_ASSERT_EQ(6U, owner._length);
    FT_ASSERT_EQ(0, std::memcmp(owner._data, "abcdef", 7U));
    return (1);
}
