#ifndef FT_GRAPHICS_MESH_HPP
# define FT_GRAPHICS_MESH_HPP

#include "../Render3D/render3d.hpp"

struct ft_mesh_view
{
    const ft_render_position *vertices;
    ft_size_t vertex_count;
    const uint32_t *indices;
    ft_size_t index_count;
};

int32_t mesh_expand(ft_mesh_view mesh, ft_transform_world world, uint32_t color,
    ft_render_triangle *triangles, ft_size_t capacity) noexcept;

#endif
