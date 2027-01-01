#include "lod.hpp"

int32_t lod_select(const ft_detail_band *bands, ft_size_t count,
    uint32_t distance, ft_size_t &level) noexcept
{
    if (!bands || !count || (level != SIZE_MAX && level >= count))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_detail_band &band = bands[index];
        if (!band.interval || band.enter > band.leave
            || (index && (bands[index - 1].leave >= band.enter
                || bands[index - 1].interval > band.interval)))
            return (FT_ERR_INVALID_ARGUMENT);
        index++;
    }
    if (level == SIZE_MAX)
        level = 0;
    while (level + 1 < count && distance > bands[level].leave)
        level++;
    while (level && distance <= bands[level - 1].enter)
        level--;
    return (FT_ERR_SUCCESS);
}
