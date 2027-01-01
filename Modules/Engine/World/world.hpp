#ifndef FT_ENGINE_WORLD_HPP
# define FT_ENGINE_WORLD_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Engine/EntityStreaming/entity_streaming.hpp"
#include "../../Engine/WorldPartition/world_partition.hpp"
#include "../../Engine/WorldTime/world_time.hpp"
#include "../../Engine/Scheduler/scheduler.hpp"

struct ft_world_runtime
{
    ft_region_pool &regions;
    ft_world_journal &journal;
    ft_actor_set &actors;
    ft_task_queue &tasks;
    ft_world_clock &clock;
    ft_partition grid;
    ft_bool updating;
};

int32_t world_step(ft_world_runtime &world, const ft_region_key &focus,
    const ft_region_key &velocity, uint32_t steps, ft_size_t transfers,
    ft_size_t jobs, ft_bool &complete) noexcept;
int32_t world_drain(ft_world_runtime &world, ft_size_t transfers,
    ft_bool &complete) noexcept;

#endif
