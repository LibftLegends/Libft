#pragma once
#include "ft_gpu_texture.hpp"

ft_bool gpgr_has_current_context() noexcept;
int32_t gpgr_create_texture(GLuint &texture, ft_render_size size,
    const uint32_t *pixels, GLint stride) noexcept;
