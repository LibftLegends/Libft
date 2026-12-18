#include "../test_internal.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

int test_cma_checked_free_basic(void)
{
    void *memory_pointer;

    memory_pointer = cma_malloc(32);
    if (!memory_pointer)
        return (0);
    if (cma_checked_free(memory_pointer) != 0)
        return (0);
    return (1);
}

int test_cma_checked_free_offset(void)
{
    char *memory_pointer;

    memory_pointer = static_cast<char *>(cma_malloc(32));
    if (!memory_pointer)
        return (0);
    ft_memset(memory_pointer, 0x37, 32U);
    const int32_t status = cma_checked_free(memory_pointer + 10);
    const ft_bool owned = cma_alloc_size(memory_pointer) >= 32U;
    ft_size_t index = 0;
    while (owned && index < 32U && memory_pointer[index] == 0x37)
        ++index;
    if (owned)
        cma_free(memory_pointer);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(32U, index);
    return (1);
}

int test_cma_checked_free_invalid(void)
{
    int32_t local_variable = 0;
    ft_size_t allocations = 0;
    ft_size_t frees = 0;
    ft_size_t current = 0;
    ft_size_t peak = 0;
    ft_size_t after_allocations = 0;
    ft_size_t after_frees = 0;
    ft_size_t after_current = 0;
    ft_size_t after_peak = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        cma_get_extended_stats(&allocations, &frees, &current, &peak));
    const int32_t status = cma_checked_free(&local_variable);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_extended_stats(&after_allocations,
        &after_frees, &after_current, &after_peak));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(allocations, after_allocations);
    FT_ASSERT_EQ(frees, after_frees);
    FT_ASSERT_EQ(current, after_current);
    FT_ASSERT_EQ(peak, after_peak);
    return (1);
}

FT_TEST(test_cma_core_checked_free_basic)
{
    FT_ASSERT_EQ(1, test_cma_checked_free_basic());
    return (1);
}

FT_TEST(test_cma_core_checked_free_offset)
{
    FT_ASSERT_EQ(1, test_cma_checked_free_offset());
    return (1);
}

FT_TEST(test_cma_core_checked_free_invalid)
{
    FT_ASSERT_EQ(1, test_cma_checked_free_invalid());
    return (1);
}
