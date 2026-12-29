#include "test_engine_resource_helpers.hpp"

FT_TEST(test_engine_resource_cache_hit_at_capacity_and_full_miss)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    ft_resource_handle result = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(2U, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(UINT64_MAX, result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, result));
    FT_ASSERT_EQ(handle.generation, result.generation);
    FT_ASSERT_EQ(FT_ERR_FULL, cache.load(4U, result));
    FT_ASSERT_EQ(handle.generation, result.generation);
    FT_ASSERT_EQ(3U, probe.loads);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.find(UINT64_MAX, result));
    FT_ASSERT_EQ(2U, result.index);
    return (1);
}

FT_TEST(test_engine_resource_bad_id_and_unknown_lookup_preserve_output)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    ft_resource_handle result = {SIZE_MAX, 11U};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cache.load(0U, result));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cache.find(0U, result));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.find(77U, result));
    FT_ASSERT_EQ(SIZE_MAX, result.index);
    FT_ASSERT_EQ(11U, result.generation);
    FT_ASSERT_EQ(1U, probe.loads);
    return (1);
}

FT_TEST(test_engine_resource_stale_slot_cannot_modify_replacement)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    ft_resource_handle next = {};
    const void *value = &probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.unload(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(2U, next));
    FT_ASSERT_EQ(handle.index, next.index);
    FT_ASSERT(handle.generation != next.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.borrow(handle, value));
    FT_ASSERT(value == &probe);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.reload(handle));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.unload(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(next, value));
    FT_ASSERT_EQ(2U, static_cast<const test_asset *>(value)->id);
    FT_ASSERT_EQ(1U, probe.releases);
    return (1);
}

FT_TEST(test_engine_resource_foreign_and_malformed_handles)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    ft_resource_cache other;
    ft_resource_handle foreign = {};
    const void *value = ft_nullptr;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(1U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.load(1U, foreign));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.borrow(foreign, value));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.borrow({}, value));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.borrow({SIZE_MAX, handle.generation}, value));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.unload(foreign));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.load(2U, handle, foreign));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cache.load(2U, handle, {1U, 0U}));
    FT_ASSERT(value == ft_nullptr);
    FT_ASSERT_EQ(2U, probe.loads);
    return (1);
}

FT_TEST(test_engine_resource_reload_invalidates_alias_and_keeps_id)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    const ft_resource_handle stale = handle;
    const void *value = ft_nullptr;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.reload(handle));
    FT_ASSERT_EQ(stale.index, handle.index);
    FT_ASSERT(stale.generation != handle.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.borrow(stale, value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(handle, value));
    FT_ASSERT_EQ(1U, static_cast<const test_asset *>(value)->id);
    ft_resource_handle found = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.find(1U, found));
    FT_ASSERT_EQ(handle.generation, found.generation);
    FT_ASSERT_EQ(1U, probe.releases);
    return (1);
}

FT_TEST(test_engine_resource_clear_after_slot_reuse_invalidates_all)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    ft_resource_handle second = {};
    ft_resource_handle third = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(2U, second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.unload(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(3U, third, second));
    FT_ASSERT_EQ(handle.index, third.index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.clear());
    FT_ASSERT_EQ(3U, probe.releases);
    FT_ASSERT_EQ(3U, probe.released[1]);
    FT_ASSERT_EQ(2U, probe.released[2]);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.unload(second));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.unload(third));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(3U, handle));
    FT_ASSERT(handle.generation != third.generation);
    return (1);
}
