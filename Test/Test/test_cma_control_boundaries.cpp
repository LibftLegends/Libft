#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"

static int32_t check_quiescent_transition(ft_bool target, ft_bool timed)
{
    const ft_bool initial = cma_is_thread_safe_enabled();
    int32_t setup;
    int32_t status;

    if (target)
        setup = cma_disable_thread_safety_timed(1000U);
    else
        setup = cma_enable_thread_safety_timed(1000U);
    const ft_bool before = cma_is_thread_safe_enabled();
    if (timed)
        status = cma_set_thread_safety_timed(target, 1000U);
    else
        status = cma_try_set_thread_safety(target);
    const ft_bool after = cma_is_thread_safe_enabled();
    const int32_t restored = cma_set_thread_safety(initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup);
    FT_ASSERT(before != target);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(target, after);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    return (1);
}

// CMA-58a
FT_TEST(test_cma_try_enable)
{
    return (check_quiescent_transition(FT_TRUE, FT_FALSE));
}

// CMA-58b
FT_TEST(test_cma_try_disable)
{
    return (check_quiescent_transition(FT_FALSE, FT_FALSE));
}

// CMA-62a
FT_TEST(test_cma_timed_enable)
{
    return (check_quiescent_transition(FT_TRUE, FT_TRUE));
}

// CMA-62b
FT_TEST(test_cma_timed_disable)
{
    return (check_quiescent_transition(FT_FALSE, FT_TRUE));
}

// CMA-58c
FT_TEST(test_cma_try_disable_nested)
{
    const ft_bool initial = cma_is_thread_safe_enabled();
    ft_bool acquired = FT_FALSE;
    const int32_t setup = cma_enable_thread_safety_timed(1000U);
    const int32_t locked = cma_lock_allocator(&acquired);
    const int32_t status = cma_try_set_thread_safety(FT_FALSE);
    const ft_bool enabled = cma_is_thread_safe_enabled();
    int32_t unlocked = FT_ERR_INVALID_STATE;
    if (locked == FT_ERR_SUCCESS)
        unlocked = cma_unlock_allocator(acquired);
    const int32_t restored = cma_set_thread_safety(initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, locked);
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, status);
    FT_ASSERT_EQ(FT_TRUE, enabled);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unlocked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    return (1);
}

static int32_t check_stats_lock_failure(ft_bool extended)
{
    const ft_bool initial = cma_is_thread_safe_enabled();
    const int32_t setup = cma_enable_thread_safety_timed(1000U);
    ft_size_t allocations = 101U;
    ft_size_t frees = 102U;
    ft_size_t current = 103U;
    ft_size_t peak = 104U;
    int32_t status;

    g_cma_last_arena_mutex_error_for_test = FT_ERR_SUCCESS;
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    if (extended)
        status = cma_get_extended_stats(&allocations, &frees, &current, &peak);
    else
        status = cma_get_stats(&allocations, &frees);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    const int32_t underlying = g_cma_last_arena_mutex_error_for_test;
    g_cma_last_arena_mutex_error_for_test = FT_ERR_SUCCESS;
    const int32_t restored = cma_set_thread_safety(initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, underlying);
    FT_ASSERT_EQ(101U, allocations);
    FT_ASSERT_EQ(102U, frees);
    FT_ASSERT_EQ(103U, current);
    FT_ASSERT_EQ(104U, peak);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    return (1);
}

// CMA-61a
FT_TEST(test_cma_stats_lock_failure)
{
    return (check_stats_lock_failure(FT_FALSE));
}

// CMA-61b
FT_TEST(test_cma_extended_stats_lock_failure)
{
    return (check_stats_lock_failure(FT_TRUE));
}

static int32_t check_free_lock_failure(ft_bool wipe)
{
    const ft_bool initial = cma_is_thread_safe_enabled();
    void *block = cma_malloc(8U);

    FT_ASSERT(block != ft_nullptr);
    std::memcpy(block, "payload", 8U);
    const ft_size_t size = cma_alloc_size(block);
    const int32_t setup = cma_enable_thread_safety_timed(1000U);
    int32_t status = FT_ERR_SUCCESS;
    g_cma_last_arena_mutex_error_for_test = FT_ERR_SUCCESS;
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    if (wipe)
        cma_bzero_and_free(block);
    else
        status = cma_checked_free(block);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    const int32_t underlying = g_cma_last_arena_mutex_error_for_test;
    g_cma_last_arena_mutex_error_for_test = FT_ERR_SUCCESS;
    const ft_bool owned = size >= 8U && cma_alloc_size(block) == size;
    const ft_bool preserved = owned && std::memcmp(block, "payload", 8U) == 0;
    int32_t retry = FT_ERR_SUCCESS;
    if (owned && wipe)
        cma_bzero_and_free(block);
    else if (owned)
        retry = cma_checked_free(block);
    const int32_t restored = cma_set_thread_safety(initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup);
    if (!wipe)
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, underlying);
    FT_ASSERT_EQ(FT_TRUE, preserved);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    return (1);
}

// CMT-O03
FT_TEST(test_cma_checked_free_lock_failure)
{
    return (check_free_lock_failure(FT_FALSE));
}

// CMT-O04
FT_TEST(test_cma_wipe_lock_failure)
{
    return (check_free_lock_failure(FT_TRUE));
}

// CMT-L01
FT_TEST(test_cma_enable_mutex_storage_failure)
{
    const ft_bool initial = cma_is_thread_safe_enabled();
    const int32_t setup = cma_disable_thread_safety_timed(1000U);
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const int32_t status = cma_enable_thread_safety_timed(1000U);
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = false;
    const ft_bool enabled = cma_is_thread_safe_enabled();
    const ft_bool pending = cma_allocator_transition_pending_for_test();
    const int32_t retry = cma_enable_thread_safety_timed(1000U);
    const int32_t restored = cma_set_thread_safety(initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup);
    FT_ASSERT_EQ(FT_TRUE, consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_FALSE, enabled);
    FT_ASSERT_EQ(FT_FALSE, pending);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    return (1);
}

// CMT-L02
FT_TEST(test_cma_backend_mutex_storage_failure)
{
    test_cma_failure_controller controller;
    const ft_bool initial = cma_is_thread_safe_enabled();
    FT_ASSERT_EQ(FT_FALSE, cma_backend_is_enabled());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const cma_backend_hooks hooks = controller.hooks;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    const int32_t setup = cma_disable_thread_safety_timed(1000U);
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const int32_t status = cma_set_backend(&hooks);
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = false;
    const ft_bool enabled = cma_is_thread_safe_enabled();
    const ft_bool published = cma_backend_is_enabled();
    const int32_t cleared = cma_clear_backend();
    const int32_t restored = cma_set_thread_safety(initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup);
    FT_ASSERT_EQ(FT_TRUE, consumed);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, status);
    FT_ASSERT_EQ(FT_FALSE, enabled);
    FT_ASSERT_EQ(FT_FALSE, published);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleared);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    return (1);
}
