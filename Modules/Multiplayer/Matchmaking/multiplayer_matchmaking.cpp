#include "matchmaking.hpp"

static ft_bool earlier(const ft_match_ticket &left, const ft_match_ticket &right) noexcept
{
    if (left.queued != right.queued)
        return (left.queued < right.queued);
    return (left.player < right.player);
}

static uint32_t rating_gap(uint32_t first, uint32_t second) noexcept
{
    if (first < second)
        return (second - first);
    return (first - second);
}

int32_t matchmaking_select(const ft_match_ticket *tickets, ft_size_t count,
    ft_match_pair &output) noexcept
{
    if (!tickets && count)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_match_ticket))
        return (FT_ERR_OUT_OF_RANGE);
    const ft_match_ticket *first = nullptr;
    const ft_match_ticket *second = nullptr;
    uint32_t distance = 0U;
    ft_size_t index = 0U;
    while (index < count)
    {
        const ft_match_ticket &candidate = tickets[index++];
        if (!candidate.player)
            return (FT_ERR_INVALID_ARGUMENT);
        ft_size_t next = 0U;
        while (next < count)
        {
            const ft_match_ticket &opponent = tickets[next++];
            if (&candidate == &opponent)
                continue ;
            if (candidate.player == opponent.player)
                return (FT_ERR_ALREADY_EXISTS);
            if (candidate.mode != opponent.mode || !earlier(candidate, opponent))
                continue ;
            const uint32_t gap = rating_gap(candidate.rating, opponent.rating);
            if (gap > candidate.tolerance || gap > opponent.tolerance)
                continue ;
            if (!first || earlier(candidate, *first)
                || (first == &candidate && (gap < distance
                    || (gap == distance && earlier(opponent, *second)))))
            {
                first = &candidate;
                second = &opponent;
                distance = gap;
            }
        }
    }
    if (!first)
        return (FT_ERR_NOT_FOUND);
    output = {first->player, second->player};
    return (FT_ERR_SUCCESS);
}
