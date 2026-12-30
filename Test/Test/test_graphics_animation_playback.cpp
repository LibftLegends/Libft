#include "test_graphics_renderer_helpers.hpp"
#include "../../Modules/Graphics/Animation/animation.hpp"

static constexpr ft_animation_frame FRAMES[] = {
    {{0, 0, 1, 1}, 2U}, {{1, 0, 1, 1}, 3U}, {{2, 0, 1, 1}, 1U}
};
static constexpr ft_animation_clip LOOP = {1U, FRAMES, 3U, FT_TRUE};
static constexpr ft_animation_clip ONCE = {2U, FRAMES, 2U, FT_FALSE};

FT_TEST(test_graphics_animation_playback_frame_boundaries)
{
    ft_sprite_animation player;
    const uint32_t expected[] = {0, 0, 1, 1, 1, 2};
    uint64_t tick = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(LOOP));
    while (tick < 24U)
    {
        const ft_animation_state state = player.state();

        FT_ASSERT_EQ(1U, state.clip_id);
        FT_ASSERT_EQ(6U, state.duration);
        FT_ASSERT_EQ(tick % 6U, state.tick);
        FT_ASSERT_EQ(expected[tick % 6U], state.frame);
        FT_ASSERT_EQ(FRAMES[state.frame].source.x, state.source.x);
        FT_ASSERT(!state.paused && !state.finished);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(1U));
        ++tick;
    }
    return (1);
}

FT_TEST(test_graphics_animation_playback_one_shot_holds_and_rewinds)
{
    ft_sprite_animation player;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(ONCE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(4U));
    FT_ASSERT(!player.state().finished);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(1U));
    FT_ASSERT(player.state().finished);
    FT_ASSERT_EQ(1U, player.state().frame);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(UINT64_MAX));
    FT_ASSERT_EQ(5U, player.state().tick);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, player.queue(LOOP));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, player.seek(5U));
    FT_ASSERT(player.state().finished);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.seek(1U));
    FT_ASSERT(!player.state().finished);
    FT_ASSERT_EQ(0U, player.state().frame);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.play(ONCE));
    FT_ASSERT_EQ(0U, player.state().tick);
    return (1);
}

FT_TEST(test_graphics_animation_playback_paused_seek_keeps_queue)
{
    ft_sprite_animation player;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(LOOP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.queue(ONCE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.seek(5U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, player.set_paused(2U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, player.seek(UINT64_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(UINT64_MAX));
    FT_ASSERT_EQ(2U, player.state().frame);
    FT_ASSERT_EQ(5U, player.state().tick);
    FT_ASSERT_EQ(2U, player.state().next_id);
    FT_ASSERT(player.state().paused);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.set_paused(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(0U));
    FT_ASSERT_EQ(1U, player.state().clip_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(1U));
    FT_ASSERT_EQ(2U, player.state().clip_id);
    FT_ASSERT_EQ(0U, player.state().tick);
    FT_ASSERT_EQ(0U, player.state().next_id);
    return (1);
}

FT_TEST(test_graphics_animation_playback_queued_transition_carries_remainder)
{
    ft_sprite_animation player;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(ONCE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.queue(LOOP));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, player.queue(ONCE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(UINT64_MAX));
    FT_ASSERT_EQ(LOOP.id, player.state().clip_id);
    FT_ASSERT_EQ((UINT64_MAX - 3U) % 6U, player.state().tick);
    FT_ASSERT_EQ(0U, player.state().next_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.queue(ONCE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(UINT64_MAX));
    FT_ASSERT_EQ(ONCE.id, player.state().clip_id);
    FT_ASSERT(player.state().finished);
    FT_ASSERT_EQ(1U, player.state().frame);
    return (1);
}

FT_TEST(test_graphics_animation_playback_cancel_and_immediate_restart)
{
    ft_sprite_animation player;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(LOOP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.queue(ONCE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.cancel_transition());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.cancel_transition());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(10U));
    FT_ASSERT_EQ(4U, player.state().tick);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.queue(ONCE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.play(LOOP));
    FT_ASSERT_EQ(0U, player.state().tick);
    FT_ASSERT_EQ(0U, player.state().next_id);
    FT_ASSERT(!player.state().paused);
    return (1);
}

FT_TEST(test_graphics_animation_playback_invalid_play_and_queue_preserve_state)
{
    ft_sprite_animation player;
    const ft_animation_frame malformed[] = {{{0, 0, 1, 1}, 2U}, {{0, 1, 1, 1}, 0U}};
    const ft_animation_clip bad = {3U, malformed, 2U, FT_TRUE};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(LOOP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(3U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, player.queue(bad));
    FT_ASSERT_EQ(0U, player.state().next_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.queue(ONCE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, player.play(bad));
    FT_ASSERT_EQ(LOOP.id, player.state().clip_id);
    FT_ASSERT_EQ(ONCE.id, player.state().next_id);
    FT_ASSERT_EQ(3U, player.state().tick);
    FT_ASSERT_EQ(1U, player.state().frame);
    FT_ASSERT(player.state().paused);
    return (1);
}

FT_TEST(test_graphics_animation_playback_wide_durations_and_maximum_delta)
{
    ft_sprite_animation player;
    const ft_animation_frame frames[] = {
        {{0, 0, 1, 1}, UINT32_MAX}, {{1, 0, 1, 1}, UINT32_MAX}};
    const uint64_t duration = 2ULL * UINT32_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize({UINT64_MAX, frames, 2U, FT_TRUE}));
    FT_ASSERT_EQ(duration, player.state().duration);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(UINT32_MAX));
    FT_ASSERT_EQ(1U, player.state().frame);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(UINT64_MAX));
    FT_ASSERT_EQ((UINT64_MAX - UINT32_MAX) % duration, player.state().tick);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.seek(duration - 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.advance(1U));
    FT_ASSERT_EQ(0U, player.state().frame);
    FT_ASSERT_EQ(0U, player.state().tick);
    return (1);
}

FT_TEST(test_graphics_animation_playback_single_tick_and_shared_frames)
{
    ft_sprite_animation first;
    ft_sprite_animation second;
    const ft_animation_clip single = {8U, FRAMES + 2, 1U, FT_TRUE};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(single));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(single));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.queue(ONCE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.advance(6U));
    FT_ASSERT(first.state().finished);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.advance(UINT64_MAX));
    FT_ASSERT_EQ(0U, second.state().tick);
    FT_ASSERT_EQ(2, second.state().source.x);
    FT_ASSERT(!second.state().finished);
    return (1);
}
