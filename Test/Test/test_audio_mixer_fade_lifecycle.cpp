#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Audio/Mixer/mixer.hpp"

static constexpr int16_t DATA[] = {1000, -1000};
static constexpr ft_pcm_view CLIP = {DATA, 2U};

FT_TEST(test_audio_mixer_fade_gain_fresh_aborts)
{
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)mixer.fade_gain(1U, 0U, 3U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_mixer_fade_gain_destroyed_aborts)
{
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(1, test_guard_destroy(mixer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)mixer.fade_gain(1U, 0U, 3U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_mixer_fade_channels_fresh_aborts)
{
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)mixer.fade_channels(1U, {}, 2U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_mixer_fade_channels_destroyed_aborts)
{
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(1, test_guard_destroy(mixer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)mixer.fade_channels(1U, {}, 2U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_mixer_fade_out_fresh_aborts)
{
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)mixer.fade_out(1U, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_mixer_fade_out_destroyed_aborts)
{
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(1, test_guard_destroy(mixer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)mixer.fade_out(1U, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_mixer_fade_rejects_reserved_id)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.fade_gain(0U, 0U, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.fade_out(0U, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.fade_channels(0U, {}, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.fade_out(0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(1000, out[0]);
    FT_ASSERT_EQ(-1000, out[1]);
    return (1);
}

FT_TEST(test_audio_mixer_fade_rejects_unknown_voice)
{
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, mixer.fade_gain(9U, 0U, 2U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, mixer.fade_out(9U, 2U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, mixer.fade_channels(9U, {}, 2U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, mixer.fade_out(9U, 0U));
    FT_ASSERT_EQ(1U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_invalid_target_preserves_both_transitions)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {0U, 1000U}, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.fade_gain(1U, 1001U, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.fade_channels(1U, {1001U, 0U}, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.fade_channels(1U, {0U, UINT32_MAX}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(250, out[0]);
    FT_ASSERT_EQ(-500, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_rejected_and_empty_mix_preserve_timing)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.mix(nullptr, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.mix(out, 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mixer.mix(out, SIZE_MAX - 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(500, out[0]);
    FT_ASSERT_EQ(-500, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_rejects_output_overlap_before_advancing)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    int16_t data[2] = {10, 20};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(2U, {data, 2U}, 0U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_gain(1U, 0U, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.mix(data, 2U));
    FT_ASSERT_EQ(10, data[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(500, out[0]);
    FT_ASSERT_EQ(-500, out[1]);
    return (1);
}

FT_TEST(test_audio_mixer_fade_self_move_preserves_both_transitions)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {1000U, 0U}, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.move(mixer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(500, out[0]);
    FT_ASSERT_EQ(-250, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_move_replaces_destination_and_transfers_phase)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    ft_audio_mixer other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.play(2U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.fade_out(2U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.fade_channels(2U, {0U, 1000U}, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.mix(out, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.set_paused(2U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.move(other));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, mixer.stop(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_paused(2U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 6U));
    FT_ASSERT_EQ(250, out[0]);
    FT_ASSERT_EQ(-500, out[1]);
    FT_ASSERT_EQ(62, out[2]);
    FT_ASSERT_EQ(-250, out[3]);
    FT_ASSERT_EQ(0, out[4]);
    FT_ASSERT_EQ(0, out[5]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_fade_stop_and_replay_clear_state)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {0U, 0U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.stop(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(1000, out[0]);
    FT_ASSERT_EQ(-1000, out[1]);
    return (1);
}

FT_TEST(test_audio_mixer_fade_stop_all_retains_master_only)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_gain(1U, 0U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_master_gain(500U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.stop_all());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(500, out[0]);
    FT_ASSERT_EQ(-500, out[1]);
    return (1);
}

FT_TEST(test_audio_mixer_fade_destroy_reinitialize_clears_state)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {0U, 0U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(0U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(1000, out[0]);
    FT_ASSERT_EQ(-1000, out[1]);
    return (1);
}

FT_TEST(test_audio_mixer_fade_reuse_after_exact_automatic_stop)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(500, out[0]);
    FT_ASSERT_EQ(-500, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(1000, out[0]);
    FT_ASSERT_EQ(-1000, out[1]);
    return (1);
}

FT_TEST(test_audio_mixer_fade_max_frame_boundary_cannot_wrap)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_gain(1U, 25U, UINT32_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(1U, {0U, 1000U}, UINT32_MAX));
    mixer._voices[0].volume.elapsed = UINT32_MAX - 1U;
    mixer._voices[0].balance.elapsed = UINT32_MAX - 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(-25, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(-25, out[3]);
    FT_ASSERT_EQ(0U, mixer._voices[0].volume.frames);
    FT_ASSERT_EQ(0U, mixer._voices[0].balance.frames);
    return (1);
}
