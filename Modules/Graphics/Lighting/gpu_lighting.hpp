#ifndef FT_GRAPHICS_GPU_LIGHTING_HPP
# define FT_GRAPHICS_GPU_LIGHTING_HPP

#include "lighting.hpp"
#include <cmath>

class ft_gpu_texture;

constexpr ft_size_t FT_GPU_LIGHT_LIMIT = 8U;

struct ft_gpu_lighting
{
    const ft_directional_light *lights = nullptr;
    ft_size_t count = 0U;
    uint32_t ambient = 0U;
    const ft_gpu_texture *normals = nullptr;
    const ft_gpu_texture *shadow = nullptr;
    uint8_t receiver_depth = 255U;
    uint8_t bias = 0U;
    uint32_t radius = 0U;
    const ft_gpu_texture *visibility = nullptr;
};

inline int32_t gpu_lighting_validate(const ft_gpu_lighting &pass) noexcept
{
    if (pass.visibility && (pass.shadow || pass.bias || pass.radius))
        return (FT_ERR_INVALID_ARGUMENT);
    if ((!pass.lights && pass.count) || (pass.shadow && !pass.receiver_depth))
        return (FT_ERR_INVALID_ARGUMENT);
    if (pass.count > FT_GPU_LIGHT_LIMIT || pass.radius > 4U)
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0U;
    while (index < pass.count)
    {
        const ft_directional_light &light = pass.lights[index++];
        const ft_render_position &direction = light.toward_light;
        if (!std::isfinite(light.intensity) || light.intensity < 0.0
            || !std::isfinite(direction.x) || !std::isfinite(direction.y)
            || !std::isfinite(direction.z) || !(std::abs(direction.x) > 0.0
                || std::abs(direction.y) > 0.0 || std::abs(direction.z) > 0.0))
            return (FT_ERR_INVALID_ARGUMENT);
        if (light.intensity > 65535.0)
            return (FT_ERR_OUT_OF_RANGE);
    }
    return (FT_ERR_SUCCESS);
}

#endif
