#include "test_graphics_renderer_helpers.hpp"
#include "../../Modules/Graphics/Animation/animation.hpp"

static constexpr ft_animation_frame FRAMES[] = {
    {{0, 0, 1, 1}, 2U}, {{1, 0, 1, 1}, 3U}, {{2, 0, 1, 1}, 1U}
};
static constexpr ft_animation_clip LOOP = {1U, FRAMES, 3U, FT_TRUE};
static constexpr ft_animation_clip ONCE = {2U, FRAMES, 2U, FT_FALSE};

static constexpr uint32_t PIXELS[] = {0xFFAA0000U, 0xFF00BB00U, 0xFF0000CCU};
static constexpr ft_sprite_view ATLAS = {PIXELS, 3U, {3, 1}, 3U};

FT_TEST(test_graphics_animation_draw_frame_sequence_and_clip_transition)
{
    ft_renderer renderer;
    ft_sprite_animation player;
    ft_render_frame frame = {};
    const uint32_t sequence[] = {0U, 0U, 1U, 1U, 1U, 2U, 0U, 0U, 1U, 1U, 1U, 1U};
    uint32_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(LOOP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.queue(ONCE));
    while (index < 12U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, player.draw(renderer, ATLAS, {1, 0, 3, 2}));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
        FT_ASSERT_EQ(PIXELS[sequence[index]], frame.pixels[1]);
        FT_ASSERT_EQ(PIXELS[sequence[index]], frame.pixels[7]);
        FT_ASSERT_EQ(0U, frame.pixels[0]);
        FT_ASSERT_EQ(0U, frame.pixels[11]);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(1U));
        ++index;
    }
    FT_ASSERT(player.state().finished);
    return (1);
}

FT_TEST(test_graphics_animation_draw_bad_atlas_or_destination_preserves_pixels_and_time)
{
    ft_renderer renderer;
    ft_sprite_animation player;
    ft_render_frame frame = {};
    const ft_sprite_view small = {PIXELS, 1U, {1, 1}, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(LOOP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.seek(5U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, player.draw(renderer, ATLAS, {0, 0, 1, 1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xFF333333U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, player.draw(renderer, small, {0, 0, 4, 3}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, player.draw(renderer, {}, {0, 0, 4, 3}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, player.draw(renderer, ATLAS, {0, 0, -1, 1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.draw(renderer, ATLAS, {-1, -1, 2, 2}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(PIXELS[2], frame.pixels[0]);
    ft_size_t index = 1U;

    while (index < 12U)
    {
        FT_ASSERT_EQ(0xFF333333U, frame.pixels[index]);
        ++index;
    }
    FT_ASSERT_EQ(5U, player.state().tick);
    return (1);
}

FT_TEST(test_graphics_animation_draw_paused_batch_matches_single_draw)
{
    ft_sprite_animation player;
    ft_renderer renderer;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(ONCE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    const ft_sprite_instance command = {player.state().source, {2, 0, 2, 3}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.draw(renderer, ATLAS, {0, 0, 2, 3}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_batch(renderer, ATLAS, &command, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    ft_size_t index = 0U;

    while (index < 12U)
    {
        FT_ASSERT_EQ(PIXELS[1], frame.pixels[index]);
        ++index;
    }
    FT_ASSERT_EQ(2U, player.state().tick);
    return (1);
}

FT_TEST(test_graphics_animation_draw_delegates_renderer_lifecycle)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(
        [](ft_renderer &renderer)
        {
            ft_sprite_animation player;

            if (player.initialize(LOOP) == FT_ERR_SUCCESS)
                (void)player.draw(renderer, ATLAS, {0, 0, 1, 1});
            return ;
        }));
    return (1);
}
