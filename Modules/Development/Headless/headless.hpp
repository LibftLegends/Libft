#ifndef FT_DEVELOPMENT_HEADLESS_HPP
# define FT_DEVELOPMENT_HEADLESS_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Engine/Simulation/simulation.hpp"

typedef int32_t (*ft_headless_step)(void *, const ft_simulation_tick &, uint64_t &) noexcept;

struct ft_headless_run
{
    ft_simulation_config config;
    uint64_t next;
    uint64_t held;
    uint64_t digest;
};

int32_t headless_advance(ft_headless_run &run, const uint64_t *held,
    ft_size_t count, ft_headless_step step, void *context) noexcept;

#endif
