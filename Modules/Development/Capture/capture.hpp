#ifndef FT_DEVELOPMENT_CAPTURE_HPP
# define FT_DEVELOPMENT_CAPTURE_HPP

#include "../../Graphics/Renderer/renderer.hpp"

int32_t development_capture(const ft_renderer &renderer, uint32_t *pixels,
    ft_size_t capacity, ft_render_frame &output) noexcept;

#endif
