#ifndef FT_GRAPHICS_MATERIAL_HPP
# define FT_GRAPHICS_MATERIAL_HPP

#include "../Texture/texture.hpp"

constexpr uint32_t FT_MATERIAL_OPAQUE = 0U;
constexpr uint32_t FT_MATERIAL_MASK = 1U;
constexpr uint32_t FT_MATERIAL_BLEND = 2U;

struct ft_material
{
    uint32_t tint = 0xffffffffU;
    const ft_sprite_view *texture = nullptr;
    ft_texture_sampler sampler = {};
    uint32_t mode = FT_MATERIAL_OPAQUE;
    uint8_t cutoff = 128U;
};

struct ft_material_sample
{
    uint32_t color;
    ft_bool discard;
};

int32_t material_sample(const ft_material &material, double u, double v,
    ft_material_sample &output) noexcept;

#endif
