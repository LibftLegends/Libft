#include "test_engine_resource_helpers.hpp"

FT_TEST(test_engine_resource_dependency_chain_keeps_parent_until_child_release)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    ft_resource_handle child = {};
    ft_resource_handle leaf = {};
    const void *parent_asset = ft_nullptr;
    const void *child_asset = ft_nullptr;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(2U, child, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(3U, leaf, child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(handle, parent_asset));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(child, child_asset));
    FT_ASSERT(static_cast<const test_asset *>(child_asset)->dependency == parent_asset);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cache.unload(handle));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cache.reload(child));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cache.reload(handle));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cache.unload(child));
    FT_ASSERT_EQ(3U, probe.loads);
    FT_ASSERT_EQ(0U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.destroy());
    FT_ASSERT_EQ(3U, probe.released[0]);
    FT_ASSERT_EQ(2U, probe.released[1]);
    FT_ASSERT_EQ(1U, probe.released[2]);
    return (1);
}

FT_TEST(test_engine_resource_siblings_pin_until_last_removed)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    ft_resource_handle left = {};
    ft_resource_handle right = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(2U, left, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(3U, right, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.unload(left));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cache.unload(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.reload(right));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cache.unload(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.unload(right));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.unload(handle));
    FT_ASSERT_EQ(4U, probe.releases);
    return (1);
}

FT_TEST(test_engine_resource_dependency_conflict_and_cycle_rejected)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    ft_resource_handle child = {};
    ft_resource_handle result = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(2U, child, handle));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, cache.load(1U, result, child));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, cache.load(2U, result));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, cache.load(1U, result, handle));
    FT_ASSERT_EQ(0U, result.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(2U, result, handle));
    FT_ASSERT_EQ(child.generation, result.generation);
    FT_ASSERT_EQ(2U, probe.loads);
    return (1);
}
