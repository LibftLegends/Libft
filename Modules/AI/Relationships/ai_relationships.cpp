#include "relationships.hpp"

static int32_t adjust_bond(int32_t value, int32_t delta) noexcept
{
    int64_t next = static_cast<int64_t>(value) + delta;
    if (next < -1000)
        return (-1000);
    if (next > 1000)
        return (1000);
    return (static_cast<int32_t>(next));
}

int32_t ai_influence(ft_ai_bond *bonds, ft_size_t count, ft_ai_bond change,
    ft_size_t &index) noexcept
{
    if (!bonds || !change.subject)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t slot = count;
    ft_size_t cursor = 0;
    while (cursor < count)
    {
        if (bonds[cursor].subject == change.subject)
        {
            slot = cursor;
            break ;
        }
        if (!bonds[cursor].subject && slot == count)
            slot = cursor;
        cursor++;
    }
    if (slot == count)
        return (FT_ERR_FULL);
    ft_ai_bond previous = bonds[slot];
    if (!previous.subject)
        previous = {};
    bonds[slot] = {change.subject, adjust_bond(previous.trust, change.trust),
        adjust_bond(previous.hostility, change.hostility),
        adjust_bond(previous.loyalty, change.loyalty),
        adjust_bond(previous.reputation, change.reputation)};
    index = slot;
    return (FT_ERR_SUCCESS);
}
