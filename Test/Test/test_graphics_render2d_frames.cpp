#include "test_graphics_renderer_helpers.hpp"
#include "../../Modules/Graphics/Render2D/render2d.hpp"

static constexpr uint32_t COLOR = 0xFFAABBCCU;
static constexpr ft_sprite_view ICON = {&COLOR, 1U, {1, 1}, 1U};
static constexpr ft_render_rect CELL = {0, 0, 1, 1};

static void draw_fresh(ft_renderer &renderer)
{
    (void)render2d_sprite(renderer, ICON, CELL, CELL);
    return ;
}

static void draw_destroyed(ft_renderer &renderer)
{
    if (renderer.initialize(TEST_SURFACE) != FT_ERR_SUCCESS
        || renderer.destroy() != FT_ERR_SUCCESS)
        return ;
    draw_fresh(renderer);
    return ;
}

FT_TEST(test_graphics_render2d_fresh_and_destroyed_abort)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(draw_fresh));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(draw_destroyed));
    return (1);
}

FT_TEST(test_graphics_render2d_requires_open_frame_and_preserves_capture)
{
    ft_renderer renderer;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 3}, {}, {}}));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, render2d_sprite(renderer, ICON, CELL, CELL));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, render2d_sprite(renderer, ICON, CELL, CELL));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(22U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, ICON, CELL, CELL));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(11U, frame.pixels[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.cancel());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, render2d_sprite(renderer, ICON, CELL, CELL));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(1U, frame.number);
    FT_ASSERT_EQ(11U, frame.pixels[0]);
    return (1);
}

FT_TEST(test_graphics_render2d_pending_move_and_capture_as_source)
{
    ft_renderer renderer;
    ft_renderer owner;
    ft_render_frame frame = {};
    uint32_t borrowed = COLOR;
    const ft_sprite_view image = {&borrowed, 1U, {1, 1}, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = render2d_sprite(renderer, image, CELL, CELL);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    borrowed = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(renderer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.capture(frame));
    FT_ASSERT_EQ(COLOR, frame.pixels[0]);
    const ft_sprite_view previous = {frame.pixels, 12U, {4, 3}, 4U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(owner, previous, CELL, {3, 2, 1, 1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.capture(frame));
    FT_ASSERT_EQ(0U, frame.pixels[0]);
    FT_ASSERT_EQ(COLOR, frame.pixels[11]);
    return (1);
}

struct sprite_present_probe
{
    ft_renderer *renderer;
    int32_t draw_status;
    uint32_t candidate;
    int32_t result;
};

static int32_t present_sprite(void *context, const ft_render_frame &frame) noexcept
{
    sprite_present_probe &probe = *static_cast<sprite_present_probe *>(context);

    probe.draw_status = render2d_sprite(*probe.renderer, ICON, CELL, CELL);
    probe.candidate = frame.pixels[0];
    return (probe.result);
}

FT_TEST(test_graphics_render2d_presentation_failure_and_retry)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    sprite_present_probe probe = {&renderer, FT_ERR_SUCCESS, 0U, FT_ERR_SUCCESS};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE, present_sprite, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(77U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    probe.result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, ICON, CELL, CELL));
    FT_ASSERT_EQ(FT_ERR_IO, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.draw_status);
    FT_ASSERT_EQ(COLOR, probe.candidate);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(77U, frame.pixels[0]);
    probe.result = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, ICON, CELL, CELL));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(2U, frame.number);
    FT_ASSERT_EQ(COLOR, frame.pixels[0]);
    return (1);
}
