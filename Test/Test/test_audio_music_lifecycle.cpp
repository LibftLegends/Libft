#include "test_audio_music_fixture.hpp"

FT_TEST(test_audio_music_play_fresh_aborts)
{
    ft_music_stream stream;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.play();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_play_destroyed_aborts)
{
    ft_music_stream stream;

    music_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.play();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_pause_fresh_aborts)
{
    ft_music_stream stream;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.pause();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_pause_destroyed_aborts)
{
    ft_music_stream stream;

    music_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.pause();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_stop_fresh_aborts)
{
    ft_music_stream stream;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.stop();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_stop_destroyed_aborts)
{
    ft_music_stream stream;

    music_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.stop();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_seek_fresh_aborts)
{
    ft_music_stream stream;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.seek(0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_seek_destroyed_aborts)
{
    ft_music_stream stream;

    music_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.seek(0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_set_loop_fresh_aborts)
{
    ft_music_stream stream;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.set_loop(0U, 1U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_set_loop_destroyed_aborts)
{
    ft_music_stream stream;

    music_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.set_loop(0U, 1U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_clear_loop_fresh_aborts)
{
    ft_music_stream stream;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.clear_loop();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_clear_loop_destroyed_aborts)
{
    ft_music_stream stream;

    music_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.clear_loop();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_set_gain_fresh_aborts)
{
    ft_music_stream stream;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.set_gain(500U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_set_gain_destroyed_aborts)
{
    ft_music_stream stream;

    music_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.set_gain(500U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_position_fresh_aborts)
{
    ft_music_stream stream;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.position();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_position_destroyed_aborts)
{
    ft_music_stream stream;

    music_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.position();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_is_playing_fresh_aborts)
{
    ft_music_stream stream;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.is_playing();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_is_playing_destroyed_aborts)
{
    ft_music_stream stream;

    music_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.is_playing();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_mix_fresh_aborts)
{
    ft_music_stream stream;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.mix(nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_mix_destroyed_aborts)
{
    ft_music_stream stream;

    music_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.mix(nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_double_initialize_aborts)
{
    music_probe probe;
    ft_music_stream stream;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.initialize(track(probe));
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_move_from_fresh_aborts)
{
    music_probe probe;
    ft_music_stream stream;
    ft_music_stream other;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)stream.move(other);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_music_reject_null_reader)
{
    music_probe probe;
    ft_music_stream stream;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream.initialize({nullptr, nullptr, 100U}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    return (1);
}

FT_TEST(test_audio_music_reject_empty_source)
{
    music_probe probe;
    ft_music_stream stream;

    probe.length = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream.initialize(track(probe)));
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

FT_TEST(test_audio_music_reject_zero_capacity)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream.initialize(track(probe), 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 2U));
    FT_ASSERT_EQ(100, block[0]);
    FT_ASSERT_EQ(-100, block[1]);
    return (1);
}

FT_TEST(test_audio_music_reject_unrepresentable_capacity)
{
    music_probe probe;
    ft_music_stream stream;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, stream.initialize(track(probe), SIZE_MAX));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, stream.initialize(track(probe), PTRDIFF_MAX / 4U + 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 1U));
    return (1);
}

FT_TEST(test_audio_music_destroy_fresh_and_repeat)
{
    music_probe probe;
    ft_music_stream stream;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    return (1);
}

FT_TEST(test_audio_music_reinitialize_restores_defaults)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_gain(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(0U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(0U, stream.position());
    FT_ASSERT_EQ(FT_FALSE, stream.is_playing());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 8U));
    FT_ASSERT_EQ(100, block[0]);
    FT_ASSERT_EQ(-100, block[1]);
    FT_ASSERT_EQ(200, block[2]);
    FT_ASSERT_EQ(-200, block[3]);
    FT_ASSERT_EQ(300, block[4]);
    FT_ASSERT_EQ(-300, block[5]);
    FT_ASSERT_EQ(400, block[6]);
    FT_ASSERT_EQ(-400, block[7]);
    FT_ASSERT_EQ(FT_FALSE, stream.is_playing());
    return (1);
}

FT_TEST(test_audio_music_self_move_keeps_all_controls)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_gain(500U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(1U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.move(stream));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 6U));
    FT_ASSERT_EQ(150, block[0]);
    FT_ASSERT_EQ(-150, block[1]);
    FT_ASSERT_EQ(100, block[2]);
    FT_ASSERT_EQ(-100, block[3]);
    FT_ASSERT_EQ(150, block[4]);
    FT_ASSERT_EQ(-150, block[5]);
    FT_ASSERT_EQ(1U, stream.position());
    return (1);
}

FT_TEST(test_audio_music_move_playing_into_live_destination)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    ft_music_stream other;
    music_probe replacement;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(track(replacement), 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.set_gain(500U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.set_loop(1U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.move(other));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, other._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, stream.is_playing());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, stream.mix(block, 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 6U));
    FT_ASSERT_EQ(150, block[0]);
    FT_ASSERT_EQ(-150, block[1]);
    FT_ASSERT_EQ(100, block[2]);
    FT_ASSERT_EQ(-100, block[3]);
    FT_ASSERT_EQ(150, block[4]);
    FT_ASSERT_EQ(-150, block[5]);
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(2U, replacement.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.destroy());
    return (1);
}

FT_TEST(test_audio_music_move_paused_into_fresh_destination)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    ft_music_stream other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.seek(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.pause());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.move(other));
    FT_ASSERT_EQ(3U, stream.position());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 2U));
    FT_ASSERT_EQ(0, block[0]);
    FT_ASSERT_EQ(0, block[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 2U));
    FT_ASSERT_EQ(400, block[0]);
    FT_ASSERT_EQ(-400, block[1]);
    return (1);
}

FT_TEST(test_audio_music_move_destroyed_source_releases_destination)
{
    music_probe probe;
    ft_music_stream stream;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    ft_music_stream other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.move(other));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    FT_ASSERT(stream._buffer == nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(0U, stream.position());
    return (1);
}

FT_TEST(test_audio_music_move_into_destroyed_target)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    ft_music_stream other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.move(other));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 4U));
    FT_ASSERT_EQ(100, block[0]);
    FT_ASSERT_EQ(-100, block[1]);
    FT_ASSERT_EQ(200, block[2]);
    FT_ASSERT_EQ(-200, block[3]);
    return (1);
}
