#ifndef TEST_GAME_ALLOCATION_FIXTURE_HPP
#define TEST_GAME_ALLOCATION_FIXTURE_HPP

#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"

template <typename Operation>
static int32_t check_game_allocation_failure(ft_size_t call, Operation operation,
    ft_size_t expected_size = 0U)
{
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, call));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t result = operation();
    const ft_size_t live = controller.allocation_slots;
    const ft_size_t denied = controller.denied_size;
    const ft_size_t attempts = controller.allocation_attempts;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(call, attempts);
    FT_ASSERT(denied > 0U);
    if (expected_size != 0U)
        FT_ASSERT_EQ(expected_size, denied);
    FT_ASSERT_EQ(0U, live);
    return (1);
}

template <typename Owner>
static int32_t check_game_mutex_retry(ft_bool native)
{
    Owner owner;
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    if (!native)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
            controller, TEST_CMA_FAILURE_ALLOCATE));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const auto previous = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = native;
    const int32_t result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = previous;
    const ft_size_t live = controller.allocation_slots;
    const ft_size_t denied = controller.denied_size;
    const ft_size_t attempts = controller.allocation_attempts;
    const ft_bool published = owner.is_thread_safe();
    if (published)
        (void)owner.disable_thread_safety();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_FALSE, published);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT(attempts > 0U);
    if (native)
        FT_ASSERT_EQ(FT_TRUE, consumed);
    else
        FT_ASSERT_EQ(sizeof(pt_recursive_mutex), denied);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

#endif
