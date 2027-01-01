#include "resource_streaming.hpp"

int32_t asset_request(ft_asset_request &request, ft_resource_provider provider,
    uint64_t id) noexcept
{
    if (!provider.load || !provider.release || !id)
        return (FT_ERR_INVALID_ARGUMENT);
    if (request.stage.load() != FT_ASSET_IDLE)
        return (FT_ERR_INVALID_OPERATION);
    request.id = id;
    request.provider = provider;
    request.payload = nullptr;
    request.stage.store(FT_ASSET_PENDING);
    return (FT_ERR_SUCCESS);
}

ft_bool asset_work(ft_asset_request &request) noexcept
{
    uint32_t pending = FT_ASSET_PENDING;
    if (!request.stage.compare_exchange_strong(pending, FT_ASSET_LOADING))
        return (FT_FALSE);
    const ft_resource_provider &provider = request.provider;
    request.result = provider.load(provider.context, request.id, nullptr, request.payload);
    if (request.result == FT_ERR_SUCCESS && !request.payload)
        request.result = FT_ERR_INVALID_STATE;
    request.stage.store(FT_ASSET_COMPLETE);
    return (FT_TRUE);
}

int32_t asset_collect(ft_asset_request &request, void *&payload) noexcept
{
    if (request.stage.load() != FT_ASSET_COMPLETE || payload)
        return (FT_ERR_INVALID_OPERATION);
    int32_t status = request.result;
    if (status == FT_ERR_SUCCESS)
        payload = request.payload;
    else if (request.payload)
        request.provider.release(request.provider.context, request.payload);
    request.payload = nullptr;
    request.stage.store(FT_ASSET_IDLE);
    return (status);
}

int32_t asset_discard(ft_asset_request &request) noexcept
{
    uint32_t pending = FT_ASSET_PENDING;
    if (request.stage.compare_exchange_strong(pending, FT_ASSET_IDLE))
        return (FT_ERR_SUCCESS);
    if (pending == FT_ASSET_LOADING)
        return (FT_ERR_INVALID_OPERATION);
    if (pending == FT_ASSET_COMPLETE && request.payload)
        request.provider.release(request.provider.context, request.payload);
    request.payload = nullptr;
    request.stage.store(FT_ASSET_IDLE);
    return (FT_ERR_SUCCESS);
}
