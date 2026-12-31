#ifndef FT_GRAPHICS_SHADER_HPP
# define FT_GRAPHICS_SHADER_HPP

#include "../Material/material.hpp"

struct ft_fragment
{
    ft_render_point position;
    double u;
    double v;
    double depth;
};

typedef int32_t (*ft_fragment_stage)(void *context, const ft_fragment &fragment,
    ft_material_sample &sample) noexcept;

struct ft_shader_stage
{
    ft_fragment_stage apply;
    void *context;
};

int32_t shader_fragment(const ft_material &material, ft_fragment fragment,
    const ft_shader_stage *stages, ft_size_t count, ft_material_sample &output) noexcept;

#endif
