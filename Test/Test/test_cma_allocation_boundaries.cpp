#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

// CMA-10
FT_TEST(test_cma_realloc_null_source)
{
    void *block = cma_realloc(ft_nullptr, 37U);
    FT_ASSERT(block != ft_nullptr);
    const ft_size_t size = cma_alloc_size(block);
    std::memset(block, 0x37, 37U);
    const uint8_t last = static_cast<uint8_t *>(block)[36];
    cma_free(block);
    FT_ASSERT(size >= 37U);
    FT_ASSERT_EQ(0x37, last);
    return (1);
}

// CMA-11
FT_TEST(test_cma_realloc_zero_releases_input)
{
    void *block = cma_malloc(32U);
    FT_ASSERT(block != ft_nullptr);
    ft_size_t before = 0;
    ft_size_t after = 0;
    const int32_t initial = cma_get_stats(ft_nullptr, &before);
    void *result = cma_realloc(block, 0U);
    const int32_t final_status = cma_get_stats(ft_nullptr, &after);
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, final_status);
    FT_ASSERT_EQ(ft_nullptr, result);
    FT_ASSERT_EQ(before + 1U, after);
    return (1);
}

static int32_t check_aligned_rejection(ft_size_t alignment, ft_size_t size)
{
    ft_size_t before = 0;
    ft_size_t after = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&before, ft_nullptr));
    void *result = cma_aligned_alloc(alignment, size);
    const int32_t status = cma_get_stats(&after, ft_nullptr);
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(ft_nullptr, result);
    FT_ASSERT_EQ(before, after);
    return (1);
}

// CMA-18a
FT_TEST(test_cma_non_power_alignment)
{
    return (check_aligned_rejection(24U, 64U));
}

// CMA-18b
FT_TEST(test_cma_small_alignment)
{
    return (check_aligned_rejection(sizeof(void *) / 2U, 64U));
}

// CMA-20a
FT_TEST(test_cma_aligned_rounding_overflow)
{
    return (check_aligned_rejection(64U, FT_SYSTEM_SIZE_MAX));
}

// CMA-20b
FT_TEST(test_cma_aligned_page_overflow)
{
    return (check_aligned_rejection(4096U, FT_SYSTEM_SIZE_MAX - 4095U));
}

// CMA-21
FT_TEST(test_cma_free_null)
{
    ft_size_t before = 0;
    ft_size_t after = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(ft_nullptr, &before));
    cma_free(ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(ft_nullptr, &after));
    FT_ASSERT_EQ(before, after);
    return (1);
}

// CMA-29
FT_TEST(test_cma_checked_free_null)
{
    ft_size_t before = 0;
    ft_size_t after = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(ft_nullptr, &before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_checked_free(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(ft_nullptr, &after));
    FT_ASSERT_EQ(before, after);
    return (1);
}

// CMA-32a
FT_TEST(test_cma_free_double_null)
{
    ft_size_t before = 0;
    ft_size_t after = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(ft_nullptr, &before));
    cma_free_double(ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(ft_nullptr, &after));
    FT_ASSERT_EQ(before, after);
    return (1);
}

// CNP-O11
FT_TEST(test_cma_wipe_null)
{
    ft_size_t before = 0;
    ft_size_t after = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(ft_nullptr, &before));
    g_cma_secure_wipe_size_for_test = 0U;
    cma_bzero_and_free(ft_nullptr);
    FT_ASSERT_EQ(0U, g_cma_secure_wipe_size_for_test);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(ft_nullptr, &after));
    FT_ASSERT_EQ(before, after);
    return (1);
}

// CMA-45c
FT_TEST(test_cma_stats_no_outputs)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(ft_nullptr, ft_nullptr));
    return (1);
}

// CMA-46b
FT_TEST(test_cma_extended_stats_no_outputs)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_extended_stats(ft_nullptr,
        ft_nullptr, ft_nullptr, ft_nullptr));
    return (1);
}

// CNP-O10
FT_TEST(test_cma_wipe_small_payload)
{
    void *block = cma_malloc(32U);
    FT_ASSERT(block != ft_nullptr);
    const ft_size_t size = cma_alloc_size(block);
    ft_bool acquired = FT_FALSE;
    ft_bool small = FT_FALSE;
    int32_t unlocked = FT_ERR_INVALID_STATE;
    const int32_t locked = cma_lock_allocator_arena(&acquired);
    if (locked == FT_ERR_SUCCESS)
    {
        small = cma_small_arena_owns_pointer_locked(block);
        unlocked = cma_unlock_allocator(acquired);
    }
    std::memset(block, 0x5A, 32U);
    ft_size_t before = 0;
    ft_size_t after = 0;
    const int32_t initial = cma_get_stats(ft_nullptr, &before);
    g_cma_secure_wipe_size_for_test = 0U;
    cma_bzero_and_free(block);
    const ft_size_t wiped = g_cma_secure_wipe_size_for_test;
    g_cma_secure_wipe_size_for_test = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(ft_nullptr, &after));
    FT_ASSERT_EQ(before + 1U, after);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, locked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unlocked);
    FT_ASSERT_EQ(FT_TRUE, small);
    FT_ASSERT(size >= 32U);
    FT_ASSERT_EQ(size, wiped);
    return (1);
}

// CNP-O12
FT_TEST(test_cma_aligned_zero_size)
{
    void *block = cma_aligned_alloc(64U, 0U);
    FT_ASSERT(block != ft_nullptr);
    const uintptr_t address = reinterpret_cast<uintptr_t>(block);
    const ft_size_t size = cma_alloc_size(block);
    *static_cast<uint8_t *>(block) = 42U;
    cma_free(block);
    FT_ASSERT_EQ(0U, address % 64U);
    FT_ASSERT(size >= 1U);
    return (1);
}

// CMT-O12
FT_TEST(test_cma_clear_disabled_backend)
{
    FT_ASSERT_EQ(FT_FALSE, cma_backend_is_enabled());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_clear_backend());
    FT_ASSERT_EQ(FT_FALSE, cma_backend_is_enabled());
    void *block = cma_malloc(32U);
    FT_ASSERT(block != ft_nullptr);
    const ft_size_t size = cma_alloc_size(block);
    cma_free(block);
    FT_ASSERT(size >= 32U);
    return (1);
}
