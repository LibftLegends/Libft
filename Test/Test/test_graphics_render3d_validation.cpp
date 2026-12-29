#include "test_graphics_renderer_helpers.hpp"
#include "../../Modules/Graphics/Render3D/render3d.hpp"
#include <limits>

static constexpr ft_render_triangle COVER = {
    {{-8.0, -8.0, -2.0}, {8.0, -8.0, -2.0}, {0.0, 8.0, -2.0}}, 0xFF112233U};

FT_TEST(test_graphics_render3d_validation_depth_storage_and_frame_state)
{
    ft_renderer renderer;
    double values[12] = {};
    const ft_depth_buffer depth = {values, 12U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, render3d_clear(renderer, depth));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, render3d_batch(renderer, {}, depth, &COVER, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    values[0] = 3.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render3d_clear(renderer, {}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render3d_clear(renderer, {values, 11U}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render3d_clear(renderer, {values, UINT64_MAX}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render3d_batch(renderer, {}, {values, 11U}, &COVER, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render3d_batch(renderer, {}, depth, nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render3d_batch(renderer, {}, depth, &COVER, UINT64_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_batch(renderer, {}, depth, nullptr, 0U));
    FT_ASSERT_DOUBLE_EQ(3.0, values[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_clear(renderer, depth));
    FT_ASSERT_DOUBLE_EQ(0.0, values[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.cancel());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, render3d_clear(renderer, depth));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize({{4194304, 1}, {1, 1}, {1, 1}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render3d_clear(renderer, depth));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.cancel());
    return (1);
}

FT_TEST(test_graphics_render3d_validation_preflight_preserves_color_and_depth)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    ft_camera camera;
    ft_render_triangle commands[] = {COVER, COVER};
    double values[12] = {};
    const ft_depth_buffer depth = {values, 12U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(42U));
    commands[1].color = 0x80000000U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render3d_batch(renderer, camera, depth, commands, 2U));
    commands[1] = COVER;
    commands[1].vertices[2].x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render3d_batch(renderer, camera, depth, commands, 2U));
    commands[1] = COVER;
    commands[1].vertices[1].z = -std::numeric_limits<double>::max();
    commands[1].vertices[0].z = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render3d_batch(renderer, camera, depth, commands, 2U));
    camera.near_plane = camera.far_plane;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render3d_batch(renderer, camera, depth, commands, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    uint32_t index = 0U;

    while (index < 12U)
    {
        FT_ASSERT_EQ(42U, frame.pixels[index]);
        FT_ASSERT_DOUBLE_EQ(0.0, values[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_graphics_render3d_validation_clipped_degenerate_and_depth_ties)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    ft_camera camera;
    ft_render_triangle commands[] = {COVER, COVER, COVER, COVER};
    double values[12] = {};
    const ft_depth_buffer depth = {values, 12U};

    camera.near_plane = 2.0;
    camera.far_plane = 5.0;
    commands[0].color = 0xFF000001U;
    commands[1].color = 0xFF000002U;
    commands[2].color = 0xFF000003U;
    commands[3].color = 0xFF000004U;
    commands[0].vertices[2] = commands[0].vertices[0];
    uint32_t vertex = 0U;

    while (vertex < 3U)
    {
        commands[1].vertices[vertex].z = 1.0;
        commands[2].vertices[vertex].z = -6.0;
        commands[3].vertices[vertex].x += 30.0;
        ++vertex;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(27U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_batch(renderer, camera, depth, commands, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    uint32_t index = 0U;

    while (index < 12U)
    {
        FT_ASSERT_EQ(27U, frame.pixels[index]);
        FT_ASSERT_DOUBLE_EQ(0.0, values[index]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(27U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_batch(renderer, camera, depth, &COVER, 1U));
    ft_render_triangle tie = COVER;

    tie.color = 0xFFFFFFFFU;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_batch(renderer, camera, depth, &tie, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    index = 0U;
    while (index < 12U)
    {
        FT_ASSERT_EQ(COVER.color, frame.pixels[index]);
        FT_ASSERT_DOUBLE_EQ(2.0, values[index]);
        ++index;
    }
    return (1);
}
