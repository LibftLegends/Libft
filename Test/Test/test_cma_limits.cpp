#include "../test_internal.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#include "../../Modules/Basic/limits.hpp"
#include <cstring>
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_cma_set_alloc_limit_updates_limit)
{
    const int32_t set_status = cma_set_alloc_limit(64U);
    const ft_size_t active_limit = g_cma_alloc_limit.load(std::memory_order_relaxed);
    const int32_t reset_status = cma_set_alloc_limit(0U);
    const ft_size_t reset_limit = g_cma_alloc_limit.load(std::memory_order_relaxed);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, set_status);
    FT_ASSERT_EQ(64U, active_limit);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset_status);
    FT_ASSERT_EQ(0U, reset_limit);
    return (1);
}

FT_TEST(test_cma_limit_blocks_large_allocations_with_lock)
{
    void    *allocation;
    ft_bool thread_safety_before;
    int32_t thread_safety_error;

    thread_safety_before = cma_is_thread_safe_enabled();
    const int32_t enable_status = cma_set_thread_safety(FT_TRUE);
    cma_set_alloc_limit(16);
    allocation = cma_malloc(32);
    const ft_bool allocation_blocked = static_cast<ft_bool>(allocation == ft_nullptr);
    cma_set_alloc_limit(0);
    cma_free(allocation);
    thread_safety_error = cma_set_thread_safety(thread_safety_before);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, enable_status);
    FT_ASSERT_EQ(FT_TRUE, allocation_blocked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, thread_safety_error);
    return (1);
}

FT_TEST(test_cma_limit_blocks_large_allocations_without_lock)
{
    void    *allowed_allocation;
    void    *blocked_allocation;
    ft_bool thread_safety_before;
    int32_t thread_safety_error;

    thread_safety_before = cma_is_thread_safe_enabled();
    const int32_t disable_status = cma_set_thread_safety(FT_FALSE);
    cma_set_alloc_limit(64);
    allowed_allocation = cma_malloc(32);
    blocked_allocation = ft_nullptr;
    if (allowed_allocation != ft_nullptr)
        blocked_allocation = cma_malloc(96);
    const ft_bool allocated_below_limit = static_cast<ft_bool>(allowed_allocation != ft_nullptr);
    const ft_bool allocated_above_limit = static_cast<ft_bool>(blocked_allocation != ft_nullptr);
    cma_set_alloc_limit(0);
    cma_free(allowed_allocation);
    cma_free(blocked_allocation);
    thread_safety_error = cma_set_thread_safety(thread_safety_before);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, disable_status);
    FT_ASSERT_EQ(FT_TRUE, allocated_below_limit);
    FT_ASSERT_EQ(FT_FALSE, allocated_above_limit);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, thread_safety_error);
    return (1);
}

FT_TEST(test_cma_limit_allows_boundary_and_reports_exceeded_request)
{
    void *boundary_allocation;
    void *exceeded_allocation;
    ft_size_t failure_size;
    ft_size_t failure_limit;
    int32_t failure_error;
    const char *failure_phase;
    cma_set_alloc_limit(32U);
    boundary_allocation = cma_malloc(32U);
    exceeded_allocation = cma_malloc(33U);
    const ft_bool boundary_succeeded = static_cast<ft_bool>(boundary_allocation != ft_nullptr);
    const ft_bool exceeded_succeeded = static_cast<ft_bool>(exceeded_allocation != ft_nullptr);
    failure_size = g_cma_malloc_failure_for_test.size;
    failure_limit = g_cma_malloc_failure_for_test.allocation_limit;
    failure_error = g_cma_malloc_failure_for_test.error;
    failure_phase = g_cma_malloc_failure_for_test.phase;
    cma_set_alloc_limit(0U);
    cma_free(boundary_allocation);
    cma_free(exceeded_allocation);

    FT_ASSERT_EQ(FT_TRUE, boundary_succeeded);
    FT_ASSERT_EQ(FT_FALSE, exceeded_succeeded);
    FT_ASSERT_EQ(33U, failure_size);
    FT_ASSERT_EQ(32U, failure_limit);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure_error);
    FT_ASSERT(failure_phase != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp("allocation limit", failure_phase));
    return (1);
}
