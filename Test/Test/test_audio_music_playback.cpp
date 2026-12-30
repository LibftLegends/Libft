#include "test_audio_music_fixture.hpp"

FT_TEST(test_audio_music_starts_stopped_without_read)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(0U, stream.position());
    FT_ASSERT_EQ(FT_FALSE, stream.is_playing());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 4U));
    FT_ASSERT_EQ(0, block[0]);
    FT_ASSERT_EQ(0, block[1]);
    FT_ASSERT_EQ(0, block[2]);
    FT_ASSERT_EQ(0, block[3]);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

FT_TEST(test_audio_music_one_shot_exact_end)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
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
    FT_ASSERT_EQ(4U, stream.position());
    FT_ASSERT_EQ(FT_FALSE, stream.is_playing());
    FT_ASSERT_EQ(1U, probe.calls);
    return (1);
}

FT_TEST(test_audio_music_partial_final_buffer_preserves_other_audio)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(3U));
    block[0] = 15;
    block[3] = 25;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 6U));
    FT_ASSERT_EQ(415, block[0]);
    FT_ASSERT_EQ(-400, block[1]);
    FT_ASSERT_EQ(0, block[2]);
    FT_ASSERT_EQ(25, block[3]);
    FT_ASSERT_EQ(4U, stream.position());
    FT_ASSERT_EQ(FT_FALSE, stream.is_playing());
    return (1);
}

FT_TEST(test_audio_music_replay_after_end_restarts)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block + 8, 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(0U, stream.position());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 2U));
    FT_ASSERT_EQ(100, block[0]);
    FT_ASSERT_EQ(-100, block[1]);
    FT_ASSERT_EQ(1U, stream.position());
    return (1);
}

FT_TEST(test_audio_music_play_during_playback_keeps_position)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block + 4, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 4U));
    FT_ASSERT_EQ(300, block[0]);
    FT_ASSERT_EQ(-300, block[1]);
    FT_ASSERT_EQ(400, block[2]);
    FT_ASSERT_EQ(-400, block[3]);
    return (1);
}

FT_TEST(test_audio_music_pause_resume)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block + 8, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.pause());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.pause());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 4U));
    FT_ASSERT_EQ(0, block[0]);
    FT_ASSERT_EQ(0, block[1]);
    FT_ASSERT_EQ(0, block[2]);
    FT_ASSERT_EQ(0, block[3]);
    FT_ASSERT_EQ(1U, stream.position());
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 4U));
    FT_ASSERT_EQ(200, block[0]);
    FT_ASSERT_EQ(-200, block[1]);
    FT_ASSERT_EQ(300, block[2]);
    FT_ASSERT_EQ(-300, block[3]);
    FT_ASSERT_EQ(3U, stream.position());
    return (1);
}

FT_TEST(test_audio_music_stop_rewinds_keeps_controls)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_gain(500U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(0U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block + 8, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.stop());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.stop());
    FT_ASSERT_EQ(0U, stream.position());
    FT_ASSERT_EQ(FT_FALSE, stream.is_playing());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 6U));
    FT_ASSERT_EQ(50, block[0]);
    FT_ASSERT_EQ(-50, block[1]);
    FT_ASSERT_EQ(100, block[2]);
    FT_ASSERT_EQ(-100, block[3]);
    FT_ASSERT_EQ(50, block[4]);
    FT_ASSERT_EQ(-50, block[5]);
    return (1);
}

FT_TEST(test_audio_music_seek_when_stopped)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(2U));
    FT_ASSERT_EQ(2U, stream.position());
    FT_ASSERT_EQ(FT_FALSE, stream.is_playing());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 4U));
    FT_ASSERT_EQ(300, block[0]);
    FT_ASSERT_EQ(-300, block[1]);
    FT_ASSERT_EQ(400, block[2]);
    FT_ASSERT_EQ(-400, block[3]);
    return (1);
}

FT_TEST(test_audio_music_seek_end_stops)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(4U));
    FT_ASSERT_EQ(4U, stream.position());
    FT_ASSERT_EQ(FT_FALSE, stream.is_playing());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 2U));
    FT_ASSERT_EQ(0, block[0]);
    FT_ASSERT_EQ(0, block[1]);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

FT_TEST(test_audio_music_invalid_seek_preserves_playback)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(2U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, stream.seek(5U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, stream.seek(UINT64_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 2U));
    FT_ASSERT_EQ(300, block[0]);
    FT_ASSERT_EQ(-300, block[1]);
    FT_ASSERT_EQ(3U, stream.position());
    return (1);
}

FT_TEST(test_audio_music_intro_loop_and_release_to_outro)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(1U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 10U));
    FT_ASSERT_EQ(100, block[0]);
    FT_ASSERT_EQ(-100, block[1]);
    FT_ASSERT_EQ(200, block[2]);
    FT_ASSERT_EQ(-200, block[3]);
    FT_ASSERT_EQ(300, block[4]);
    FT_ASSERT_EQ(-300, block[5]);
    FT_ASSERT_EQ(200, block[6]);
    FT_ASSERT_EQ(-200, block[7]);
    FT_ASSERT_EQ(300, block[8]);
    FT_ASSERT_EQ(-300, block[9]);
    FT_ASSERT_EQ(1U, stream.position());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.clear_loop());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.clear_loop());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block + 10, 6U));
    FT_ASSERT_EQ(200, block[10]);
    FT_ASSERT_EQ(300, block[12]);
    FT_ASSERT_EQ(400, block[14]);
    FT_ASSERT_EQ(4U, stream.position());
    FT_ASSERT_EQ(FT_FALSE, stream.is_playing());
    return (1);
}

FT_TEST(test_audio_music_loop_one_frame_repeated_crossings)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(2U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 16U));
    FT_ASSERT_EQ(300, block[0]);
    FT_ASSERT_EQ(-300, block[1]);
    FT_ASSERT_EQ(300, block[2]);
    FT_ASSERT_EQ(-300, block[3]);
    FT_ASSERT_EQ(300, block[4]);
    FT_ASSERT_EQ(-300, block[5]);
    FT_ASSERT_EQ(300, block[6]);
    FT_ASSERT_EQ(-300, block[7]);
    FT_ASSERT_EQ(300, block[8]);
    FT_ASSERT_EQ(-300, block[9]);
    FT_ASSERT_EQ(300, block[10]);
    FT_ASSERT_EQ(-300, block[11]);
    FT_ASSERT_EQ(300, block[12]);
    FT_ASSERT_EQ(-300, block[13]);
    FT_ASSERT_EQ(300, block[14]);
    FT_ASSERT_EQ(-300, block[15]);
    FT_ASSERT_EQ(2U, stream.position());
    FT_ASSERT_EQ(8U, probe.calls);
    return (1);
}

FT_TEST(test_audio_music_loop_entire_track_at_exact_end)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(0U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 16U));
    FT_ASSERT_EQ(100, block[0]);
    FT_ASSERT_EQ(-100, block[1]);
    FT_ASSERT_EQ(200, block[2]);
    FT_ASSERT_EQ(-200, block[3]);
    FT_ASSERT_EQ(300, block[4]);
    FT_ASSERT_EQ(-300, block[5]);
    FT_ASSERT_EQ(400, block[6]);
    FT_ASSERT_EQ(-400, block[7]);
    FT_ASSERT_EQ(100, block[8]);
    FT_ASSERT_EQ(-100, block[9]);
    FT_ASSERT_EQ(200, block[10]);
    FT_ASSERT_EQ(-200, block[11]);
    FT_ASSERT_EQ(300, block[12]);
    FT_ASSERT_EQ(-300, block[13]);
    FT_ASSERT_EQ(400, block[14]);
    FT_ASSERT_EQ(-400, block[15]);
    FT_ASSERT_EQ(0U, stream.position());
    FT_ASSERT_EQ(FT_TRUE, stream.is_playing());
    FT_ASSERT_EQ(2U, probe.calls);
    return (1);
}

FT_TEST(test_audio_music_seek_to_loop_end_plays_outro)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(1U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 4U));
    FT_ASSERT_EQ(400, block[0]);
    FT_ASSERT_EQ(-400, block[1]);
    FT_ASSERT_EQ(0, block[2]);
    FT_ASSERT_EQ(0, block[3]);
    FT_ASSERT_EQ(4U, stream.position());
    FT_ASSERT_EQ(FT_FALSE, stream.is_playing());
    return (1);
}

FT_TEST(test_audio_music_loop_replacement_preserves_position)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(0U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 4U));
    FT_ASSERT_EQ(200, block[0]);
    FT_ASSERT_EQ(-200, block[1]);
    FT_ASSERT_EQ(200, block[2]);
    FT_ASSERT_EQ(-200, block[3]);
    FT_ASSERT_EQ(1U, stream.position());
    return (1);
}

FT_TEST(test_audio_music_bad_loop_keeps_prior_range)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream.set_loop(2U, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream.set_loop(2U, 0U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, stream.set_loop(3U, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 6U));
    FT_ASSERT_EQ(100, block[0]);
    FT_ASSERT_EQ(-100, block[1]);
    FT_ASSERT_EQ(200, block[2]);
    FT_ASSERT_EQ(-200, block[3]);
    FT_ASSERT_EQ(200, block[4]);
    FT_ASSERT_EQ(-200, block[5]);
    return (1);
}

FT_TEST(test_audio_music_zero_gain_advances)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_gain(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 4U));
    FT_ASSERT_EQ(0, block[0]);
    FT_ASSERT_EQ(0, block[1]);
    FT_ASSERT_EQ(0, block[2]);
    FT_ASSERT_EQ(0, block[3]);
    FT_ASSERT_EQ(2U, stream.position());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_gain(1000U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 4U));
    FT_ASSERT_EQ(300, block[0]);
    FT_ASSERT_EQ(-300, block[1]);
    FT_ASSERT_EQ(400, block[2]);
    FT_ASSERT_EQ(-400, block[3]);
    return (1);
}

FT_TEST(test_audio_music_fractional_gain_truncates_signed_samples)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_gain(333U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream.set_gain(1001U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 8U));
    FT_ASSERT_EQ(33, block[0]);
    FT_ASSERT_EQ(-33, block[1]);
    FT_ASSERT_EQ(66, block[2]);
    FT_ASSERT_EQ(-66, block[3]);
    FT_ASSERT_EQ(99, block[4]);
    FT_ASSERT_EQ(-99, block[5]);
    FT_ASSERT_EQ(133, block[6]);
    FT_ASSERT_EQ(-133, block[7]);
    return (1);
}

FT_TEST(test_audio_music_addition_saturates_both_channels)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    block[0] = 32700;
    block[1] = -32700;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 2U));
    FT_ASSERT_EQ(INT16_MAX, block[0]);
    FT_ASSERT_EQ(INT16_MIN, block[1]);
    return (1);
}

FT_TEST(test_audio_music_two_streams_share_read_only_source)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    ft_music_stream second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.mix(block, 4U));
    FT_ASSERT_EQ(400, block[0]);
    FT_ASSERT_EQ(-400, block[1]);
    FT_ASSERT_EQ(600, block[2]);
    FT_ASSERT_EQ(-600, block[3]);
    FT_ASSERT_EQ(2U, stream.position());
    FT_ASSERT_EQ(4U, second.position());
    return (1);
}

FT_TEST(test_audio_music_invalid_mix_never_reads)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream.mix(nullptr, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream.mix(block, 3U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, stream.mix(block, 18U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, stream.mix(block, SIZE_MAX - 1U));
    FT_ASSERT_EQ(0U, stream.position());
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 2U));
    FT_ASSERT_EQ(100, block[0]);
    FT_ASSERT_EQ(-100, block[1]);
    return (1);
}

FT_TEST(test_audio_music_failed_first_read_preserves_buffer)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    probe.fail_at = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_IO, stream.mix(block, 4U));
    FT_ASSERT_EQ(0, block[0]);
    FT_ASSERT_EQ(0U, stream.position());
    FT_ASSERT_EQ(FT_TRUE, stream.is_playing());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 4U));
    FT_ASSERT_EQ(100, block[0]);
    FT_ASSERT_EQ(-100, block[1]);
    FT_ASSERT_EQ(200, block[2]);
    FT_ASSERT_EQ(-200, block[3]);
    return (1);
}

FT_TEST(test_audio_music_failed_wrapped_read_retries_from_original_position)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    probe.fail_at = 2U;
    block[0] = 8;
    block[1] = -8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(1U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_IO, stream.mix(block, 6U));
    FT_ASSERT_EQ(8, block[0]);
    FT_ASSERT_EQ(-8, block[1]);
    FT_ASSERT_EQ(0, block[2]);
    FT_ASSERT_EQ(2U, stream.position());
    FT_ASSERT_EQ(FT_TRUE, stream.is_playing());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 6U));
    FT_ASSERT_EQ(308, block[0]);
    FT_ASSERT_EQ(-308, block[1]);
    FT_ASSERT_EQ(200, block[2]);
    FT_ASSERT_EQ(-200, block[3]);
    FT_ASSERT_EQ(300, block[4]);
    FT_ASSERT_EQ(-300, block[5]);
    FT_ASSERT_EQ(1U, stream.position());
    return (1);
}

FT_TEST(test_audio_music_failure_after_several_loops)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    probe.fail_at = 7U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(0U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_IO, stream.mix(block, 16U));
    FT_ASSERT_EQ(0U, stream.position());
    FT_ASSERT_EQ(0, block[0]);
    FT_ASSERT_EQ(0, block[12]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 16U));
    FT_ASSERT_EQ(100, block[0]);
    FT_ASSERT_EQ(-100, block[1]);
    FT_ASSERT_EQ(100, block[2]);
    FT_ASSERT_EQ(-100, block[3]);
    FT_ASSERT_EQ(100, block[4]);
    FT_ASSERT_EQ(-100, block[5]);
    FT_ASSERT_EQ(100, block[6]);
    FT_ASSERT_EQ(-100, block[7]);
    FT_ASSERT_EQ(100, block[8]);
    FT_ASSERT_EQ(-100, block[9]);
    FT_ASSERT_EQ(100, block[10]);
    FT_ASSERT_EQ(-100, block[11]);
    FT_ASSERT_EQ(100, block[12]);
    FT_ASSERT_EQ(-100, block[13]);
    FT_ASSERT_EQ(100, block[14]);
    FT_ASSERT_EQ(-100, block[15]);
    return (1);
}

FT_TEST(test_audio_music_uint64_max_length_without_cursor_wrap)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    probe.length = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(UINT64_MAX - 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 4U));
    FT_ASSERT_EQ(1500, block[0]);
    FT_ASSERT_EQ(-1500, block[1]);
    FT_ASSERT_EQ(0, block[2]);
    FT_ASSERT_EQ(0, block[3]);
    FT_ASSERT_EQ(UINT64_MAX, stream.position());
    FT_ASSERT_EQ(FT_FALSE, stream.is_playing());
    return (1);
}

FT_TEST(test_audio_music_uint64_max_loop_boundary)
{
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    probe.length = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(UINT64_MAX - 2U, UINT64_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(UINT64_MAX - 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 6U));
    FT_ASSERT_EQ(1500, block[0]);
    FT_ASSERT_EQ(-1500, block[1]);
    FT_ASSERT_EQ(1400, block[2]);
    FT_ASSERT_EQ(-1400, block[3]);
    FT_ASSERT_EQ(1500, block[4]);
    FT_ASSERT_EQ(-1500, block[5]);
    FT_ASSERT_EQ(UINT64_MAX - 2U, stream.position());
    FT_ASSERT_EQ(FT_TRUE, stream.is_playing());
    return (1);
}
