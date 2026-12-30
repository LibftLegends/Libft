#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Audio/Effects/effects.hpp"

FT_TEST(test_audio_effects_delay_frames_fresh_aborts)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)delay.delay_frames();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_effects_delay_frames_destroyed_aborts)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)delay.delay_frames();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_effects_delay_set_mix_fresh_aborts)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)delay.set_mix({});
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_effects_delay_set_mix_destroyed_aborts)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)delay.set_mix({});
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_effects_delay_clear_fresh_aborts)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)delay.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_effects_delay_clear_destroyed_aborts)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)delay.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_effects_delay_process_fresh_aborts)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)delay.process(nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_effects_delay_process_destroyed_aborts)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)delay.process(nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_effects_delay_initialize_live_aborts)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(3U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)delay.initialize(0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_effects_delay_move_fresh_source_aborts)
{
    ft_audio_delay delay;
    ft_audio_delay source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(2U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)delay.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_effects_delay_destroy_fresh_then_reinitialize)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(3U));
    FT_ASSERT_EQ(3U, delay.delay_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(2U));
    FT_ASSERT_EQ(2U, delay.delay_frames());
    return (1);
}

FT_TEST(test_audio_effects_delay_failed_initialize_retry)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, delay.initialize(0U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, delay._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U));
    FT_ASSERT_EQ(1U, delay.delay_frames());
    return (1);
}

FT_TEST(test_audio_effects_delay_reject_count_overflow)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, delay.initialize(SIZE_MAX));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, delay.initialize(PTRDIFF_MAX / 4U + 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(3U));
    FT_ASSERT_EQ(3U, delay.delay_frames());
    return (1);
}

FT_TEST(test_audio_effects_delay_reject_dry_gain)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, delay.initialize(1U, {1001U, 0U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {1000U, 0U, 0U}));
    return (1);
}

FT_TEST(test_audio_effects_delay_reject_wet_gain)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, delay.initialize(1U, {0U, UINT32_MAX, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 1000U, 0U}));
    return (1);
}

FT_TEST(test_audio_effects_delay_reject_nondecaying_feedback)
{
    ft_audio_delay delay;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, delay.initialize(1U, {0U, 0U, 1000U}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, delay.initialize(1U, {0U, 0U, UINT32_MAX}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 0U, 999U}));
    return (1);
}

FT_TEST(test_audio_effects_delay_reject_live_mix_changes_atomically)
{
    ft_audio_delay delay;
    int16_t block[6] = {100, -100, 0, 0, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 500U, 500U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, delay.set_mix({1001U, 0U, 0U}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, delay.set_mix({0U, 1001U, 0U}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, delay.set_mix({0U, 0U, 1000U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block + 2, 4U));
    FT_ASSERT_EQ(50, block[2]);
    FT_ASSERT_EQ(-50, block[3]);
    FT_ASSERT_EQ(25, block[4]);
    FT_ASSERT_EQ(-25, block[5]);
    return (1);
}

FT_TEST(test_audio_effects_delay_live_mix_changes_keep_history)
{
    ft_audio_delay delay;
    int16_t block[6] = {100, -100, 0, 0, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 0U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 2U));
    FT_ASSERT_EQ(0, block[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.set_mix({1000U, 1000U, 500U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block + 2, 4U));
    FT_ASSERT_EQ(100, block[2]);
    FT_ASSERT_EQ(-100, block[3]);
    FT_ASSERT_EQ(50, block[4]);
    FT_ASSERT_EQ(-50, block[5]);
    return (1);
}

FT_TEST(test_audio_effects_delay_clear_removes_history_and_preserves_settings)
{
    ft_audio_delay delay;
    int16_t block[6] = {100, -100, 0, 0, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 1000U, 500U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.clear());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.clear());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block + 2, 2U));
    FT_ASSERT_EQ(0, block[2]);
    FT_ASSERT_EQ(0, block[3]);
    block[0] = 50;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 6U));
    FT_ASSERT_EQ(0, block[0]);
    FT_ASSERT_EQ(50, block[2]);
    FT_ASSERT_EQ(25, block[4]);
    return (1);
}

FT_TEST(test_audio_effects_delay_zero_length_noop)
{
    ft_audio_delay delay;
    int16_t block[6] = {100, -100, 0, 0, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block + 2, 2U));
    FT_ASSERT_EQ(50, block[2]);
    FT_ASSERT_EQ(-50, block[3]);
    return (1);
}

FT_TEST(test_audio_effects_delay_reject_bad_input_without_consuming_history)
{
    ft_audio_delay delay;
    int16_t block[6] = {100, -100, 0, 0, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, delay.process(nullptr, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, delay.process(block, 3U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, delay.process(block, SIZE_MAX - 1U));
    FT_ASSERT_EQ(100, block[0]);
    FT_ASSERT_EQ(-100, block[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block + 2, 2U));
    FT_ASSERT_EQ(50, block[2]);
    FT_ASSERT_EQ(-50, block[3]);
    return (1);
}

FT_TEST(test_audio_effects_delay_subspan_bounds)
{
    ft_audio_delay delay;
    int16_t block[6] = {100, -100, 0, 0, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 1000U, 0U}));
    block[2] = 70;
    block[5] = 90;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block + 2, 2U));
    FT_ASSERT_EQ(100, block[0]);
    FT_ASSERT_EQ(-100, block[1]);
    FT_ASSERT_EQ(0, block[2]);
    FT_ASSERT_EQ(90, block[5]);
    return (1);
}

FT_TEST(test_audio_effects_delay_block_boundary_keeps_timing)
{
    ft_audio_delay delay;
    int16_t block[6] = {100, -100, 0, 0, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(2U, {0U, 1000U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block + 2, 2U));
    FT_ASSERT_EQ(0, block[2]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block + 4, 2U));
    FT_ASSERT_EQ(100, block[4]);
    FT_ASSERT_EQ(-100, block[5]);
    return (1);
}

FT_TEST(test_audio_effects_delay_self_move_keeps_echo)
{
    ft_audio_delay delay;
    int16_t block[6] = {100, -100, 0, 0, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.move(delay));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block + 2, 2U));
    FT_ASSERT_EQ(50, block[2]);
    FT_ASSERT_EQ(-50, block[3]);
    return (1);
}

FT_TEST(test_audio_effects_delay_move_replaces_live_target_and_cursor)
{
    ft_audio_delay delay;
    int16_t block[6] = {100, -100, 0, 0, 0, 0};

    ft_audio_delay other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(2U, {0U, 1000U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.process(block, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.move(other));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, other._initialised_state);
    FT_ASSERT_EQ(2U, delay.delay_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block + 2, 4U));
    FT_ASSERT_EQ(0, block[2]);
    FT_ASSERT_EQ(100, block[4]);
    FT_ASSERT_EQ(-100, block[5]);
    return (1);
}

FT_TEST(test_audio_effects_delay_move_to_fresh_keeps_history)
{
    ft_audio_delay delay;
    int16_t block[6] = {100, -100, 0, 0, 0, 0};

    ft_audio_delay other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.process(block, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.move(other));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block + 2, 2U));
    FT_ASSERT_EQ(50, block[2]);
    return (1);
}

FT_TEST(test_audio_effects_delay_move_destroyed_source_releases_target)
{
    ft_audio_delay delay;

    ft_audio_delay other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.move(other));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, delay._initialised_state);
    FT_ASSERT(delay._history == nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(2U));
    return (1);
}

FT_TEST(test_audio_effects_delay_reinitialize_starts_silent)
{
    ft_audio_delay delay;
    int16_t block[6] = {100, -100, 0, 0, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 1000U, 999U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U));
    block[2] = 80;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block + 2, 4U));
    FT_ASSERT_EQ(80, block[2]);
    FT_ASSERT_EQ(0, block[3]);
    FT_ASSERT_EQ(40, block[4]);
    return (1);
}
