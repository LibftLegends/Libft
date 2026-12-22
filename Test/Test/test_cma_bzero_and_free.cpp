#include "../test_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_cma_bzero_and_free_wipes_only_the_large_allocation_payload)
{
    const ft_size_t requested_size = CMA_SMALL_ARENA_MAX_ALLOCATION + 1U;
    void *allocation = cma_malloc(requested_size);
    FT_ASSERT(allocation != ft_nullptr);

    ft_memset(allocation, 0x5A, requested_size);
    const ft_size_t payload_size = cma_alloc_size(allocation);
    g_cma_secure_wipe_size_for_test = 0U;
    cma_bzero_and_free(allocation);
    const ft_size_t wiped_size = g_cma_secure_wipe_size_for_test;
    g_cma_secure_wipe_size_for_test = 0U;

    FT_ASSERT(payload_size >= requested_size);
    FT_ASSERT_EQ(payload_size, wiped_size);
    return (1);
}
