#include "depth_pass.hpp"
#include "../Camera/graphics_camera_internal.hpp"
#include <cmath>
#include <cfloat>

int32_t shadow_depth_parameters(const ft_camera &camera, ft_shadow_depth &depth) noexcept
{
    ft_camera_view view{};
    int32_t status = camera_prepare(camera, {1,1}, view);
    if (status != FT_ERR_SUCCESS)
        return (status);
    double scale = camera.far_plane - camera.near_plane;
    double offset = camera.near_plane;
    ft_bool perspective = camera.projection == FT_CAMERA_PERSPECTIVE;
    if (perspective)
    {
        scale = 1.0 / camera.far_plane - 1.0 / camera.near_plane;
        offset = 1.0 / camera.near_plane;
    }
    if (!(std::abs(scale) <= FLT_MAX && offset <= FLT_MAX && offset >= FLT_MIN))
        return (FT_ERR_OUT_OF_RANGE);
    float factor = static_cast<float>(scale);
    float origin = static_cast<float>(offset);
    if (!(std::abs(factor) >= FLT_MIN && origin + factor > 0.0F))
        return (FT_ERR_OUT_OF_RANGE);
    depth = {factor, origin, perspective};
    return (FT_ERR_SUCCESS);
}
