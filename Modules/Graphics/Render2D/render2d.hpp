#ifndef FT_RENDER2D_HPP
# define FT_RENDER2D_HPP

#include "../Renderer/renderer.hpp"

// Borrowed straight-alpha AARRGGBB pixels. Stride and count are in pixels.
struct ft_sprite_view
{
    const uint32_t *pixels;
    ft_size_t count;
    ft_render_size size;
    ft_size_t stride;
};

inline int32_t render2d_validate_image(const ft_sprite_view &image) noexcept
{
    if (image.pixels == nullptr || image.size.width <= 0 || image.size.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_size_t width = static_cast<ft_size_t>(image.size.width);

    if (image.stride < width)
        return (FT_ERR_INVALID_ARGUMENT);
    if (image.count > PTRDIFF_MAX / sizeof(uint32_t) || image.count < width
        || static_cast<ft_size_t>(image.size.height - 1) > (image.count - width) / image.stride)
        return (FT_ERR_OUT_OF_RANGE);
    return (FT_ERR_SUCCESS);
}

struct ft_sprite_instance
{
    ft_render_rect source;
    ft_render_rect destination;
};

int32_t render2d_sprite(ft_renderer &renderer, const ft_sprite_view &image,
    ft_render_rect source, ft_render_rect destination) noexcept;
int32_t render2d_batch(ft_renderer &renderer, const ft_sprite_view &image,
    const ft_sprite_instance *instances, ft_size_t count) noexcept;

#endif
