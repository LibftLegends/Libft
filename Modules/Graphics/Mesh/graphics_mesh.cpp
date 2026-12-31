#include "mesh.hpp"
#include <cmath>

static ft_bool finite_position(ft_render_position point) noexcept
{
    if (!std::isfinite(point.x) || !std::isfinite(point.y) || !std::isfinite(point.z))
        return (FT_FALSE);
    return (FT_TRUE);
}

static ft_render_position transform_point(const ft_transform_world &world, ft_render_position point) noexcept
{
    return (ft_render_position{
        world.xx * point.x + world.xy * point.y + world.xz * point.z + world.position_x,
        world.yx * point.x + world.yy * point.y + world.yz * point.z + world.position_y,
        world.zx * point.x + world.zy * point.y + world.zz * point.z + world.position_z});
}

int32_t mesh_expand(ft_mesh_view mesh, ft_transform_world world, uint32_t color,
    ft_render_triangle *triangles, ft_size_t capacity) noexcept
{
    if (mesh.index_count == 0U)
        return (FT_ERR_SUCCESS);
    if (!mesh.vertices || !mesh.indices || !triangles || mesh.index_count % 3U != 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (mesh.vertex_count > PTRDIFF_MAX / sizeof(ft_render_position)
        || mesh.index_count > PTRDIFF_MAX / sizeof(uint32_t)
        || capacity > PTRDIFF_MAX / sizeof(ft_render_triangle)
        || capacity < mesh.index_count / 3U)
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0U;
    while (index < mesh.index_count)
    {
        const uint32_t vertex = mesh.indices[index++];
        if (vertex >= mesh.vertex_count)
            return (FT_ERR_OUT_OF_RANGE);
        const ft_render_position point = mesh.vertices[vertex];
        if (!finite_position(point))
            return (FT_ERR_INVALID_ARGUMENT);
        if (!finite_position(transform_point(world, point)))
            return (FT_ERR_OUT_OF_RANGE);
    }
    index = 0U;
    while (index < mesh.index_count)
    {
        ft_render_triangle &triangle = triangles[index / 3U];
        triangle.color = color;
        ft_size_t corner = 0U;
        while (corner < 3U)
            triangle.vertices[corner++] = transform_point(world, mesh.vertices[mesh.indices[index++]]);
    }
    return (FT_ERR_SUCCESS);
}
