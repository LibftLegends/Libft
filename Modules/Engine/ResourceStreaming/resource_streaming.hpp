#ifndef FT_ENGINE_RESOURCE_STREAMING_HPP
# define FT_ENGINE_RESOURCE_STREAMING_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Engine/Resource/resource.hpp"

#include <atomic>

enum ft_asset_stage : uint32_t
{
    FT_ASSET_IDLE, FT_ASSET_PENDING, FT_ASSET_LOADING, FT_ASSET_COMPLETE
};

struct ft_asset_request
{
    std::atomic<uint32_t> stage{FT_ASSET_IDLE};
    ft_resource_provider provider{};
    uint64_t id{};
    void *payload{};
    int32_t result{};
};

int32_t asset_request(ft_asset_request &request, ft_resource_provider provider,
    uint64_t id) noexcept;
ft_bool asset_work(ft_asset_request &request) noexcept;
int32_t asset_collect(ft_asset_request &request, void *&payload) noexcept;
int32_t asset_discard(ft_asset_request &request) noexcept;

#endif
