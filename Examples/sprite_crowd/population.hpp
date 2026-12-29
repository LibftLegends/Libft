#ifndef CROWD_POPULATION_HPP
# define CROWD_POPULATION_HPP

#include "../../Modules/Engine/Simulation/simulation.hpp"

constexpr uint32_t CROWD_LIMIT = 10000U;

struct actor_stats
{
    uint32_t id;
    int32_t position_x;
    int32_t position_y;
    int32_t velocity_x;
    int32_t velocity_y;
    uint32_t health;
    uint32_t energy;
    uint32_t cooldown;
    uint32_t attacks;
};

struct population
{
    uint32_t count;
    actor_stats actors[CROWD_LIMIT];
};

int32_t population_prepare(population &world, uint32_t count) noexcept;
int32_t population_update(void *context, const ft_simulation_tick &tick) noexcept;

#endif
