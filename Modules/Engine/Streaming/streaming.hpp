#ifndef FT_ENGINE_STREAMING_HPP
# define FT_ENGINE_STREAMING_HPP

#include "../../Core/Errno/errno.hpp"
#include <atomic>

struct ft_region_key
{
    int32_t x;
    int32_t y;
    int32_t z;
};

struct ft_region_window
{
    ft_region_key center;
    ft_region_key radius;
    ft_region_key ahead;
};

enum ft_region_phase : uint32_t
{
    FT_REGION_EMPTY, FT_REGION_QUEUED, FT_REGION_LOADING,
    FT_REGION_FINISHED, FT_REGION_RESIDENT
};

// Caller-owned fixed storage. Only the phase is shared during dispatch.
struct ft_region_slot
{
    std::atomic<uint32_t> phase{FT_REGION_EMPTY};
    ft_region_key key{};
    ft_bool dirty = FT_FALSE;
    int32_t result = FT_ERR_SUCCESS;
};

typedef int32_t (*ft_region_transfer)(void *context, ft_size_t slot,
    const ft_region_key &key) noexcept;

struct ft_region_provider
{
    void *context;
    ft_region_transfer load;
    ft_region_transfer save;
    ft_region_transfer unload;
    void (*wake)(void *context) noexcept;
};

struct ft_region_pool
{
    ft_region_slot *slots;
    ft_size_t capacity;
    ft_region_provider provider;
};

enum ft_region_detail : uint32_t
{
    FT_REGION_FULL, FT_REGION_NEAR, FT_REGION_FAR, FT_REGION_DORMANT
};

struct ft_region_policy
{
    uint32_t full_radius;
    uint32_t near_radius;
    uint32_t near_interval;
    uint32_t far_interval;
    uint32_t dormant_interval;
};

struct ft_region_update
{
    ft_region_detail detail;
    uint64_t ticks;
};

int32_t stream_region_at(const ft_region_key &position, const ft_region_key &extent,
    ft_region_key &key) noexcept;
int32_t stream_predict(const ft_region_key &velocity, uint32_t ticks,
    const ft_region_key &extent, uint32_t limit, ft_region_key &ahead) noexcept;
int32_t stream_find(const ft_region_pool &pool, const ft_region_key &key,
    ft_size_t &index) noexcept;
int32_t stream_mark_dirty(ft_region_pool &pool, const ft_region_key &key) noexcept;
int32_t stream_flush(ft_region_pool &pool, ft_size_t budget, ft_bool &complete) noexcept;
int32_t stream_validate_target(const ft_region_pool &pool,
    const ft_region_window *target) noexcept;
int32_t stream_step(ft_region_pool &pool, const ft_region_window *target,
    ft_size_t budget, ft_bool &complete) noexcept;
ft_bool stream_work_one(ft_region_pool &pool) noexcept;
int32_t stream_simulation_due(const ft_region_policy &policy,
    const ft_region_key &observer, const ft_region_key &actor, ft_bool loaded,
    uint64_t last_tick, uint64_t tick, ft_region_update &update) noexcept;

#endif
