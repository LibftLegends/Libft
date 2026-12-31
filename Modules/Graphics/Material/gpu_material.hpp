#ifndef FT_GRAPHICS_GPU_MATERIAL_HPP
# define FT_GRAPHICS_GPU_MATERIAL_HPP

#include "material.hpp"

class ft_gpu_texture;
class ft_gpu_shader;

struct ft_gpu_material
{
    const ft_gpu_texture *texture = nullptr;
    const ft_gpu_shader *program = nullptr;
    uint32_t tint = 0xffffffffU;
    uint32_t mode = FT_MATERIAL_OPAQUE;
    uint8_t cutoff = 128U;
};

inline int32_t gpu_material_validate(const ft_gpu_material &material) noexcept
{
    if (!material.texture || material.mode > FT_MATERIAL_BLEND)
        return (FT_ERR_INVALID_ARGUMENT);
    return (FT_ERR_SUCCESS);
}

#endif
