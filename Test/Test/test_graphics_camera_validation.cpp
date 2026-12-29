#include "test_graphics_renderer_helpers.hpp"
#include "../../Modules/Graphics/Camera/camera.hpp"
#include <limits>

static constexpr double INFINITE_VALUE = std::numeric_limits<double>::infinity();
static constexpr double INVALID_VALUE = std::numeric_limits<double>::quiet_NaN();

static int32_t rejects_camera(const ft_camera &camera, ft_render_size size, int32_t error)
{
    ft_camera_sample sample = {1.0, 2.0, 3.0};
    ft_render_position position = {4.0, 5.0, -6.0};
    ft_camera_ray ray = {{7.0, 8.0, 9.0}, {10.0, 11.0, 12.0}};

    FT_ASSERT_EQ(error, camera_project(camera, size, position, sample));
    FT_ASSERT_EQ(error, camera_unproject(camera, size, sample, position));
    FT_ASSERT_EQ(error, camera_pick(camera, size, {0, 0}, ray));
    FT_ASSERT_DOUBLE_EQ(1.0, sample.x);
    FT_ASSERT_DOUBLE_EQ(2.0, sample.y);
    FT_ASSERT_DOUBLE_EQ(3.0, sample.depth);
    FT_ASSERT_DOUBLE_EQ(4.0, position.x);
    FT_ASSERT_DOUBLE_EQ(5.0, position.y);
    FT_ASSERT_DOUBLE_EQ(-6.0, position.z);
    FT_ASSERT_DOUBLE_EQ(7.0, ray.origin.x);
    FT_ASSERT_DOUBLE_EQ(8.0, ray.origin.y);
    FT_ASSERT_DOUBLE_EQ(9.0, ray.origin.z);
    FT_ASSERT_DOUBLE_EQ(10.0, ray.direction.x);
    FT_ASSERT_DOUBLE_EQ(11.0, ray.direction.y);
    FT_ASSERT_DOUBLE_EQ(12.0, ray.direction.z);
    return (1);
}

FT_TEST(test_graphics_camera_validation_canvas_lens_and_depth)
{
    const ft_render_size size = {16, 9};
    ft_camera camera;

    FT_ASSERT(rejects_camera(camera, {0, 9}, FT_ERR_INVALID_ARGUMENT));
    FT_ASSERT(rejects_camera(camera, {16, -1}, FT_ERR_INVALID_ARGUMENT));
    camera.projection = UINT32_MAX;
    FT_ASSERT(rejects_camera(camera, size, FT_ERR_INVALID_ARGUMENT));
    camera = {};
    camera.vertical_fov = 3.141592653589793;
    FT_ASSERT(rejects_camera(camera, size, FT_ERR_INVALID_ARGUMENT));
    camera = {};
    camera.far_plane = camera.near_plane;
    FT_ASSERT(rejects_camera(camera, size, FT_ERR_INVALID_ARGUMENT));
    const double invalid[] = {-1.0, 0.0, INVALID_VALUE, INFINITE_VALUE};
    uint32_t index = 0U;

    while (index < 4U)
    {
        camera = {};
        camera.near_plane = invalid[index];
        FT_ASSERT(rejects_camera(camera, size, FT_ERR_INVALID_ARGUMENT));
        camera = {};
        camera.far_plane = invalid[index];
        FT_ASSERT(rejects_camera(camera, size, FT_ERR_INVALID_ARGUMENT));
        camera = {};
        camera.vertical_fov = invalid[index];
        FT_ASSERT(rejects_camera(camera, size, FT_ERR_INVALID_ARGUMENT));
        camera = {};
        camera.projection = FT_CAMERA_ORTHOGRAPHIC;
        camera.vertical_span = invalid[index++];
        FT_ASSERT(rejects_camera(camera, size, FT_ERR_INVALID_ARGUMENT));
    }
    camera.vertical_span = std::numeric_limits<double>::min();
    FT_ASSERT(rejects_camera(camera, size, FT_ERR_OUT_OF_RANGE));
    camera = {};
    camera.vertical_fov = std::numeric_limits<double>::denorm_min();
    FT_ASSERT(rejects_camera(camera, size, FT_ERR_OUT_OF_RANGE));
    return (1);
}

FT_TEST(test_graphics_camera_validation_rigid_pose)
{
    const ft_render_size size = {10, 10};
    ft_camera camera;

    camera.pose.xx = -1.0;
    FT_ASSERT(rejects_camera(camera, size, FT_ERR_INVALID_ARGUMENT));
    camera.pose.xx = 2.0;
    FT_ASSERT(rejects_camera(camera, size, FT_ERR_INVALID_ARGUMENT));
    camera = {};
    camera.pose.xy = 1.0;
    camera.pose.yy = 0.0;
    FT_ASSERT(rejects_camera(camera, size, FT_ERR_INVALID_ARGUMENT));
    camera = {};
    camera.pose.yz = 0.001;
    FT_ASSERT(rejects_camera(camera, size, FT_ERR_INVALID_ARGUMENT));
    camera = {};
    camera.pose.position_z = INFINITE_VALUE;
    FT_ASSERT(rejects_camera(camera, size, FT_ERR_INVALID_ARGUMENT));
    camera = {};
    camera.pose.zx = INVALID_VALUE;
    FT_ASSERT(rejects_camera(camera, size, FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_graphics_camera_validation_samples_and_overflow)
{
    const ft_render_size size = {10, 4};
    ft_camera camera;
    ft_camera_sample sample = {1.0, 2.0, 3.0};
    ft_render_position point = {4.0, 5.0, 6.0};
    ft_camera_ray ray = {};
    const double largest = std::numeric_limits<double>::max();

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, camera_project(camera, size, {0.0, INVALID_VALUE, -1.0}, sample));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, camera_project(camera, size, {largest, 0.0, -1.0}, sample));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, camera_unproject(camera, size, {INFINITE_VALUE, 0.0, 2.0}, point));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, camera_unproject(camera, size, {1.0, 0.0, INVALID_VALUE}, point));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, camera_unproject(camera, size, {largest, 0.0, 4.0}, point));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, camera_pick(camera, size, {-1, 0}, ray));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, camera_pick(camera, size, {0, -1}, ray));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, camera_pick(camera, size, {10, 0}, ray));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, camera_pick(camera, size, {0, 4}, ray));
    camera.pose.position_x = -largest;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, camera_project(camera, size, {largest, 0.0, -1.0}, sample));
    FT_ASSERT_DOUBLE_EQ(1.0, sample.x);
    FT_ASSERT_DOUBLE_EQ(4.0, point.x);
    FT_ASSERT_DOUBLE_EQ(0.0, ray.direction.z);
    return (1);
}
