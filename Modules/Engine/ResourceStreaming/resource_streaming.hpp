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

struct ft_asset_need
{
    uint64_t id;
    ft_size_t bytes;
};

struct ft_asset_slot
{
    ft_asset_request request{};
    ft_asset_need reserved{};
    void *payload{};
    uint64_t last_used{};
    ft_bool wanted{};
    // Owner-only indexes. Zero terminates a one-based bucket chain.
    ft_size_t bucket{};
    ft_size_t next{};
    ft_size_t scratch_head{};
    ft_size_t scratch_next{};
};

struct ft_asset_stream
{
    ft_asset_slot *slots;
    ft_size_t capacity;
    ft_resource_provider provider;
    ft_size_t budget;
    ft_size_t used = 0;
    uint64_t tick = 0;
    ft_bool updating = FT_FALSE;
};

int32_t asset_stream_step(ft_asset_stream &stream, const ft_asset_need *needs,
    ft_size_t count, ft_size_t starts, ft_bool &complete) noexcept;
ft_bool asset_stream_work_one(ft_asset_stream &stream) noexcept;
int32_t asset_stream_borrow(const ft_asset_stream &stream, uint64_t id,
    const void *&payload) noexcept;

#endif
