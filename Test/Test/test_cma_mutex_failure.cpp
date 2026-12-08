#include "../test_internal.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <atomic>

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include <cstring>
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_cma_lock_allocator_mutex_lock_failure)
{
    ft_bool lock_acquired;

    lock_acquired = FT_FALSE;

    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    int32_t lock_result = cma_lock_allocator(&lock_acquired);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, lock_result);
    FT_ASSERT_EQ(FT_FALSE, lock_acquired);
    return (1);
}

FT_TEST(test_cma_malloc_mutex_lock_failure)
{
    ft_bool thread_safety_before = cma_is_thread_safe_enabled();
    const int32_t thread_safety_setup_error = cma_set_thread_safety(FT_TRUE);
    cma_malloc_failure failure;
    int32_t arena_mutex_error;
    int32_t thread_safety_restore_error;
    void *allocation;

    cma_set_alloc_limit(0U);
    g_cma_last_arena_mutex_error_for_test = FT_ERR_SUCCESS;
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    allocation = cma_malloc(32U);
    failure = g_cma_malloc_failure_for_test;
    arena_mutex_error = g_cma_last_arena_mutex_error_for_test;
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    cma_set_alloc_limit(0U);
    thread_safety_restore_error = cma_set_thread_safety(thread_safety_before);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, thread_safety_setup_error);
    FT_ASSERT_EQ(ft_nullptr, allocation);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, failure.error);
    FT_ASSERT_EQ(32U, failure.size);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, arena_mutex_error);
    FT_ASSERT(failure.phase != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp("arena lock", failure.phase));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, thread_safety_restore_error);
    return (1);
}

FT_TEST(test_cma_realloc_mutex_lock_failure)
{
    ft_bool thread_safety_before = cma_is_thread_safe_enabled();
    const int32_t thread_safety_setup_error = cma_set_thread_safety(FT_TRUE);
    char expected_contents[32];
    ft_size_t original_block_size = 0U;
    ft_size_t block_size_after_failure = 0U;
    int32_t original_size_status;
    int32_t size_after_failure_status;
    ft_bool contents_unchanged;
    int32_t arena_mutex_error;
    int32_t thread_safety_restore_error;
    void *allocation;
    void *reallocation;

    allocation = cma_malloc(sizeof(expected_contents));
    if (allocation == ft_nullptr)
    {
        (void)cma_set_thread_safety(thread_safety_before);
        return (0);
    }
    std::memset(expected_contents, 0x5A, sizeof(expected_contents));
    std::memcpy(allocation, expected_contents, sizeof(expected_contents));
    original_size_status = cma_checked_block_size(allocation,
        &original_block_size);
    g_cma_last_arena_mutex_error_for_test = FT_ERR_SUCCESS;
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    reallocation = cma_realloc(allocation, 64U);
    arena_mutex_error = g_cma_last_arena_mutex_error_for_test;
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    size_after_failure_status = cma_checked_block_size(allocation,
        &block_size_after_failure);
    contents_unchanged = static_cast<ft_bool>(std::memcmp(allocation,
        expected_contents, sizeof(expected_contents)) == 0);
    cma_free(allocation);
    thread_safety_restore_error = cma_set_thread_safety(thread_safety_before);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, thread_safety_setup_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original_size_status);
    FT_ASSERT_EQ(ft_nullptr, reallocation);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, arena_mutex_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, size_after_failure_status);
    FT_ASSERT_EQ(original_block_size, block_size_after_failure);
    FT_ASSERT_EQ(FT_TRUE, contents_unchanged);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, thread_safety_restore_error);
    return (1);
}

FT_TEST(test_cma_checked_block_size_mutex_lock_failure)
{
    ft_bool thread_safety_before = cma_is_thread_safe_enabled();
    const int32_t thread_safety_setup_error = cma_set_thread_safety(FT_TRUE);
    void *allocation = cma_malloc(32U);
    ft_size_t original_block_size = 0U;
    ft_size_t failed_block_size = FT_SYSTEM_SIZE_MAX;
    ft_size_t block_size_after_failure = 0U;
    int32_t original_size_status = FT_ERR_INTERNAL;
    int32_t failure_status = FT_ERR_INTERNAL;
    int32_t size_after_failure_status = FT_ERR_INTERNAL;
    int32_t arena_mutex_error;
    int32_t thread_safety_restore_error;

    if (allocation != ft_nullptr)
        original_size_status = cma_checked_block_size(allocation,
            &original_block_size);
    g_cma_last_arena_mutex_error_for_test = FT_ERR_SUCCESS;
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    if (allocation != ft_nullptr)
        failure_status = cma_checked_block_size(allocation,
            &failed_block_size);
    arena_mutex_error = g_cma_last_arena_mutex_error_for_test;
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    if (allocation != ft_nullptr)
    {
        size_after_failure_status = cma_checked_block_size(allocation,
            &block_size_after_failure);
        cma_free(allocation);
    }
    thread_safety_restore_error = cma_set_thread_safety(thread_safety_before);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, thread_safety_setup_error);
    FT_ASSERT(allocation != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original_size_status);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, failure_status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, arena_mutex_error);
    FT_ASSERT_EQ(0U, failed_block_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, size_after_failure_status);
    FT_ASSERT_EQ(original_block_size, block_size_after_failure);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, thread_safety_restore_error);
    return (1);
}
