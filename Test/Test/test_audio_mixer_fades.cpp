#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Audio/Mixer/mixer.hpp"

static constexpr int16_t DATA[] = {1000, -1000};
static constexpr ft_pcm_view CLIP = {DATA, 2U};

FT_TEST(test_audio_mixer_fade_in_reaches_target_then_holds)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 0U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_gain(1U, 1000U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 10U));
    FT_ASSERT_EQ(250, out[0]);
    FT_ASSERT_EQ(-250, out[1]);
    FT_ASSERT_EQ(500, out[2]);
    FT_ASSERT_EQ(-500, out[3]);
    FT_ASSERT_EQ(750, out[4]);
    FT_ASSERT_EQ(-750, out[5]);
    FT_ASSERT_EQ(1000, out[6]);
    FT_ASSERT_EQ(-1000, out[7]);
    FT_ASSERT_EQ(1000, out[8]);
    FT_ASSERT_EQ(-1000, out[9]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_gain_to_zero_keeps_cursor_and_voice)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_gain(1U, 0U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 8U));
    FT_ASSERT_EQ(667, out[0]);
    FT_ASSERT_EQ(-667, out[1]);
    FT_ASSERT_EQ(333, out[2]);
    FT_ASSERT_EQ(-333, out[3]);
    FT_ASSERT_EQ(0, out[4]);
    FT_ASSERT_EQ(0, out[5]);
    FT_ASSERT_EQ(0, out[6]);
    FT_ASSERT_EQ(0, out[7]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_gain(1U, 400U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(400, out[0]);
    FT_ASSERT_EQ(-400, out[1]);
    return (1);
}

FT_TEST(test_audio_mixer_fade_one_frame_applies_to_both_samples)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_gain(1U, 41U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(41, out[0]);
    FT_ASSERT_EQ(-41, out[1]);
    FT_ASSERT_EQ(41, out[2]);
    FT_ASSERT_EQ(-41, out[3]);
    return (1);
}

FT_TEST(test_audio_mixer_fade_half_steps_round_toward_higher_gain)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 0U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_gain(1U, 1U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(1, out[0]);
    FT_ASSERT_EQ(-1, out[1]);
    FT_ASSERT_EQ(1, out[2]);
    FT_ASSERT_EQ(-1, out[3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_gain(1U, 0U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(1, out[0]);
    FT_ASSERT_EQ(-1, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    return (1);
}

FT_TEST(test_audio_mixer_fade_slow_small_change_avoids_rounding_drift)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 0U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_gain(1U, 2U, 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 16U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(1, out[2]);
    FT_ASSERT_EQ(-1, out[3]);
    FT_ASSERT_EQ(1, out[4]);
    FT_ASSERT_EQ(-1, out[5]);
    FT_ASSERT_EQ(1, out[6]);
    FT_ASSERT_EQ(-1, out[7]);
    FT_ASSERT_EQ(1, out[8]);
    FT_ASSERT_EQ(-1, out[9]);
    FT_ASSERT_EQ(2, out[10]);
    FT_ASSERT_EQ(-2, out[11]);
    FT_ASSERT_EQ(2, out[12]);
    FT_ASSERT_EQ(-2, out[13]);
    FT_ASSERT_EQ(2, out[14]);
    FT_ASSERT_EQ(-2, out[15]);
    return (1);
}

FT_TEST(test_audio_mixer_fade_zero_frames_replaces_pending_volume)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_gain(1U, 250U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(250, out[0]);
    FT_ASSERT_EQ(-250, out[1]);
    FT_ASSERT_EQ(250, out[2]);
    FT_ASSERT_EQ(-250, out[3]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_out_stops_on_exact_frame)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 6U));
    FT_ASSERT_EQ(750, out[0]);
    FT_ASSERT_EQ(-750, out[1]);
    FT_ASSERT_EQ(500, out[2]);
    FT_ASSERT_EQ(-500, out[3]);
    FT_ASSERT_EQ(250, out[4]);
    FT_ASSERT_EQ(-250, out[5]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, mixer.stop(1U));
    return (1);
}

FT_TEST(test_audio_mixer_fade_out_zero_releases_paused_voice_immediately)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_paused(1U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 0U));
    FT_ASSERT_EQ(0U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    return (1);
}

FT_TEST(test_audio_mixer_fade_out_one_frame_releases_silently)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_out_silent_voice_observes_duration)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 0U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_out_longer_than_one_shot_ends_early)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(800, out[0]);
    FT_ASSERT_EQ(-800, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_retarget_uses_current_gain)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(750, out[0]);
    FT_ASSERT_EQ(-750, out[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_gain(1U, 950U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 6U));
    FT_ASSERT_EQ(850, out[0]);
    FT_ASSERT_EQ(-850, out[1]);
    FT_ASSERT_EQ(950, out[2]);
    FT_ASSERT_EQ(-950, out[3]);
    FT_ASSERT_EQ(950, out[4]);
    FT_ASSERT_EQ(-950, out[5]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_repeated_stop_restarts_from_current_gain)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(750, out[0]);
    FT_ASSERT_EQ(-750, out[1]);
    FT_ASSERT_EQ(500, out[2]);
    FT_ASSERT_EQ(-500, out[3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(250, out[0]);
    FT_ASSERT_EQ(-250, out[1]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_direct_gain_cancels_only_stop)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {0U, 1000U}, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_gain(1U, 800U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(400, out[0]);
    FT_ASSERT_EQ(-800, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(-800, out[3]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_direct_channels_preserve_stop)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {0U, 1000U}, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_channel_gain(1U, {1000U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(500, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_independent_duration_and_master)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_gain(1U, 0U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {0U, 1000U}, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_master_gain(500U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 8U));
    FT_ASSERT_EQ(187, out[0]);
    FT_ASSERT_EQ(-375, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(-250, out[3]);
    FT_ASSERT_EQ(0, out[4]);
    FT_ASSERT_EQ(-125, out[5]);
    FT_ASSERT_EQ(0, out[6]);
    FT_ASSERT_EQ(0, out[7]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_channels_opposite_directions_and_hold)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_channel_gain(1U, {0U, 1000U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {1000U, 0U}, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 10U));
    FT_ASSERT_EQ(250, out[0]);
    FT_ASSERT_EQ(-750, out[1]);
    FT_ASSERT_EQ(500, out[2]);
    FT_ASSERT_EQ(-500, out[3]);
    FT_ASSERT_EQ(750, out[4]);
    FT_ASSERT_EQ(-250, out[5]);
    FT_ASSERT_EQ(1000, out[6]);
    FT_ASSERT_EQ(0, out[7]);
    FT_ASSERT_EQ(1000, out[8]);
    FT_ASSERT_EQ(0, out[9]);
    return (1);
}

FT_TEST(test_audio_mixer_fade_channels_replace_in_flight)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {0U, 600U}, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(500, out[0]);
    FT_ASSERT_EQ(-800, out[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {800U, 0U}, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(650, out[0]);
    FT_ASSERT_EQ(-400, out[1]);
    FT_ASSERT_EQ(800, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(1000, out[0]);
    FT_ASSERT_EQ(-1000, out[1]);
    return (1);
}

FT_TEST(test_audio_mixer_fade_uint32_max_duration_keeps_full_precision)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, UINT32_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {0U, 0U}, UINT32_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(1000, out[0]);
    FT_ASSERT_EQ(-1000, out[1]);
    FT_ASSERT_EQ(1000, out[2]);
    FT_ASSERT_EQ(-1000, out[3]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_pause_freezes_both_envelopes)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {1000U, 0U}, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_paused(1U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 8U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(0, out[4]);
    FT_ASSERT_EQ(0, out[5]);
    FT_ASSERT_EQ(0, out[6]);
    FT_ASSERT_EQ(0, out[7]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_paused(1U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 8U));
    FT_ASSERT_EQ(750, out[0]);
    FT_ASSERT_EQ(-375, out[1]);
    FT_ASSERT_EQ(500, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(250, out[4]);
    FT_ASSERT_EQ(0, out[5]);
    FT_ASSERT_EQ(0, out[6]);
    FT_ASSERT_EQ(0, out[7]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_muted_master_still_advances)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_master_gain(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_crossfade_releases_only_first_voice)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(2U, CLIP, 0U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_gain(2U, 1000U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 8U));
    FT_ASSERT_EQ(1000, out[0]);
    FT_ASSERT_EQ(-1000, out[1]);
    FT_ASSERT_EQ(1000, out[2]);
    FT_ASSERT_EQ(-1000, out[3]);
    FT_ASSERT_EQ(1000, out[4]);
    FT_ASSERT_EQ(-1000, out[5]);
    FT_ASSERT_EQ(1000, out[6]);
    FT_ASSERT_EQ(-1000, out[7]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, mixer.stop(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.stop(2U));
    return (1);
}
