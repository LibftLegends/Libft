#ifndef TEST_ENGINE_RESOURCE_HELPERS_HPP
# define TEST_ENGINE_RESOURCE_HELPERS_HPP

#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Resource/resource.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"
#include <new>

struct test_asset
{
    uint64_t id;
    const test_asset *dependency;
};

struct resource_probe
{
    uint32_t loads;
    uint32_t releases;
    uint64_t released[16];
    int32_t result;
    ft_bool empty;
    void *alias;
    ft_resource_cache *target;
    ft_bool nested_failure;
};

static void attempt_reentry(resource_probe &probe) noexcept
{
    if (probe.target == ft_nullptr)
        return ;
    ft_resource_cache &cache = *probe.target;
    ft_resource_cache other;
    ft_resource_handle handle = {};
    const void *asset = ft_nullptr;

    probe.target = ft_nullptr;
    if (cache.find(1U, handle) != FT_ERR_INVALID_STATE
        || cache.borrow(handle, asset) != FT_ERR_INVALID_STATE
        || cache.load(1U, handle) != FT_ERR_INVALID_STATE
        || cache.reload(handle) != FT_ERR_INVALID_STATE
        || cache.unload(handle) != FT_ERR_INVALID_STATE
        || cache.clear() != FT_ERR_INVALID_STATE
        || cache.destroy() != FT_ERR_INVALID_STATE
        || cache.move(cache) != FT_ERR_INVALID_STATE
        || other.move(cache) != FT_ERR_INVALID_STATE)
        probe.nested_failure = FT_TRUE;
    return ;
}

static int32_t load_asset(void *context, uint64_t id, const void *dependency,
    void *&asset) noexcept
{
    resource_probe &probe = *static_cast<resource_probe *>(context);

    ++probe.loads;
    attempt_reentry(probe);
    if (probe.empty)
        return (probe.result);
    if (probe.alias != ft_nullptr)
        asset = probe.alias;
    else
    {
        asset = new (std::nothrow) test_asset{id, static_cast<const test_asset *>(dependency)};
        if (asset == ft_nullptr)
            return (FT_ERR_NO_MEMORY);
    }
    return (probe.result);
}

static void release_asset(void *context, void *asset) noexcept
{
    resource_probe &probe = *static_cast<resource_probe *>(context);
    test_asset *value = static_cast<test_asset *>(asset);

    attempt_reentry(probe);
    if (probe.releases < 16U)
        probe.released[probe.releases] = value->id;
    ++probe.releases;
    delete value;
    return ;
}

static ft_resource_provider provider_for(resource_probe &probe)
{
    return (ft_resource_provider{load_asset, release_asset, &probe});
}

#endif
