#ifndef FT_ENGINE_ENTITY_STREAMING_HPP
# define FT_ENGINE_ENTITY_STREAMING_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Engine/Streaming/streaming.hpp"
#include "../../Engine/Persistence/persistence.hpp"

struct ft_world_actor
{
    uint64_t id;
    ft_region_key region;
    uint64_t state;
    ft_bool active;
};

typedef int32_t (*ft_actor_transfer)(void *, const ft_world_actor &, uint64_t &) noexcept;

struct ft_actor_link
{
    ft_size_t region_head;
    ft_size_t region_next;
    ft_size_t id_head;
    ft_size_t id_next;
    ft_size_t active_index;
};

struct ft_actor_set
{
    ft_world_actor *actors;
    ft_size_t count;
    void *context;
    ft_actor_transfer spawn;
    ft_actor_transfer retire;
    ft_actor_link *links = nullptr;
    ft_size_t active_count = 0;
};

int32_t actor_index(ft_actor_set &set, ft_actor_link *links, ft_size_t capacity) noexcept;
int32_t actor_find(const ft_actor_set &set, uint64_t id, ft_size_t &index) noexcept;
int32_t actor_relocate(ft_actor_set &set, uint64_t id, const ft_region_key &region) noexcept;

int32_t actor_sync(ft_actor_set &set, const ft_region_pool &pool,
    const ft_region_window *target, ft_world_journal &journal, ft_bool restore) noexcept;

#endif
