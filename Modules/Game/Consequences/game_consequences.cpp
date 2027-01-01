#include "consequences.hpp"

int32_t game_apply_choice(ft_outcome &state, uint64_t action,
    const ft_consequence *rules, ft_size_t count) noexcept
{
    if (!action || (!rules && count))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_outcome next = state;
    ft_bool matched = FT_FALSE;
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_consequence &rule = rules[index++];
        if (!rule.action || (rule.grant & rule.remove) || (rule.required & rule.blocked))
            return (FT_ERR_INVALID_ARGUMENT);
        if (action != rule.action || (next.flags & rule.required) != rule.required
            || (next.flags & rule.blocked))
            continue;
        int64_t score = static_cast<int64_t>(next.reputation) + rule.reputation;
        if (score < INT32_MIN || score > INT32_MAX)
            return (FT_ERR_OUT_OF_RANGE);
        next.reputation = static_cast<int32_t>(score);
        next.flags = (next.flags & ~rule.remove) | rule.grant;
        matched = FT_TRUE;
    }
    if (!matched)
        return (FT_ERR_NOT_FOUND);
    state = next;
    return (FT_ERR_SUCCESS);
}
