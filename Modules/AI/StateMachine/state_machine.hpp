#ifndef FT_AI_STATE_MACHINE_HPP
# define FT_AI_STATE_MACHINE_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_ai_transition
{
    uint32_t from;
    uint32_t event;
    uint32_t to;
};

typedef int32_t (*ft_ai_guard)(void *context, const ft_ai_transition &edge,
    ft_bool &allowed) noexcept;
typedef int32_t (*ft_ai_action)(void *context, const ft_ai_transition &edge) noexcept;

struct ft_ai_rule
{
    ft_ai_transition edge;
    ft_ai_guard guard = nullptr;
    ft_ai_action action = nullptr;
};

int32_t ai_transition(uint32_t state, uint32_t event, const ft_ai_rule *rules,
    ft_size_t count, void *context, uint32_t &next) noexcept;

#endif
