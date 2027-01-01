#include "surface.hpp"

int32_t audio_surface(const ft_surface_cue *cues, ft_size_t count,
    uint32_t material, uint32_t event, uint32_t variant, uint64_t &sound) noexcept
{
    if (!cues && count)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    ft_size_t matches = 0;
    while (index < count)
    {
        const ft_surface_cue &cue = cues[index++];
        if (!cue.sound)
            return (FT_ERR_INVALID_ARGUMENT);
        if (cue.material == material && cue.event == event)
            matches++;
    }
    if (!matches)
        return (FT_ERR_NOT_FOUND);
    ft_size_t selected = variant % matches;
    index = 0;
    while (index < count)
    {
        const ft_surface_cue &cue = cues[index++];
        if (cue.material == material && cue.event == event)
        {
            if (!selected)
            {
                sound = cue.sound;
                return (FT_ERR_SUCCESS);
            }
            selected--;
        }
    }
    return (FT_ERR_NOT_FOUND);
}
