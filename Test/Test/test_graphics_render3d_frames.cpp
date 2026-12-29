#include "test_graphics_renderer_helpers.hpp"
#include "../../Modules/Graphics/Render3D/render3d.hpp"

static constexpr ft_render_triangle TRIANGLE = {
    {{-8.0, -8.0, -2.0}, {8.0, -8.0, -2.0}, {0.0, 8.0, -2.0}}, 0xFF112233U};

static void clear_fresh_depth(ft_renderer &renderer)
{
    (void)render3d_clear(renderer, {});
    return ;
}

static void draw_destroyed_frame(ft_renderer &renderer)
{
    if (renderer.initialize(TEST_SURFACE) != FT_ERR_SUCCESS
        || renderer.destroy() != FT_ERR_SUCCESS)
        return ;
    (void)render3d_batch(renderer, {}, {}, nullptr, 0U);
    return ;
}

FT_TEST(test_graphics_render3d_frames_lifecycle_guards)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(clear_fresh_depth));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(draw_destroyed_frame));
    return (1);
}

struct depth_present_probe
{
    ft_renderer *renderer;
    ft_depth_buffer depth;
    int32_t clear_status;
    int32_t batch_status;
    int32_t result;
};

static int32_t present_depth(void *context, const ft_render_frame &) noexcept
{
    depth_present_probe &probe = *static_cast<depth_present_probe *>(context);

    probe.clear_status = render3d_clear(*probe.renderer, probe.depth);
    probe.batch_status = render3d_batch(*probe.renderer, {}, probe.depth, &TRIANGLE, 1U);
    return (probe.result);
}

FT_TEST(test_graphics_render3d_frames_failed_present_and_retry)
{
    ft_renderer renderer;
    ft_renderer owner;
    ft_render_frame image = {};
    double values[12] = {};
    const ft_depth_buffer depth = {values, 12U};
    depth_present_probe probe = {&renderer, depth, 0, 0, FT_ERR_SUCCESS};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE, present_depth, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(33U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t cleared = render3d_clear(renderer, depth);
    const int32_t drawn = render3d_batch(renderer, {}, depth, &TRIANGLE, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleared);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, drawn);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(renderer));
    probe.renderer = &owner;
    probe.result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, owner.finish());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.clear_status);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.batch_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.capture(image));
    FT_ASSERT_EQ(1U, image.number);
    FT_ASSERT_EQ(33U, image.pixels[0]);
    FT_ASSERT_DOUBLE_EQ(2.0, values[0]);
    probe.result = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_clear(owner, depth));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_batch(owner, {}, depth, &TRIANGLE, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.capture(image));
    FT_ASSERT_EQ(2U, image.number);
    FT_ASSERT_EQ(TRIANGLE.color, image.pixels[0]);
    return (1);
}

FT_TEST(test_graphics_render3d_frames_clipped_plane_subpixel_depth)
{
    const ft_render_triangle triangles[] = {
        {{{-20.0, -20.0, 4.5}, {20.0, -20.0, -5.5}, {20.0, 20.0, -10.5}}, 0xFFFFFFFFU},
        {{{-20.0, -20.0, 4.5}, {20.0, 20.0, -10.5}, {-20.0, 20.0, -0.5}}, 0xFFFFFFFFU}};
    ft_renderer renderer;
    ft_camera camera;
    double values[12] = {};

    camera.near_plane = 2.4;
    camera.far_plane = 4.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{6, 2}, {6, 2}, {6, 2}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_batch(renderer, camera, {values, 12U}, triangles, 2U));
    FT_ASSERT_DOUBLE_EQ(48.0 / 13.0, values[3]);
    FT_ASSERT_DOUBLE_EQ(48.0 / 19.0, values[8]);
    FT_ASSERT_DOUBLE_EQ(0.0, values[4]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    return (1);
}
