#pragma once
#include "ft_gpu_texture.hpp"

int32_t gpgr_create_texture(GLuint &texture, ft_render_size size,
    const uint32_t *pixels, GLint stride) noexcept;
