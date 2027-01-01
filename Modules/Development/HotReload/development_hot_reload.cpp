#include "hot_reload.hpp"

int32_t reload_asset(ft_live_asset &asset, uint64_t revision, ft_reload_check check) noexcept
{
    if (!asset.id || !asset.provider.load || !asset.provider.release || !check || !revision)
        return (FT_ERR_INVALID_ARGUMENT);
    if (revision <= asset.revision)
        return (FT_ERR_INVALID_OPERATION);
    void *next = nullptr;
    int32_t status = asset.provider.load(asset.provider.context, asset.id, nullptr, next);
    if (!status && (!next || next == asset.payload))
        return (FT_ERR_INVALID_STATE);
    if (!status)
        status = check(asset.payload, next);
    if (status)
    {
        if (next && next != asset.payload)
            asset.provider.release(asset.provider.context, next);
        return (status);
    }
    void *old = asset.payload;
    asset.payload = next;
    asset.revision = revision;
    if (old)
        asset.provider.release(asset.provider.context, old);
    return (FT_ERR_SUCCESS);
}

void reload_clear(ft_live_asset &asset) noexcept
{
    if (asset.payload)
        asset.provider.release(asset.provider.context, asset.payload);
    asset.payload = nullptr;
    asset.revision = 0;
    return ;
}
