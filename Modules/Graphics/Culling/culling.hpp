#ifndef FT_GRAPHICS_CULLING_HPP
# define FT_GRAPHICS_CULLING_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Graphics/Renderer/renderer.hpp"



int32_t cull_visible(ft_render_rect view, ft_render_rect object, ft_bool &visible) noexcept;

#endif
