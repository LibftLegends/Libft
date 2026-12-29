#include "test_engine_resource_helpers.hpp"

FT_TEST(test_engine_resource_destroy_fresh_restart_and_clear)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.destroy());
    FT_ASSERT_EQ(1U, probe.releases);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cache._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, provider_for(probe)));
    ft_resource_handle next = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, next));
    FT_ASSERT(next.generation != handle.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.unload(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.clear());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.clear());
    FT_ASSERT_EQ(2U, probe.releases);
    return (1);
}

FT_TEST(test_engine_resource_bad_setup_preserves_retry)
{
    ft_resource_cache cache;
    resource_probe probe = {};

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, cache._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cache.initialize(0U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cache.initialize(1U,
        {ft_nullptr, release_asset, &probe}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cache.initialize(1U,
        {load_asset, ft_nullptr, &probe}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, cache.initialize(SIZE_MAX, provider_for(probe)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cache._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, provider_for(probe)));
    FT_ASSERT_EQ(0U, probe.loads);
    return (1);
}

FT_TEST(test_engine_resource_allocation_failure_retry)
{
    ft_resource_cache cache;
    resource_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = cache.initialize(8U, provider_for(probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(cache._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cache._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, provider_for(probe)));
    return (1);
}

FT_TEST(test_engine_resource_scope_exit_releases_storage_and_asset)
{
    resource_probe probe = {};
    ft_size_t before = 0U;
    ft_size_t freed = 0U;
    ft_size_t after = 0U;
    ft_size_t released = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&before, &freed));
    {
        ft_resource_cache cache;
        ft_resource_handle handle = {};

        FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, provider_for(probe)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&after, &released));
    FT_ASSERT(after > before);
    FT_ASSERT_EQ(after - before, released - freed);
    FT_ASSERT_EQ(1U, probe.releases);
    return (1);
}
