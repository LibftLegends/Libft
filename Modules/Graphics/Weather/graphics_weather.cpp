#include "weather.hpp"

int32_t weather_layer(ft_climate climate, ft_render_point origin, uint32_t density,
    ft_weather_layer &layer) noexcept
{
    if (climate.precipitation > 1000 || climate.fog > 1000)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_spark particle{origin, {climate.wind, 6}, 60, 0x996c98d9U};
    if (climate.temperature <= 0)
    {
        particle.velocity.y = 1;
        particle.life = 360;
        particle.color = 0xeeffffffU;
    }
    layer = {particle, static_cast<uint32_t>(static_cast<uint64_t>(density)
        * climate.precipitation / 1000), static_cast<uint8_t>(climate.fog * 255 / 1000)};
    return (FT_ERR_SUCCESS);
}
