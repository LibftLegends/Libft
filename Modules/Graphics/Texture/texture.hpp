#ifndef FT_GRAPHICS_TEXTURE_HPP
# define FT_GRAPHICS_TEXTURE_HPP

#include "../Render2D/render2d.hpp"

constexpr uint32_t FT_TEXTURE_CLAMP = 0U;
constexpr uint32_t FT_TEXTURE_REPEAT = 1U;
constexpr uint32_t FT_TEXTURE_NEAREST = 0U;
constexpr uint32_t FT_TEXTURE_LINEAR = 1U;

struct ft_texture_key
{
    uint64_t asset;
    uint64_t revision;
};

struct ft_texture_sampler
{
    uint32_t address = FT_TEXTURE_CLAMP;
    uint32_t filter = FT_TEXTURE_NEAREST;
};

typedef int32_t (*ft_texture_writer)(void *context, const ft_sprite_view &image) noexcept;

int32_t texture_upload(const ft_sprite_view &image, ft_texture_writer writer, void *context) noexcept;
int32_t texture_sample(const ft_sprite_view &image, ft_texture_sampler sampler,
    double u, double v, uint32_t &pixel) noexcept;

#endif
