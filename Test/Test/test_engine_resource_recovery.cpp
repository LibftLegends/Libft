#include "test_engine_resource_helpers.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include <atomic>

extern thread_local std::atomic<uint64_t> *ft_resource_generation_for_test;

FT_TEST(test_engine_resource_load_failed_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cache.initialize(0U, provider_for(probe)));
    ft_resource_handle handle = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.load(1U, handle);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_find_failed_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cache.initialize(0U, provider_for(probe)));
    ft_resource_handle handle = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.find(1U, handle);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_borrow_failed_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cache.initialize(0U, provider_for(probe)));
    const void *output = nullptr;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.borrow({}, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_reload_failed_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cache.initialize(0U, provider_for(probe)));
    ft_resource_handle handle = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.reload(handle);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_unload_failed_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cache.initialize(0U, provider_for(probe)));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.unload({});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_load_denied_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = cache.initialize(2U, provider_for(probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    ft_resource_handle handle = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.load(1U, handle);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_find_denied_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = cache.initialize(2U, provider_for(probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    ft_resource_handle handle = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.find(1U, handle);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_borrow_denied_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = cache.initialize(2U, provider_for(probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    const void *output = nullptr;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.borrow({}, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_reload_denied_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = cache.initialize(2U, provider_for(probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    ft_resource_handle handle = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.reload(handle);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_unload_denied_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = cache.initialize(2U, provider_for(probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.unload({});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_clear_denied_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = cache.initialize(2U, provider_for(probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_find_moved_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_cache owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(cache));
    ft_resource_handle handle = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.find(1U, handle);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_borrow_moved_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_cache owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(cache));
    const void *output = nullptr;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.borrow({}, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_reload_moved_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_cache owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(cache));
    ft_resource_handle handle = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.reload(handle);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_unload_moved_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_cache owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(cache));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.unload({});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_clear_moved_aborts)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_cache owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(cache));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)cache.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_resource_last_generation_preserves_asset_and_dependency)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle parent = {};
    ft_resource_handle child = {};
    ft_resource_handle output = {8U, 9U};
    std::atomic<uint64_t> counter{UINT64_MAX - 1U};
    const void *asset = nullptr;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, parent));
    ft_resource_generation_for_test = &counter;
    const int32_t last = cache.load(2U, child, parent);
    const int32_t reload = cache.reload(child);
    const int32_t create = cache.load(3U, output);
    ft_resource_generation_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, last);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, reload);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, create);
    FT_ASSERT_EQ(8U, output.index);
    FT_ASSERT_EQ(9U, output.generation);
    FT_ASSERT_EQ(UINT64_MAX, child.generation);
    FT_ASSERT_EQ(2U, probe.loads);
    FT_ASSERT_EQ(0U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(child, asset));
    FT_ASSERT_EQ(2U, static_cast<const test_asset *>(asset)->id);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cache.unload(parent));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.clear());
    FT_ASSERT_EQ(2U, probe.releases);
    FT_ASSERT_EQ(2U, probe.released[0]);
    FT_ASSERT_EQ(1U, probe.released[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(3U, output));
    return (1);
}

FT_TEST(test_engine_resource_move_between_providers_keeps_dependency_release_order)
{
    resource_probe first = {};
    resource_probe second = {};
    ft_resource_cache source;
    ft_resource_cache destination;
    ft_resource_handle root = {};
    ft_resource_handle child = {};
    ft_resource_handle previous = {};
    const void *asset = nullptr;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2U, provider_for(first)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(2U, provider_for(second)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.load(3U, previous));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.load(1U, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.load(2U, child, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1U, second.releases);
    FT_ASSERT_EQ(3U, second.released[0]);
    FT_ASSERT_EQ(0U, first.releases);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.borrow(previous, asset));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.borrow(child, asset));
    FT_ASSERT_EQ(1U, static_cast<const test_asset *>(asset)->dependency->id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U, provider_for(second)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.load(4U, previous));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(2U, first.releases);
    FT_ASSERT_EQ(2U, first.released[0]);
    FT_ASSERT_EQ(1U, first.released[1]);
    FT_ASSERT_EQ(1U, second.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(2U, second.releases);
    FT_ASSERT_EQ(4U, second.released[1]);
    return (1);
}

struct transfer_probe
{
    ft_resource_cache *destination;
    ft_resource_cache *source;
    int32_t result;
    uint32_t releases;
};

static int32_t load_during_transfer(void *context, uint64_t, const void *, void *&output) noexcept
{
    transfer_probe &probe = *static_cast<transfer_probe *>(context);

    probe.result = probe.destination->move(*probe.source);
    output = &probe;
    return (FT_ERR_SUCCESS);
}

static void release_transfer_probe(void *context, void *) noexcept
{
    ++static_cast<transfer_probe *>(context)->releases;
    return ;
}

FT_TEST(test_engine_resource_dispatching_destination_preserves_source_for_retry)
{
    resource_probe first = {};
    transfer_probe probe = {};
    ft_resource_cache source;
    ft_resource_cache destination;
    ft_resource_handle incoming = {};
    ft_resource_handle current = {};
    const void *asset = nullptr;

    probe.source = &source;
    probe.destination = &destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U, provider_for(first)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.load(7U, incoming));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U,
        {load_during_transfer, release_transfer_probe, &probe}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.load(8U, current));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.borrow(incoming, asset));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.borrow(current, asset));
    FT_ASSERT(asset == &probe);
    FT_ASSERT_EQ(0U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.borrow(incoming, asset));
    FT_ASSERT_EQ(7U, static_cast<const test_asset *>(asset)->id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(1U, first.releases);
    return (1);
}
