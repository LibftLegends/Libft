#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Shadow/shadow.hpp"
#include <limits>

FT_TEST(test_graphics_render3d_depth_nearest_and_clear)
{
    double cells[] = {7.0, 7.0, 7.0, 7.0, 9.0};
    ft_render_triangle faces[] = {
        {{{-4, -4, -3}, {4, -4, -3}, {0, 4, -3}}, 0xff000000U},
        {{{-4, -4, -2}, {4, -4, -2}, {0, 4, -2}}, 0xff000000U}
    };
    ft_camera camera = {};
    camera.projection = FT_CAMERA_ORTHOGRAPHIC;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_depth(camera, {2, 2}, {cells, 5U}, faces, 2U));
    ft_size_t index = 0U;
    while (index < 4U)
    {
        FT_ASSERT_DOUBLE_EQ(2.0, cells[index]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_depth(camera, {2, 2}, {cells, 5U}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(0.0, cells[0]);
    FT_ASSERT_DOUBLE_EQ(0.0, cells[3]);
    FT_ASSERT_DOUBLE_EQ(9.0, cells[4]);
    return (1);
}

FT_TEST(test_graphics_render3d_depth_preflight_and_retry)
{
    double cell = 7.0;
    ft_render_triangle faces[] = {
        {{{-2, -2, -2}, {2, -2, -2}, {0, 2, -2}}, 0xff000000U},
        {{{-2, -2, -1}, {2, -2, -1}, {0, 2, -1}}, 0xff000000U}
    };
    faces[1].vertices[2].x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT(render3d_depth({}, {1, 1}, {&cell, 1U}, faces, 2U) != FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(7.0, cell);
    faces[1].vertices[2].x = 0.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_depth({}, {1, 1}, {&cell, 1U}, faces, 2U));
    FT_ASSERT_DOUBLE_EQ(1.0, cell);
    return (1);
}

FT_TEST(test_graphics_render3d_depth_null)
{
    double cell = 7.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render3d_depth({}, {1, 1}, {}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, cell);
    return (1);
}

FT_TEST(test_graphics_render3d_depth_width)
{
    double cell = 7.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render3d_depth({}, {0, 1}, {&cell, 1U}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, cell);
    return (1);
}

FT_TEST(test_graphics_render3d_depth_short)
{
    double cell = 7.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render3d_depth({}, {1, 2}, {&cell, 1U}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, cell);
    return (1);
}

FT_TEST(test_graphics_render3d_depth_count)
{
    double cell = 7.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render3d_depth({}, {1, 1}, {&cell, SIZE_MAX}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, cell);
    return (1);
}

FT_TEST(test_graphics_render3d_depth_limit)
{
    double cell = 7.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render3d_depth({}, {4194304, 1}, {&cell, 1U}, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(7.0, cell);
    return (1);
}

FT_TEST(test_graphics_render3d_depth_missing_faces)
{
    double cell = 7.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render3d_depth({}, {1, 1}, {&cell, 1U}, nullptr, 1U));
    FT_ASSERT_DOUBLE_EQ(7.0, cell);
    return (1);
}

FT_TEST(test_graphics_render3d_depth_face_overflow)
{
    double cell = 7.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render3d_depth({}, {1, 1}, {&cell, 1U}, nullptr, SIZE_MAX));
    FT_ASSERT_DOUBLE_EQ(7.0, cell);
    return (1);
}

FT_TEST(test_graphics_render3d_depth_alias)
{
    ft_render_triangle face = {{{0, 0, -2}, {1, 0, -2}, {0, 1, -2}}, 0xff000000U};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render3d_depth({}, {1, 1},
        {&face.vertices[0].z, 1U}, &face, 1U));
    FT_ASSERT_DOUBLE_EQ(-2.0, face.vertices[0].z);
    return (1);
}

FT_TEST(test_graphics_shadow_project_bias_and_filter)
{
    double depth[] = {1, 0, 2};
    double surface[] = {2, 2, 2};
    ft_shadow_view light = {{}, {3, 1}, {depth, 3U}};
    ft_shadow_view scene = {{}, {3, 1}, {surface, 3U}};
    uint32_t mask[4] = {0, 0, 0, 42U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_project(light, scene, 0.0, 1U, mask, 4U));
    FT_ASSERT_EQ(0xff808080U, mask[0]);
    FT_ASSERT_EQ(0xffaaaaaaU, mask[1]);
    FT_ASSERT_EQ(0xffffffffU, mask[2]);
    FT_ASSERT_EQ(42U, mask[3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_project(light, scene, 1.0, UINT32_MAX, mask, 3U));
    FT_ASSERT_EQ(0xffffffffU, mask[0]);
    FT_ASSERT_EQ(0xffffffffU, mask[1]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_camera_translation)
{
    double depth[] = {1, 0};
    double surface[] = {2, 2, 0};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {3, 1}, {surface, 3U}};
    uint32_t mask[3] = {};
    light.camera.projection = FT_CAMERA_ORTHOGRAPHIC;
    scene.camera.projection = FT_CAMERA_ORTHOGRAPHIC;
    light.camera.pose.position_x = 1.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_project(light, scene, 0.0, 0U, mask, 3U));
    FT_ASSERT_EQ(0xffffffffU, mask[0]);
    FT_ASSERT_EQ(0xff000000U, mask[1]);
    FT_ASSERT_EQ(0xffffffffU, mask[2]);
    light.camera.far_plane = 1.5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_project(light, scene, 0.0, 0U, mask, 3U));
    FT_ASSERT_EQ(0xffffffffU, mask[1]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_missing_light)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    light.depth.values = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_project(light, scene, bias, 0U,
        mask, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_missing_scene)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    scene.depth.values = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_project(light, scene, bias, 0U,
        mask, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_short_light)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    light.depth.count = 1U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_project(light, scene, bias, 0U,
        mask, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_short_scene)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    scene.depth.count = 1U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_project(light, scene, bias, 0U,
        mask, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_bad_light)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    light.camera.near_plane = -1.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_project(light, scene, bias, 0U,
        mask, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_bad_scene)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    scene.camera.vertical_fov = 0.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_project(light, scene, bias, 0U,
        mask, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_bad_size)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    scene.size.height = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_project(light, scene, bias, 0U,
        mask, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_bad_occluder)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    depth[1] = -1.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_project(light, scene, bias, 0U,
        mask, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_nan_receiver)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    surface[1] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_project(light, scene, bias, 0U,
        mask, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_far_receiver)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    surface[1] = 1001.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_project(light, scene, bias, 0U,
        mask, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_near_receiver)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    surface[1] = 0.01;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_project(light, scene, bias, 0U,
        mask, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_infinite_bias)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    bias = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_project(light, scene, bias, 0U,
        mask, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_negative_bias)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    bias = -0.5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_project(light, scene, bias, 0U,
        mask, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_short_output)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_project(light, scene, bias, 0U,
        mask, 1U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_overflow)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_project(light, scene, bias, 0U,
        mask, SIZE_MAX));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_missing_output)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_project(light, scene, bias, 0U,
        nullptr, 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}

FT_TEST(test_graphics_shadow_project_overlap)
{
    double depth[] = {1, 1};
    double surface[] = {2, 2};
    ft_shadow_view light = {{}, {2, 1}, {depth, 2U}};
    ft_shadow_view scene = {{}, {2, 1}, {surface, 2U}};
    uint32_t mask[] = {42U, 43U};
    double bias = 0.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_project(light, scene, bias, 0U,
        reinterpret_cast<uint32_t *>(surface), 2U));
    FT_ASSERT_EQ(42U, mask[0]);
    FT_ASSERT_EQ(43U, mask[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, surface[0]);
    return (1);
}
