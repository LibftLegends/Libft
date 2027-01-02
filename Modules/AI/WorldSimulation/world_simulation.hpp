#ifndef FT_AI_WORLD_SIMULATION_HPP
# define FT_AI_WORLD_SIMULATION_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_population
{
    uint32_t size;
    uint32_t capacity;
    int32_t growth;
};

struct ft_population_flow
{
    ft_size_t source;
    ft_size_t destination;
    uint32_t per_tick;
};

int32_t ai_population_step(ft_population *groups, ft_size_t count,
    const ft_population_flow *flows, ft_size_t flow_count, uint32_t ticks) noexcept;

int32_t ai_population_catch_up(ft_population *groups, ft_size_t count,
    const ft_population_flow *flows, ft_size_t flow_count, uint64_t now,
    uint32_t budget, uint64_t &last_tick) noexcept;

#endif
