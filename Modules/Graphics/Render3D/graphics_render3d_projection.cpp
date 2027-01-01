#include "projection.hpp"
#include "../Camera/graphics_camera_internal.hpp"
#include <cmath>
#include <cfloat>

int32_t render3d_projection(const ft_camera &camera, ft_render_size size,
    ft_clip_matrix &matrix) noexcept
{
    ft_camera_view view{};
    int32_t status = camera_prepare(camera, size, view);
    if (status != FT_ERR_SUCCESS)
        return (status);
    const ft_transform_world &pose = camera.pose;
    const double near_plane = camera.near_plane;
    const double far_plane = camera.far_plane;
    const double range = far_plane - near_plane;
    double scale = 2.0 / range;
    double offset = -(far_plane + near_plane) / range;
    double perspective = 0.0;
    if (camera.projection == FT_CAMERA_PERSPECTIVE)
    {
        scale = -offset;
        offset = -2.0 * near_plane * (far_plane / range);
        perspective = 1.0;
    }
    const double horizontal = view.scale / view.center_x;
    const double vertical = view.scale / view.center_y;
    double data[16] = {horizontal * pose.xx, vertical * pose.xy, -scale * pose.xz, -perspective * pose.xz,
        horizontal * pose.yx, vertical * pose.yy, -scale * pose.yz, -perspective * pose.yz,
        horizontal * pose.zx, vertical * pose.zy, -scale * pose.zz, -perspective * pose.zz,
        0.0, 0.0, offset, 1.0 - perspective};
    uint32_t index = 0;
    while (index < 4)
    {
        data[index + 12] -= pose.position_x * data[index] + pose.position_y * data[index + 4]
            + pose.position_z * data[index + 8];
        index++;
    }
    ft_clip_matrix result{};
    index = 0;
    while (index < 16)
    {
        if (!(std::abs(data[index]) <= FLT_MAX))
            return (FT_ERR_OUT_OF_RANGE);
        result.values[index] = static_cast<float>(data[index]);
        index++;
    }
    matrix = result;
    return (FT_ERR_SUCCESS);
}
