#include "test_engine_resource_helpers.hpp"

FT_TEST(test_engine_resource_load_empty_success_retry)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    probe.empty = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cache.load(7U, handle));
    FT_ASSERT_EQ(0U, handle.generation);
    FT_ASSERT_EQ(0U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.find(7U, handle));
    probe.empty = FT_FALSE;
    probe.result = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(7U, handle));
    FT_ASSERT_EQ(2U, probe.loads);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.destroy());
    FT_ASSERT_EQ(1U, probe.releases);
    return (1);
}

FT_TEST(test_engine_resource_reload_empty_success_preserves_borrow)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    const ft_resource_handle before = handle;
    const void *original = ft_nullptr;
    const void *current = ft_nullptr;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(handle, original));
    probe.empty = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cache.reload(handle));
    FT_ASSERT_EQ(before.generation, handle.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(handle, current));
    FT_ASSERT(original == current);
    FT_ASSERT_EQ(0U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.unload(handle));
    FT_ASSERT_EQ(1U, probe.releases);
    return (1);
}

FT_TEST(test_engine_resource_load_empty_error_retry)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    probe.empty = FT_TRUE;
    probe.result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, cache.load(7U, handle));
    FT_ASSERT_EQ(0U, handle.generation);
    FT_ASSERT_EQ(0U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.find(7U, handle));
    probe.empty = FT_FALSE;
    probe.result = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(7U, handle));
    FT_ASSERT_EQ(2U, probe.loads);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.destroy());
    FT_ASSERT_EQ(1U, probe.releases);
    return (1);
}

FT_TEST(test_engine_resource_reload_empty_error_preserves_borrow)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    const ft_resource_handle before = handle;
    const void *original = ft_nullptr;
    const void *current = ft_nullptr;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(handle, original));
    probe.empty = FT_TRUE;
    probe.result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, cache.reload(handle));
    FT_ASSERT_EQ(before.generation, handle.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(handle, current));
    FT_ASSERT(original == current);
    FT_ASSERT_EQ(0U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.unload(handle));
    FT_ASSERT_EQ(1U, probe.releases);
    return (1);
}

FT_TEST(test_engine_resource_load_partial_error_retry)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    probe.result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, cache.load(7U, handle));
    FT_ASSERT_EQ(0U, handle.generation);
    FT_ASSERT_EQ(1U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.find(7U, handle));
    probe.empty = FT_FALSE;
    probe.result = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(7U, handle));
    FT_ASSERT_EQ(2U, probe.loads);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.destroy());
    FT_ASSERT_EQ(2U, probe.releases);
    return (1);
}

FT_TEST(test_engine_resource_reload_partial_error_preserves_borrow)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    const ft_resource_handle before = handle;
    const void *original = ft_nullptr;
    const void *current = ft_nullptr;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(handle, original));
    probe.result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, cache.reload(handle));
    FT_ASSERT_EQ(before.generation, handle.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(handle, current));
    FT_ASSERT(original == current);
    FT_ASSERT_EQ(1U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.unload(handle));
    FT_ASSERT_EQ(2U, probe.releases);
    return (1);
}

FT_TEST(test_engine_resource_provider_cannot_transfer_same_allocation_twice)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    const void *asset = ft_nullptr;
    ft_resource_handle duplicate = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(handle, asset));
    probe.alias = const_cast<void *>(asset);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cache.load(2U, duplicate));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cache.reload(handle));
    probe.result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, cache.load(2U, duplicate));
    FT_ASSERT_EQ(0U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.unload(handle));
    FT_ASSERT_EQ(1U, probe.releases);
    return (1);
}

FT_TEST(test_engine_resource_dispatch_guards_load_and_release)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    probe.target = &cache;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    FT_ASSERT(probe.target == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, probe.nested_failure);
    probe.target = &cache;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.unload(handle));
    FT_ASSERT(probe.target == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, probe.nested_failure);
    FT_ASSERT_EQ(1U, probe.loads);
    FT_ASSERT_EQ(1U, probe.releases);
    return (1);
}

static int32_t fail_after_allocation(void *context, uint64_t id,
    const void *dependency, void *&asset) noexcept
{
    resource_probe &probe = *static_cast<resource_probe *>(context);
    ft_resource_cache *cache = probe.target;

    probe.target = ft_nullptr;
    const int32_t status = load_asset(context, id, dependency, asset);
    probe.target = cache;
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (FT_ERR_IO);
}

FT_TEST(test_engine_resource_partial_release_rejects_nested_operations)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U,
        {fail_after_allocation, release_asset, &probe}));
    probe.target = &cache;
    FT_ASSERT_EQ(FT_ERR_IO, cache.load(1U, handle));
    FT_ASSERT(probe.target == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, probe.nested_failure);
    FT_ASSERT_EQ(1U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.find(1U, handle));
    return (1);
}

FT_TEST(test_engine_resource_provider_table_is_copied_and_failed_child_does_not_pin)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle root = {};
    ft_resource_handle child = {};
    ft_resource_provider provider = provider_for(probe);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(2U, provider));
    provider = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, root));
    probe.result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, cache.load(2U, child, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.unload(root));
    FT_ASSERT_EQ(2U, probe.releases);
    FT_ASSERT_EQ(2U, probe.released[0]);
    FT_ASSERT_EQ(1U, probe.released[1]);
    return (1);
}
