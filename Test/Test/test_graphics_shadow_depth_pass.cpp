#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Shadow/depth_pass.hpp"
#include <cmath>

FT_TEST(test_graphics_shadow_depth_pass_reconstruction)
{
    ft_camera camera{};
    camera.near_plane = 1;
    camera.far_plane = 16;
    ft_shadow_depth params{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_depth_parameters(camera, params));
    FT_ASSERT_EQ(1, params.perspective);
    FT_ASSERT_EQ(1, std::abs(1.0 / (params.scale + params.offset) - 16.0) < 0.001);
    camera.projection = FT_CAMERA_ORTHOGRAPHIC;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_depth_parameters(camera, params));
    FT_ASSERT_EQ(0, params.perspective);
    FT_ASSERT_EQ(1, std::abs(params.scale + params.offset - 16.0) < 0.001);
    camera.far_plane = 1e100;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_depth_parameters(camera, params));
    camera.projection = FT_CAMERA_PERSPECTIVE;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_depth_parameters(camera, params));
    camera.near_plane = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_depth_parameters(camera, params));
    return (1);
}
