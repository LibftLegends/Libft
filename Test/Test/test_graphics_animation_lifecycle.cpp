#include "test_graphics_renderer_helpers.hpp"
#include "../../Modules/Graphics/Animation/animation.hpp"

static constexpr ft_animation_frame FRAMES[] = {
    {{0, 0, 1, 1}, 2U}, {{1, 0, 1, 1}, 3U}, {{2, 0, 1, 1}, 1U}
};
static constexpr ft_animation_clip LOOP = {1U, FRAMES, 3U, FT_TRUE};
static constexpr ft_animation_clip ONCE = {2U, FRAMES, 2U, FT_FALSE};

FT_TEST(test_graphics_animation_lifecycle_invalid_clip_metadata_retry)
{
    ft_sprite_animation player;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, player._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, player._initialised_state);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, player.initialize({0U, FRAMES, 1U, FT_TRUE}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, player._initialised_state);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, player.initialize({1U, nullptr, 1U, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, player.initialize({1U, FRAMES, 0U, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, player.initialize({1U, FRAMES, 1U, 2U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(LOOP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, player._initialised_state);
    FT_ASSERT(player._clip.frames == nullptr && player._next.frames == nullptr);
    return (1);
}

FT_TEST(test_graphics_animation_lifecycle_rejects_bad_frame_geometry)
{
    ft_sprite_animation player;
    ft_animation_frame frame = {{0, 0, 0, 1}, 1U};
    const ft_animation_clip clip = {1U, &frame, 1U, FT_FALSE};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, player.initialize(clip));
    frame.source = {0, 0, 1, -1};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, player.initialize(clip));
    frame.source = {-1, 0, 1, 1};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, player.initialize(clip));
    frame.source = {0, INT32_MIN, 1, 1};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, player.initialize(clip));
    frame.source = {INT32_MAX, 0, 1, 1};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, player.initialize(clip));
    frame.source = {0, 1, 1, INT32_MAX};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, player.initialize(clip));
    frame.source = {INT32_MAX - 1, 0, 1, INT32_MAX};
    frame.ticks = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, player.initialize(clip));
    frame.ticks = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(clip));
    return (1);
}

FT_TEST(test_graphics_animation_lifecycle_move_live_transfers_paused_transition)
{
    ft_sprite_animation first;
    ft_sprite_animation second;
    ft_sprite_animation third;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(LOOP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.advance(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.queue(ONCE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.move(first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(ONCE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.move(first));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, first._initialised_state);
    FT_ASSERT(first._clip.frames == nullptr && first._next.frames == nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, third.move(second));
    FT_ASSERT_EQ(4U, third.state().tick);
    FT_ASSERT_EQ(1U, third.state().frame);
    FT_ASSERT_EQ(ONCE.id, third.state().next_id);
    FT_ASSERT(third.state().paused);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, third.set_paused(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, third.advance(3U));
    FT_ASSERT_EQ(ONCE.id, third.state().clip_id);
    FT_ASSERT_EQ(1U, third.state().tick);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(LOOP));
    FT_ASSERT_EQ(0U, first.state().tick);
    FT_ASSERT_EQ(0U, first.state().next_id);
    return (1);
}

FT_TEST(test_graphics_animation_lifecycle_move_destroyed_and_finished)
{
    ft_sprite_animation source;
    ft_sprite_animation destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(ONCE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.advance(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT(destination.state().finished);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(LOOP));
    FT_ASSERT(!destination.state().finished);
    return (1);
}

FT_TEST(test_graphics_animation_lifecycle_no_allocations_during_transitions)
{
    ft_sprite_animation player;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const ft_bool worked = player.initialize(LOOP) == FT_ERR_SUCCESS
        && player.queue(ONCE) == FT_ERR_SUCCESS
        && player.advance(UINT64_MAX) == FT_ERR_SUCCESS && player.state().finished
        && player.play(LOOP) == FT_ERR_SUCCESS && player.seek(2U) == FT_ERR_SUCCESS
        && player.destroy() == FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT(worked);
    return (1);
}

FT_TEST(test_graphics_animation_play_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            (void)player.play(ONCE);
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_queue_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            (void)player.queue(ONCE);
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_cancel_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            (void)player.cancel_transition();
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_pause_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            (void)player.set_paused(FT_TRUE);
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_seek_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            (void)player.seek(1U);
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_advance_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            (void)player.advance(0U);
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_state_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            (void)player.state();
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_draw_fresh_aborts)
{
    static thread_local ft_renderer *active;
    ft_renderer renderer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    active = &renderer;
    const int32_t aborted = test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            (void)player.draw(*active, {}, {});
            return ;
        });
    active = nullptr;
    FT_ASSERT_EQ(1, aborted);
    return (1);
}

FT_TEST(test_graphics_animation_move_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            (void)player.move(player);
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_play_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            if (player.initialize(LOOP) != FT_ERR_SUCCESS)
                return ;
            if (player.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)player.play(ONCE);
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_queue_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            if (player.initialize(LOOP) != FT_ERR_SUCCESS)
                return ;
            if (player.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)player.queue(ONCE);
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_cancel_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            if (player.initialize(LOOP) != FT_ERR_SUCCESS)
                return ;
            if (player.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)player.cancel_transition();
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_pause_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            if (player.initialize(LOOP) != FT_ERR_SUCCESS)
                return ;
            if (player.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)player.set_paused(FT_TRUE);
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_seek_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            if (player.initialize(LOOP) != FT_ERR_SUCCESS)
                return ;
            if (player.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)player.seek(1U);
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_advance_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            if (player.initialize(LOOP) != FT_ERR_SUCCESS)
                return ;
            if (player.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)player.advance(0U);
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_state_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            if (player.initialize(LOOP) != FT_ERR_SUCCESS)
                return ;
            if (player.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)player.state();
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_draw_destroyed_aborts)
{
    static thread_local ft_renderer *active;
    ft_renderer renderer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    active = &renderer;
    const int32_t aborted = test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            if (player.initialize(LOOP) != FT_ERR_SUCCESS)
                return ;
            if (player.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)player.draw(*active, {}, {});
            return ;
        });
    active = nullptr;
    FT_ASSERT_EQ(1, aborted);
    return (1);
}

FT_TEST(test_graphics_animation_initialize_live_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            if (player.initialize(LOOP) != FT_ERR_SUCCESS)
                return ;
            (void)player.initialize(ONCE);
            return ;
        }));
    return (1);
}

FT_TEST(test_graphics_animation_state_moved_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_sprite_animation>(
        [](ft_sprite_animation &player)
        {
            if (player.initialize(LOOP) != FT_ERR_SUCCESS)
                return ;
            ft_sprite_animation destination;

            if (destination.move(player) != FT_ERR_SUCCESS)
                return ;
            (void)player.state();
            return ;
        }));
    return (1);
}
