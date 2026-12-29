#ifndef GRAPHICS_RENDERER_INTERNAL_HPP
# define GRAPHICS_RENDERER_INTERNAL_HPP

#ifndef LIBFT_INTERNAL_HEADERS
# error "Internal Graphics header"
#endif

#include "renderer.hpp"

struct ft_renderer_access
{
    static ft_render_layout raster_layout(const ft_renderer &renderer) noexcept;
    static ft_render_rect clip(const ft_render_layout &layout, ft_render_rect rectangle) noexcept;
    static int32_t target(ft_renderer &renderer, ft_render_rect rectangle,
        ft_render_rect &area, uint32_t *&pixels, const char *method) noexcept;
};

#endif
