#ifndef FT_GAME_WORLD_EVENT_HPP
# define FT_GAME_WORLD_EVENT_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_world_trigger
{
    uint64_t required;
    uint64_t blocked;
    uint64_t earliest;
    uint64_t interval;
    ft_bool exhausted;
};

typedef int32_t (*ft_world_event_action)(void *, uint64_t) noexcept;

int32_t game_trigger(ft_world_trigger &trigger, uint64_t flags, uint64_t tick,
    ft_world_event_action action, void *context, ft_bool &fired) noexcept;

#endif
