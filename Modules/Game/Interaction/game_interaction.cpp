#include "interaction.hpp"

int32_t game_interaction(const ft_interaction *offers, ft_size_t count,
    uint64_t context, ft_size_t &selected) noexcept
{
    if (!offers && count)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t best = count;
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_interaction &offer = offers[index];
        if (!offer.id || (offer.required & offer.blocked))
            return (FT_ERR_INVALID_ARGUMENT);
        if (offer.distance <= offer.reach && (context & offer.required) == offer.required
            && !(context & offer.blocked) && (best == count || offer.priority > offers[best].priority
                || (offer.priority == offers[best].priority && offer.distance < offers[best].distance)))
            best = index;
        index++;
    }
    if (best == count)
        return (FT_ERR_NOT_FOUND);
    selected = best;
    return (FT_ERR_SUCCESS);
}
