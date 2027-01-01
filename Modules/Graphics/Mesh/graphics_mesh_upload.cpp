#include "upload.hpp"
#include <cmath>
#include <cfloat>

int32_t mesh_validate_upload(ft_mesh_view mesh) noexcept
{
    if (!mesh.vertices || !mesh.indices || !mesh.index_count || !mesh.vertex_count
        || mesh.index_count % 3)
        return (FT_ERR_INVALID_ARGUMENT);
    if (mesh.vertex_count > PTRDIFF_MAX / sizeof(ft_render_position)
        || mesh.index_count > PTRDIFF_MAX / sizeof(uint32_t) || mesh.index_count > INT32_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0;
    while (index < mesh.vertex_count)
    {
        const ft_render_position &point = mesh.vertices[index++];
        if (!(std::abs(point.x) <= FLT_MAX && std::abs(point.y) <= FLT_MAX
            && std::abs(point.z) <= FLT_MAX))
            return (FT_ERR_OUT_OF_RANGE);
    }
    index = 0;
    while (index < mesh.index_count)
    {
        if (mesh.indices[index++] >= mesh.vertex_count)
            return (FT_ERR_OUT_OF_RANGE);
    }
    return (FT_ERR_SUCCESS);
}
