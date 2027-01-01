#ifndef FT_DEVELOPMENT_SCENARIO_BUILDER_HPP
# define FT_DEVELOPMENT_SCENARIO_BUILDER_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Development/Scenario/scenario.hpp"

struct ft_scenario_builder
{
    ft_scenario_action *actions;
    ft_size_t count;
    ft_size_t capacity;
    uint64_t ticks;
};

int32_t scenario_hold(ft_scenario_builder &builder, uint32_t action,
    uint64_t first, uint64_t duration) noexcept;

#endif
