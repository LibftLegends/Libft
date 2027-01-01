#include "ambience.hpp"

int32_t audio_ambience(ft_ambient_layer *layers, ft_size_t count,
    uint64_t environment, uint32_t ticks) noexcept
{
    if (!layers && count)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_ambient_layer &layer = layers[index++];
        if (layer.volume > 1000 || layer.current > 1000 || !layer.fade
            || (layer.required & layer.excluded))
            return (FT_ERR_INVALID_ARGUMENT);
    }
    index = 0;
    while (index < count)
    {
        ft_ambient_layer &layer = layers[index++];
        uint32_t target = 0;
        if ((environment & layer.required) == layer.required && !(environment & layer.excluded))
            target = layer.volume;
        uint64_t step = static_cast<uint64_t>(layer.fade) * ticks;
        if (target > layer.current && step < target - layer.current)
            layer.current += static_cast<uint32_t>(step);
        else if (target < layer.current && step < layer.current - target)
            layer.current -= static_cast<uint32_t>(step);
        else
            layer.current = target;
    }
    return (FT_ERR_SUCCESS);
}
