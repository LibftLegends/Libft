#include "../test_internal.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstddef>

struct dispatch_probe
{
    alignas(256) uint8_t bytes[512];
    void *live;
    ft_size_t size;
    ft_size_t size_queries;
    ft_size_t frees;
};

static void *probe_allocate(ft_size_t size, void *data)
{
    dispatch_probe *probe = static_cast<dispatch_probe *>(data);

    if (size > 256U || probe->live != ft_nullptr)
        return (ft_nullptr);
    probe->size = size;
    probe->live = probe->bytes + alignof(std::max_align_t);
    return (probe->live);
}

static void probe_free(void *block, void *data)
{
    dispatch_probe *probe = static_cast<dispatch_probe *>(data);

    ++probe->frees;
    if (block == probe->live)
        probe->live = ft_nullptr;
    return ;
}

static ft_size_t probe_size(const void *block, void *data)
{
    dispatch_probe *probe = static_cast<dispatch_probe *>(data);

    ++probe->size_queries;
    if (block == probe->live)
        return (probe->size);
    return (0U);
}

static ft_bool probe_owns(const void *block, void *data)
{
    dispatch_probe *probe = static_cast<dispatch_probe *>(data);

    return (block != ft_nullptr && block == probe->live);
}

template <typename Scenario>
static int32_t check_dispatch(Scenario scenario)
{
    dispatch_probe probe = {};
    const cma_backend_hooks hooks = {probe_allocate, ft_nullptr, probe_free,
        ft_nullptr, probe_size, probe_owns, &probe};
    const ft_bool initial = cma_is_thread_safe_enabled();

    FT_ASSERT_EQ(FT_FALSE, cma_backend_is_enabled());
    void *arena = cma_malloc(32U);
    FT_ASSERT(arena != ft_nullptr);
    const ft_size_t size = cma_block_size(arena);
    const int32_t installed = cma_set_backend(&hooks);
    const ft_bool passed = installed == FT_ERR_SUCCESS && size >= 32U
        && scenario(probe, arena, size);
    const int32_t cleared = cma_clear_backend();
    cma_free(arena);
    const int32_t restored = cma_set_thread_safety(initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, installed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleared);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    FT_ASSERT_EQ(ft_nullptr, probe.live);
    FT_ASSERT_EQ(FT_TRUE, passed);
    return (1);
}

// CMT-O01
FT_TEST(test_cma_optional_alignment_hook)
{
    return (check_dispatch([](dispatch_probe &probe, void *, ft_size_t) -> ft_bool
    {
        ft_size_t before = 0;
        ft_size_t after = 0;
        if (cma_get_stats(&before, ft_nullptr) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        void *block = cma_aligned_alloc(256U, 128U);
        if (block == ft_nullptr)
            return (probe.live == ft_nullptr
                && cma_get_stats(&after, ft_nullptr) == FT_ERR_SUCCESS
                && before == after);
        const ft_bool aligned = reinterpret_cast<uintptr_t>(block) % 256U == 0U;
        cma_free(block);
        return (aligned && probe.frees == 1U);
    }));
}

// CMT-O02
FT_TEST(test_cma_block_size_backend_declines)
{
    return (check_dispatch([](dispatch_probe &probe, void *arena, ft_size_t size)
    {
        return (cma_block_size(arena) == size && probe.size_queries == 0U);
    }));
}

// CMT-O10
FT_TEST(test_cma_checked_size_backend_declines)
{
    return (check_dispatch([](dispatch_probe &probe, void *arena, ft_size_t size)
    {
        ft_size_t reported = 0;
        return (cma_checked_block_size(arena, &reported) == FT_ERR_SUCCESS
            && reported == size && probe.size_queries == 0U);
    }));
}

// CMT-O11
FT_TEST(test_cma_checked_free_backend_declines)
{
    return (check_dispatch([](dispatch_probe &probe, void *&arena, ft_size_t) -> ft_bool
    {
        ft_size_t before = 0;
        ft_size_t after = 0;
        if (cma_get_stats(ft_nullptr, &before) != FT_ERR_SUCCESS
            || cma_checked_free(arena) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        arena = ft_nullptr;
        return (cma_get_stats(ft_nullptr, &after) == FT_ERR_SUCCESS
            && after == before + 1U && probe.frees == 0U);
    }));
}
