#ifndef FT_GRAPHICS_PARTICLE2D_HPP
# define FT_GRAPHICS_PARTICLE2D_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Graphics/Renderer/renderer.hpp"

struct ft_spark
{
    ft_render_point position;
    ft_render_point velocity;
    uint32_t life;
    uint32_t color;
};

struct ft_emitter
{
    ft_spark *particles;
    ft_size_t count;
    ft_size_t capacity;
    uint32_t seed;
};

int32_t emit_sparks(ft_emitter &emitter, ft_spark prototype, uint32_t spread,
    uint32_t amount) noexcept;
int32_t step_sparks(ft_emitter &emitter, ft_render_point acceleration) noexcept;

#endif
