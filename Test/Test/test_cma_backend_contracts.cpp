#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include <algorithm>

struct backend_stats
{
    ft_size_t allocations;
    ft_size_t frees;
    ft_size_t current;
    ft_size_t peak;
};

static ft_bool read_stats(backend_stats &stats)
{
    return (cma_get_extended_stats(&stats.allocations, &stats.frees,
        &stats.current, &stats.peak) == FT_ERR_SUCCESS);
}

template <typename Scenario>
static int32_t check_backend(Scenario scenario)
{
    test_cma_failure_controller controller;
    const ft_bool initial_mode = cma_is_thread_safe_enabled();

    FT_ASSERT_EQ(FT_FALSE, cma_backend_is_enabled());
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        test_cma_failure_controller_initialize(controller));
    const int32_t installed = test_cma_failure_controller_begin(controller);
    const ft_bool passed = installed == FT_ERR_SUCCESS && scenario(controller);
    const ft_size_t remaining = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    const int32_t restored = cma_set_thread_safety(initial_mode);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, installed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_EQ(FT_TRUE, passed);
    return (1);
}

static ft_bool check_string_array(test_cma_failure_controller &controller,
    ft_size_t members)
{
    const ft_size_t bytes = (members + 1U) * sizeof(char *);
    char **array = static_cast<char **>(cma_malloc(bytes));

    if (array == ft_nullptr || cma_alloc_size(array) != bytes
        || controller.allocations[0].memory_pointer != array)
        return (FT_FALSE);
    ft_size_t index = 0;
    while (index < members)
    {
        array[index] = static_cast<char *>(cma_malloc(2U));
        if (array[index] == ft_nullptr
            || controller.allocations[index + 1U].memory_pointer != array[index])
            return (FT_FALSE);
        array[index][0] = 'a';
        array[index][1] = '\0';
        ++index;
    }
    array[index] = ft_nullptr;
    const ft_size_t live = controller.allocation_slots;
    cma_free_double(array);
    return (live == members + 1U && controller.allocation_slots == 0U);
}

static ft_bool reject_hooks(const cma_backend_hooks *hooks)
{
    void *block = cma_malloc(37U);
    if (block == ft_nullptr)
        return (FT_FALSE);
    const int32_t status = cma_set_backend(hooks);
    const ft_bool retained = cma_backend_is_enabled()
        && cma_backend_owns_pointer(block) && cma_alloc_size(block) == 37U;
    if (retained)
        cma_free(block);
    return (status == FT_ERR_INVALID_ARGUMENT && retained);
}

static ft_bool check_fallback(test_cma_failure_controller &controller,
    ft_size_t size, ft_bool fail_first)
{
    cma_backend_hooks hooks = controller.hooks;
    hooks.reallocate = ft_nullptr;
    if (cma_set_backend(&hooks) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    const char payload[] = "abcdefg";
    void *block = cma_malloc(sizeof(payload));
    if (block == ft_nullptr)
        return (FT_FALSE);
    std::memcpy(block, payload, sizeof(payload));
    backend_stats before = {};
    backend_stats after = {};
    if (!read_stats(before))
        return (FT_FALSE);
    if (fail_first)
    {
        if (test_cma_failure_controller_fail_next(controller,
                TEST_CMA_FAILURE_ALLOCATE) != FT_ERR_SUCCESS
            || cma_realloc(block, size) != ft_nullptr
            || controller.allocation_attempts != 2U
            || controller.allocation_slots != 1U
            || controller.allocations[0].memory_pointer != block
            || cma_alloc_size(block) != sizeof(payload)
            || std::memcmp(block, payload, sizeof(payload)) != 0
            || !read_stats(after) || after.allocations != before.allocations
            || after.frees != before.frees || after.current != before.current
            || after.peak != before.peak)
            return (FT_FALSE);
    }
    void *replacement = cma_realloc(block, size);
    if (replacement == ft_nullptr)
        return (FT_FALSE);
    const ft_size_t copied = std::min<ft_size_t>(size, sizeof(payload));
    const ft_bool valid = controller.allocation_slots == 1U
        && controller.allocations[0].memory_pointer == replacement
        && controller.reallocation_attempts == 0U
        && cma_alloc_size(replacement) == size
        && std::memcmp(replacement, payload, copied) == 0
        && read_stats(after) && after.allocations == before.allocations + 1U
        && after.frees == before.frees + 1U
        && after.current == before.current - sizeof(payload) + size
        && after.peak == std::max(before.peak, before.current + size);
    cma_free(replacement);
    return (valid);
}

// CMA-32b
FT_TEST(test_cma_free_double_members)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        return (check_string_array(controller, 2U));
    }));
}

// CMA-32c
FT_TEST(test_cma_free_double_empty)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        return (check_string_array(controller, 0U));
    }));
}

// CMA-48a
FT_TEST(test_cma_reject_null_backend)
{
    return (check_backend([](test_cma_failure_controller &)
    {
        return (reject_hooks(ft_nullptr));
    }));
}

// CMA-48b
FT_TEST(test_cma_reject_missing_allocate)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        cma_backend_hooks hooks = controller.hooks;
        hooks.allocate = ft_nullptr;
        return (reject_hooks(&hooks));
    }));
}

// CMA-48c
FT_TEST(test_cma_reject_missing_deallocate)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        cma_backend_hooks hooks = controller.hooks;
        hooks.deallocate = ft_nullptr;
        return (reject_hooks(&hooks));
    }));
}

// CMA-48d
FT_TEST(test_cma_reject_missing_get_allocation_size)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        cma_backend_hooks hooks = controller.hooks;
        hooks.get_allocation_size = ft_nullptr;
        return (reject_hooks(&hooks));
    }));
}

// CMA-48e
FT_TEST(test_cma_reject_missing_owns_allocation)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        cma_backend_hooks hooks = controller.hooks;
        hooks.owns_allocation = ft_nullptr;
        return (reject_hooks(&hooks));
    }));
}

// CMA-63a
FT_TEST(test_cma_fallback_grow)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        return (check_fallback(controller, 24U, FT_FALSE));
    }));
}

// CMA-63b
FT_TEST(test_cma_fallback_shrink)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        return (check_fallback(controller, 4U, FT_FALSE));
    }));
}

// CMA-63c
FT_TEST(test_cma_fallback_retry)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        return (check_fallback(controller, 24U, FT_TRUE));
    }));
}

// CMA-64
FT_TEST(test_cma_backend_alignment)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        void *block = cma_aligned_alloc(64U, 128U);
        if (block == ft_nullptr)
            return (FT_FALSE);
        const ft_bool valid = reinterpret_cast<uintptr_t>(block) % 64U == 0U
            && cma_alloc_size(block) == 128U && controller.allocation_slots == 1U
            && controller.allocations[0].alignment == 64U
            && controller.aligned_allocation_attempts == 1U
            && controller.allocation_attempts == 0U;
        cma_free(block);
        return (valid);
    }));
}

// CMA-65a
FT_TEST(test_cma_backend_stats_allocate)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        backend_stats before = {};
        backend_stats after = {};
        if (!read_stats(before))
            return (FT_FALSE);
        void *block = cma_malloc(37U);
        if (block == ft_nullptr)
            return (FT_FALSE);
        const ft_bool valid = read_stats(after)
            && controller.allocation_slots == 1U
            && controller.reallocation_attempts == 0U
            && after.allocations == before.allocations + 1U
            && after.frees == before.frees + 0U
            && after.current == before.current + 37U
            && after.peak == std::max(before.peak, after.current);
        cma_free(block);
        return (valid);
    }));
}

// CMA-65b
FT_TEST(test_cma_backend_stats_reallocate)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        backend_stats before = {};
        backend_stats after = {};
        void *block = cma_malloc(37U);
        if (block == ft_nullptr)
            return (FT_FALSE);
        if (!read_stats(before))
            return (FT_FALSE);
        block = cma_realloc(block, 81U);
        if (block == ft_nullptr)
            return (FT_FALSE);
        const ft_bool valid = read_stats(after)
            && controller.allocation_slots == 1U
            && controller.reallocation_attempts == 1U
            && after.allocations == before.allocations + 0U
            && after.frees == before.frees + 0U
            && after.current == before.current + 44U
            && after.peak == std::max(before.peak, after.current);
        cma_free(block);
        return (valid);
    }));
}

// CMA-65c
FT_TEST(test_cma_backend_stats_free)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        backend_stats before = {};
        backend_stats after = {};
        void *block = cma_malloc(37U);
        if (block == ft_nullptr)
            return (FT_FALSE);
        if (!read_stats(before))
            return (FT_FALSE);
        cma_free(block);
        const ft_bool valid = read_stats(after)
            && controller.allocation_slots == 0U
            && controller.reallocation_attempts == 0U
            && after.allocations == before.allocations + 0U
            && after.frees == before.frees + 1U
            && after.current == before.current - 37U
            && after.peak == std::max(before.peak, after.current);
        return (valid);
    }));
}

// CMT-O05
FT_TEST(test_cma_backend_realloc_null)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        void *block = cma_realloc(ft_nullptr, 37U);
        if (block == ft_nullptr)
            return (FT_FALSE);
        const ft_bool valid = controller.allocation_attempts == 1U
            && controller.reallocation_attempts == 0U
            && controller.allocation_slots == 1U
            && controller.allocations[0].memory_pointer == block
            && cma_alloc_size(block) == 37U;
        cma_free(block);
        return (valid);
    }));
}

// CMT-O06
FT_TEST(test_cma_backend_realloc_zero)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        void *block = cma_malloc(37U);
        if (block == ft_nullptr)
            return (FT_FALSE);
        ft_size_t before = 0;
        ft_size_t after = 0;
        return (cma_get_stats(ft_nullptr, &before) == FT_ERR_SUCCESS
            && cma_realloc(block, 0U) == ft_nullptr
            && cma_get_stats(ft_nullptr, &after) == FT_ERR_SUCCESS
            && after == before + 1U && controller.allocation_slots == 0U
            && controller.reallocation_attempts == 0U);
    }));
}

// CMT-O07
FT_TEST(test_cma_backend_malloc_cap)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        g_cma_malloc_failure_for_test = {};
        if (cma_set_alloc_limit(16U) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        void *block = cma_malloc(64U);
        const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
        g_cma_malloc_failure_for_test = {};
        return (block == ft_nullptr && controller.allocation_attempts == 0U
            && failure.size == 64U && failure.allocation_limit == 16U
            && failure.error == FT_ERR_NO_MEMORY && failure.phase != ft_nullptr
            && std::strcmp(failure.phase, "allocation limit") == 0);
    }));
}

// CMT-O08
FT_TEST(test_cma_backend_realloc_cap)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        void *block = cma_malloc(8U);
        if (block == ft_nullptr)
            return (FT_FALSE);
        std::memcpy(block, "payload", 8U);
        if (cma_set_alloc_limit(16U) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        const ft_bool valid = cma_realloc(block, 64U) == ft_nullptr
            && controller.reallocation_attempts == 0U
            && controller.allocation_attempts == 1U
            && controller.allocation_slots == 1U
            && controller.allocations[0].memory_pointer == block
            && cma_alloc_size(block) == 8U && std::memcmp(block, "payload", 8U) == 0;
        if (valid)
            cma_free(block);
        return (valid);
    }));
}

// CMT-O09
FT_TEST(test_cma_backend_aligned_cap)
{
    return (check_backend([](test_cma_failure_controller &controller) -> ft_bool
    {
        return (cma_set_alloc_limit(16U) == FT_ERR_SUCCESS
            && cma_aligned_alloc(64U, 128U) == ft_nullptr
            && controller.aligned_allocation_attempts == 0U
            && controller.allocation_attempts == 0U);
    }));
}
