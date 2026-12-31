#include "material.hpp"

static uint32_t multiply_colors(uint32_t first, uint32_t second) noexcept
{
    uint32_t result = 0U;
    uint32_t shift = 0U;
    while (shift < 32U)
    {
        const uint32_t product = ((first >> shift) & 255U) * ((second >> shift) & 255U);
        result |= ((product + 127U) / 255U) << shift;
        shift += 8U;
    }
    return (result);
}

int32_t material_sample(const ft_material &material, double u, double v,
    ft_material_sample &output) noexcept
{
    if (material.mode > FT_MATERIAL_BLEND)
        return (FT_ERR_INVALID_ARGUMENT);
    uint32_t color = material.tint;
    if (material.texture)
    {
        uint32_t pixel = 0U;
        const int32_t status = texture_sample(*material.texture, material.sampler, u, v, pixel);
        if (status != FT_ERR_SUCCESS)
            return (status);
        color = multiply_colors(color, pixel);
    }
    const uint32_t alpha = color >> 24U;
    if ((material.mode == FT_MATERIAL_MASK && alpha < material.cutoff)
        || (material.mode == FT_MATERIAL_BLEND && alpha == 0U))
        output = {0U, FT_TRUE};
    else
    {
        if (material.mode != FT_MATERIAL_BLEND)
            color |= 0xff000000U;
        output = {color, FT_FALSE};
    }
    return (FT_ERR_SUCCESS);
}
