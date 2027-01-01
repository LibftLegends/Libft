#include "faction.hpp"

int32_t game_standing(ft_faction_link *links, ft_size_t count,
    uint64_t observer, uint64_t subject, int32_t delta, ft_bool mutual) noexcept
{
    if (!links || !observer || !subject || observer == subject || mutual > 1)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_faction_link *forward = nullptr;
    ft_faction_link *reverse = nullptr;
    ft_size_t index = 0;
    while (index < count)
    {
        ft_faction_link &link = links[index++];
        if (link.observer == observer && link.subject == subject)
            forward = &link;
        if (link.observer == subject && link.subject == observer)
            reverse = &link;
    }
    if (!forward || (mutual && !reverse))
        return (FT_ERR_NOT_FOUND);
    int64_t first = static_cast<int64_t>(forward->standing) + delta;
    int64_t second = 0;
    if (mutual)
        second = static_cast<int64_t>(reverse->standing) + delta;
    if (first < INT32_MIN || first > INT32_MAX || second < INT32_MIN || second > INT32_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    forward->standing = static_cast<int32_t>(first);
    if (mutual)
        reverse->standing = static_cast<int32_t>(second);
    return (FT_ERR_SUCCESS);
}
