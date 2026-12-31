#include "lighting.hpp"
#include <cmath>

static ft_bool normalize_direction(ft_render_position &direction) noexcept
{
    if (!std::isfinite(direction.x) || !std::isfinite(direction.y) || !std::isfinite(direction.z))
        return (FT_FALSE);
    const double scale = std::fmax(std::abs(direction.x),
        std::fmax(std::abs(direction.y), std::abs(direction.z)));
    if (scale <= 0.0)
        return (FT_FALSE);
    direction.x /= scale;
    direction.y /= scale;
    direction.z /= scale;
    const double length = std::hypot(direction.x, direction.y, direction.z);
    direction.x /= length;
    direction.y /= length;
    direction.z /= length;
    return (FT_TRUE);
}

int32_t lighting_diffuse(uint32_t color, ft_render_position normal, uint32_t ambient,
    const ft_directional_light *lights, ft_size_t count, uint32_t &output) noexcept
{
    if ((!lights && count) || !normalize_direction(normal))
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_directional_light))
        return (FT_ERR_OUT_OF_RANGE);
    double channels[3] = {static_cast<double>(ambient & 255U),
        static_cast<double>((ambient >> 8U) & 255U), static_cast<double>((ambient >> 16U) & 255U)};
    ft_size_t index = 0U;
    while (index < count)
    {
        ft_directional_light light = lights[index++];
        if (!std::isfinite(light.intensity) || light.intensity < 0.0
            || !normalize_direction(light.toward_light))
            return (FT_ERR_INVALID_ARGUMENT);
        const ft_render_position &direction = light.toward_light;
        const double cosine = normal.x * direction.x + normal.y * direction.y + normal.z * direction.z;
        if (cosine <= 0.0)
            continue ;
        const double power = std::fmin(255.0, std::fmin(1.0, cosine) * light.intensity);
        uint32_t channel = 0U;
        while (channel < 3U)
        {
            channels[channel] += power * ((light.rgb >> (channel * 8U)) & 255U);
            ++channel;
        }
    }
    uint32_t result = color & 0xff000000U;
    uint32_t channel = 0U;
    while (channel < 3U)
    {
        const uint32_t shift = channel * 8U;
        const double value = ((color >> shift) & 255U) * std::fmin(255.0, channels[channel]) / 255.0;
        result |= static_cast<uint32_t>(value + 0.5) << shift;
        ++channel;
    }
    output = result;
    return (FT_ERR_SUCCESS);
}
