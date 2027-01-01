#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Render3D/projection.hpp"
#include <cmath>

FT_TEST(test_graphics_render3d_projection_matches_cpu)
{
    ft_camera camera{};
    camera.pose.position_x = 3.0;
    camera.pose.position_z = 1.0;
    while (camera.projection <= FT_CAMERA_ORTHOGRAPHIC)
    {
        ft_clip_matrix matrix{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_projection(camera, {320,180}, matrix));
        int32_t sample = 1;
        while (sample <= 100)
        {
            ft_render_position point{3.25, 0.5, 1.0 - sample};
            ft_camera_sample cpu{};
            FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_project(camera, {320,180}, point, cpu));
            const float *data = matrix.values;
            double divisor = data[11] * point.z + data[15];
            double column = 160.0 * (1.0 + (data[0] * point.x + data[12]) / divisor);
            double row = 90.0 * (1.0 - (data[5] * point.y + data[13]) / divisor);
            FT_ASSERT_EQ(1, std::abs(cpu.x - column) < 0.001);
            FT_ASSERT_EQ(1, std::abs(cpu.y - row) < 0.001);
            sample++;
        }
        camera.projection++;
    }
    return (1);
}

FT_TEST(test_graphics_render3d_projection_failure_preserves_matrix)
{
    ft_camera camera{};
    ft_clip_matrix matrix{};
    matrix.values[0] = 7.0F;
    camera.pose.position_x = 1e100;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render3d_projection(camera, {1,1}, matrix));
    camera.far_plane = camera.near_plane;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render3d_projection(camera, {1,1}, matrix));
    FT_ASSERT_EQ(1, matrix.values[0] > 6.99F);
    return (1);
}
