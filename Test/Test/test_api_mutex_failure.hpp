#pragma once
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"

namespace
{
template <typename Owner>
int32_t api_mutex_failure(Owner &owner, parser_heap &heap, ft_bool native)
{
    const ft_size_t before = heap.control.allocation_slots;
    const ft_size_t attempts = heap.control.allocation_attempts;
    const auto previous = pt_recursive_mutex_fail_native_allocation_for_test;
    if (!native)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    }
    pt_recursive_mutex_fail_native_allocation_for_test = native;
    const int32_t result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    if (!native)
    {
        FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}
}
