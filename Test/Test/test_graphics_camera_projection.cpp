#include "test_graphics_renderer_helpers.hpp"
#include "../../Modules/Graphics/Camera/camera.hpp"
#include <cmath>

FT_TEST(test_graphics_camera_perspective_and_orthographic_scale)
{
    ft_camera camera;
    ft_camera_sample sample = {};
    ft_render_position result = {};
    const ft_render_size canvas = {800, 400};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_project(camera, canvas, {1.0, 0.5, -2.0}, sample));
    FT_ASSERT_DOUBLE_EQ(500.0, sample.x);
    FT_ASSERT_DOUBLE_EQ(150.0, sample.y);
    FT_ASSERT_DOUBLE_EQ(2.0, sample.depth);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_project(camera, canvas, {1.0, 0.5, -4.0}, sample));
    FT_ASSERT_DOUBLE_EQ(450.0, sample.x);
    FT_ASSERT_DOUBLE_EQ(175.0, sample.y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_unproject(camera, canvas, sample, result));
    FT_ASSERT_DOUBLE_EQ(1.0, result.x);
    FT_ASSERT_DOUBLE_EQ(0.5, result.y);
    FT_ASSERT_DOUBLE_EQ(-4.0, result.z);
    camera.projection = FT_CAMERA_ORTHOGRAPHIC;
    camera.vertical_span = 4.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_project(camera, canvas, {1.0, 0.5, -4.0}, sample));
    FT_ASSERT_DOUBLE_EQ(500.0, sample.x);
    FT_ASSERT_DOUBLE_EQ(150.0, sample.y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_project(camera, canvas, {1.0, 0.5, -2.0}, sample));
    FT_ASSERT_DOUBLE_EQ(500.0, sample.x);
    FT_ASSERT_DOUBLE_EQ(150.0, sample.y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_unproject(camera, canvas, sample, result));
    FT_ASSERT_DOUBLE_EQ(1.0, result.x);
    FT_ASSERT_DOUBLE_EQ(0.5, result.y);
    FT_ASSERT_DOUBLE_EQ(-2.0, result.z);
    return (1);
}

FT_TEST(test_graphics_camera_depth_boundaries_and_offscreen_coordinates)
{
    ft_camera camera;
    ft_camera_sample sample = {};
    ft_render_position point = {};
    const ft_render_size canvas = {5, 5};

    camera.near_plane = 1.0;
    camera.far_plane = 9.0;
    while (camera.projection <= FT_CAMERA_ORTHOGRAPHIC)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_project(camera, canvas, {-4.0, -4.0, -1.0}, sample));
        FT_ASSERT(sample.x < 0.0 && sample.y > 5.0);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_unproject(camera, canvas, sample, point));
        FT_ASSERT_DOUBLE_EQ(-4.0, point.x);
        FT_ASSERT_DOUBLE_EQ(-4.0, point.y);
        FT_ASSERT_DOUBLE_EQ(-1.0, point.z);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_project(camera, canvas, {0.0, 0.0, -9.0}, sample));
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, camera_project(camera, canvas, {0.0, 0.0, 1.0}, sample));
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, camera_project(camera, canvas, {1.0, 1.0, -0.99}, sample));
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, camera_project(camera, canvas, {1.0, 1.0, -9.01}, sample));
        FT_ASSERT_DOUBLE_EQ(2.5, sample.x);
        FT_ASSERT_DOUBLE_EQ(2.5, sample.y);
        FT_ASSERT_DOUBLE_EQ(9.0, sample.depth);
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, camera_unproject(camera, canvas, {1.0, 1.0, 0.0}, point));
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, camera_unproject(camera, canvas, {1.0, 1.0, 10.0}, point));
        FT_ASSERT_DOUBLE_EQ(-1.0, point.z);
        ++camera.projection;
    }
    return (1);
}

FT_TEST(test_graphics_camera_transform_parent_and_rotated_pick)
{
    ft_transform_tree tree;
    ft_transform_handle player = {};
    ft_transform_handle head = {};
    ft_transform_local pose;
    ft_camera camera;
    ft_camera_sample sample = {};
    ft_camera_ray ray = {};
    const ft_render_size canvas = {101, 51};

    pose.position_x = 10.0;
    pose.position_z = 4.0;
    pose.radians_y = 1.5707963267948966;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, player));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(2U, head));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(player, pose));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(head, player));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(head, {0.0, 2.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(head, camera.pose));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_project(camera, canvas, {6.0, 2.0, 4.0}, sample));
    FT_ASSERT_DOUBLE_EQ(50.5, sample.x);
    FT_ASSERT_DOUBLE_EQ(25.5, sample.y);
    FT_ASSERT_DOUBLE_EQ(4.0, sample.depth);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_pick(camera, canvas, {50, 25}, ray));
    FT_ASSERT_DOUBLE_EQ(9.9, ray.origin.x);
    FT_ASSERT_DOUBLE_EQ(2.0, ray.origin.y);
    FT_ASSERT_DOUBLE_EQ(4.0, ray.origin.z);
    FT_ASSERT_DOUBLE_EQ(-1.0, ray.direction.x);
    FT_ASSERT_DOUBLE_EQ(0.0, ray.direction.y);
    FT_ASSERT_DOUBLE_EQ(0.0, ray.direction.z);
    return (1);
}

FT_TEST(test_graphics_camera_hidpi_letterbox_pick_and_resize)
{
    ft_renderer renderer;
    ft_camera camera;
    ft_camera_ray ray = {};
    ft_render_point cell = {};
    ft_camera_sample sample = {};
    const ft_render_size canvas = {8, 4};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({canvas, {12, 4}, {24, 8}}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.window_to_canvas({1, 0}, cell));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas({2, 0}, cell));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_pick(camera, canvas, cell, ray));
    FT_ASSERT_DOUBLE_EQ(1.0, std::hypot(ray.direction.x, ray.direction.y, ray.direction.z));
    FT_ASSERT(ray.direction.x < 0.0 && ray.direction.y > 0.0 && ray.direction.z < 0.0);
    const ft_render_position target = {ray.origin.x + ray.direction.x,
        ray.origin.y + ray.direction.y, ray.origin.z + ray.direction.z};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_project(camera, canvas, target, sample));
    FT_ASSERT_DOUBLE_EQ(0.5, sample.x);
    FT_ASSERT_DOUBLE_EQ(0.5, sample.y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize({canvas, {8, 8}, {8, 8}}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, renderer.window_to_canvas({7, 6}, cell));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.window_to_canvas({7, 5}, cell));
    camera.projection = FT_CAMERA_ORTHOGRAPHIC;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, camera_pick(camera, canvas, cell, ray));
    FT_ASSERT_DOUBLE_EQ(1.75, ray.origin.x);
    FT_ASSERT_DOUBLE_EQ(-0.75, ray.origin.y);
    FT_ASSERT_DOUBLE_EQ(-0.1, ray.origin.z);
    FT_ASSERT_DOUBLE_EQ(0.0, ray.direction.x);
    FT_ASSERT_DOUBLE_EQ(0.0, ray.direction.y);
    FT_ASSERT_DOUBLE_EQ(-1.0, ray.direction.z);
    return (1);
}
