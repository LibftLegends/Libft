#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

static constexpr ft_size_t native_request = PAGE_SIZE * 2U;

struct native_stats
{
    ft_size_t allocations;
    ft_size_t frees;
    ft_size_t current;
    ft_size_t peak;
    uint64_t generation;
    Page *head;
};

static ft_bool snapshot_native_stats(native_stats &stats)
{
    stats.head = page_list;
    stats.generation = g_cma_page_generation;
    return (cma_get_extended_stats(&stats.allocations, &stats.frees,
        &stats.current, &stats.peak) == FT_ERR_SUCCESS);
}

static ft_bool native_stats_preserved(const native_stats &before)
{
    native_stats after = {};
    return (snapshot_native_stats(after)
        && before.head == after.head && before.generation == after.generation
        && before.allocations == after.allocations && before.frees == after.frees
        && before.current == after.current && before.peak == after.peak);
}

static ft_bool prepare_native_request(native_stats &before)
{
    ft_bool acquired = FT_FALSE;
    if (cma_backend_is_enabled() || cma_lock_allocator(&acquired) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    const ft_bool available = find_free_block(native_request) == ft_nullptr;
    const int32_t unlocked = cma_unlock_allocator(acquired);
    return (available && unlocked == FT_ERR_SUCCESS
        && g_cma_metadata_access_depth == 0 && snapshot_native_stats(before));
}

static void arm_native_failure(cma_native_site site)
{
    g_cma_native_probe = {};
    g_cma_native_probe.pending = site;
    g_cma_malloc_failure_for_test = {};
    return ;
}

static cma_native_probe disarm_native_failure(void)
{
    const cma_native_probe observed = g_cma_native_probe;
    g_cma_native_probe = {};
    g_cma_malloc_failure_for_test = {};
    return (observed);
}

static int32_t check_malloc_failure(cma_native_site site,
    uint32_t payload_releases, uint32_t descriptor_releases)
{
    native_stats before = {};
    FT_ASSERT(prepare_native_request(before));
    arm_native_failure(site);
    void *result = cma_malloc(native_request);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const cma_native_probe probe = disarm_native_failure();
    const ft_bool unchanged = native_stats_preserved(before);
    const int64_t depth = g_cma_metadata_access_depth;
    if (result != ft_nullptr)
        cma_free(result);
    void *retry = cma_malloc(native_request);
    const ft_bool recovered = retry != ft_nullptr
        && cma_alloc_size(retry) >= native_request;
    cma_free(retry);
    FT_ASSERT_EQ(ft_nullptr, result);
    FT_ASSERT_EQ(site, probe.hit);
    FT_ASSERT_EQ(payload_releases, probe.payload_releases);
    FT_ASSERT_EQ(descriptor_releases, probe.descriptor_releases);
    FT_ASSERT(unchanged);
    FT_ASSERT_EQ(0, depth);
    FT_ASSERT_EQ(native_request, failure.size);
    FT_ASSERT(failure.phase != ft_nullptr);
    if (site == CMA_NATIVE_WRITE_ENABLE)
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, failure.error);
        FT_ASSERT_EQ(0, std::strcmp("metadata guard", failure.phase));
    }
    else
    {
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
        FT_ASSERT_EQ(0, std::strcmp("page creation", failure.phase));
    }
    FT_ASSERT(recovered);
    return (1);
}

static int32_t check_aligned_failure(cma_native_site site)
{
    native_stats before = {};
    FT_ASSERT(prepare_native_request(before));
    arm_native_failure(site);
    void *block = cma_aligned_alloc(256U, native_request);
    const cma_native_probe probe = disarm_native_failure();
    const ft_bool unchanged = native_stats_preserved(before);
    if (block != ft_nullptr)
        cma_free(block);
    void *retry = cma_aligned_alloc(256U, native_request);
    const ft_bool recovered = retry != ft_nullptr
        && reinterpret_cast<uintptr_t>(retry) % 256U == 0U
        && cma_alloc_size(retry) >= native_request;
    cma_free(retry);
    FT_ASSERT_EQ(ft_nullptr, block);
    FT_ASSERT_EQ(site, probe.hit);
    FT_ASSERT(unchanged);
    FT_ASSERT(recovered);
    return (1);
}

static int32_t check_live_failure(cma_native_site site, ft_bool releasing)
{
    native_stats before = {};
    void *block = cma_malloc(512U);
    FT_ASSERT(block != ft_nullptr);
    const ft_size_t size = cma_alloc_size(block);
    uint8_t seed[512];
    std::memset(seed, 0x5C, sizeof(seed));
    std::memcpy(block, seed, sizeof(seed));
    if (!prepare_native_request(before))
    {
        cma_free(block);
        return (0);
    }
    void *replacement = ft_nullptr;
    int32_t status = FT_ERR_INVALID_STATE;
    arm_native_failure(site);
    if (releasing)
        status = cma_checked_free(block);
    else
        replacement = cma_realloc(block, native_request);
    const cma_native_probe probe = disarm_native_failure();
    const ft_bool unchanged = native_stats_preserved(before);
    const ft_bool retained = status != FT_ERR_SUCCESS && replacement == ft_nullptr
        && size >= sizeof(seed) && cma_alloc_size(block) == size
        && std::memcmp(block, seed, sizeof(seed)) == 0;
    if (replacement != ft_nullptr)
        cma_free(replacement);
    else if (retained)
        cma_free(block);
    FT_ASSERT_EQ(site, probe.hit);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, status);
    FT_ASSERT_EQ(ft_nullptr, replacement);
    FT_ASSERT(unchanged);
    FT_ASSERT(retained);
    return (1);
}

// CNP-L01
FT_TEST(test_cma_native_mutex_wrapper_failure)
{
    const ft_bool initial = cma_is_thread_safe_enabled();
    const int32_t setup = cma_disable_thread_safety_timed(1000U);
    arm_native_failure(CMA_NATIVE_MUTEX);
    const int32_t status = cma_enable_thread_safety_timed(1000U);
    const cma_native_probe probe = disarm_native_failure();
    const ft_bool enabled = cma_is_thread_safe_enabled();
    const ft_bool published = cma_has_allocator_mutex_for_test();
    const ft_bool pending = cma_allocator_transition_pending_for_test();
    const int32_t retry = cma_enable_thread_safety_timed(1000U);
    const int32_t restored = cma_set_thread_safety(initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup);
    FT_ASSERT_EQ(CMA_NATIVE_MUTEX, probe.hit);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_FALSE, enabled);
    FT_ASSERT_EQ(FT_FALSE, published);
    FT_ASSERT_EQ(FT_FALSE, pending);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    return (1);
}

// CNP-O01
FT_TEST(test_cma_native_malloc_payload)
{
    return (check_malloc_failure(CMA_NATIVE_PAYLOAD, 0U, 0U));
}

// CNP-O02
FT_TEST(test_cma_native_malloc_descriptor)
{
    return (check_malloc_failure(CMA_NATIVE_DESCRIPTOR, 1U, 0U));
}

// CNP-O03
FT_TEST(test_cma_native_malloc_first_block)
{
    return (check_malloc_failure(CMA_NATIVE_FIRST_BLOCK, 1U, 1U));
}

// CNP-O04
FT_TEST(test_cma_native_realloc_payload)
{
    return (check_live_failure(CMA_NATIVE_PAYLOAD, FT_FALSE));
}

// CNP-O05
FT_TEST(test_cma_native_aligned_payload)
{
    return (check_aligned_failure(CMA_NATIVE_PAYLOAD));
}

#if CMA_ENABLE_METADATA_PROTECTION

// CNP-L02
FT_TEST(test_cma_backend_metadata_failure)
{
    test_cma_failure_controller controller;
    const ft_bool initial = cma_is_thread_safe_enabled();
    FT_ASSERT_EQ(FT_FALSE, cma_backend_is_enabled());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const cma_backend_hooks hooks = controller.hooks;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    const ft_bool enabled = cma_is_thread_safe_enabled();
    const int64_t depth = g_cma_metadata_access_depth;
    arm_native_failure(CMA_NATIVE_WRITE_ENABLE);
    const int32_t status = cma_set_backend(&hooks);
    const cma_native_probe probe = disarm_native_failure();
    const ft_bool published = cma_backend_is_enabled();
    const int32_t retry = cma_set_backend(&hooks);
    const int32_t cleared = cma_clear_backend();
    const int32_t restored = cma_set_thread_safety(initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_TRUE, enabled);
    FT_ASSERT_EQ(0, depth);
    FT_ASSERT_EQ(CMA_NATIVE_WRITE_ENABLE, probe.hit);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, status);
    FT_ASSERT_EQ(FT_FALSE, published);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleared);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    return (1);
}

// CNP-O06
FT_TEST(test_cma_malloc_metadata_failure)
{
    return (check_malloc_failure(CMA_NATIVE_WRITE_ENABLE, 0U, 0U));
}

// CNP-O07
FT_TEST(test_cma_realloc_metadata_failure)
{
    return (check_live_failure(CMA_NATIVE_WRITE_ENABLE, FT_FALSE));
}

// CNP-O08
FT_TEST(test_cma_aligned_metadata_failure)
{
    return (check_aligned_failure(CMA_NATIVE_WRITE_ENABLE));
}

// CNP-O09
FT_TEST(test_cma_checked_free_metadata_failure)
{
    return (check_live_failure(CMA_NATIVE_WRITE_ENABLE, FT_TRUE));
}
#endif
