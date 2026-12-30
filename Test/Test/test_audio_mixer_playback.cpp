#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Audio/Mixer/mixer.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"

static constexpr int16_t SAMPLES[] = {101, -101, 302, -302, -801, 801};
static constexpr ft_pcm_view CLIP = {SAMPLES, 6U};

FT_TEST(test_audio_mixer_empty_clears_exact_span)
{
    ft_audio_mixer mixer;
    int16_t out[8] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    out[0] = 4;
    out[1] = -9;
    out[2] = 7;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(7, out[2]);
    return (1);
}

FT_TEST(test_audio_mixer_one_shot_zero_pads_releases_and_replays)
{
    ft_audio_mixer mixer;
    int16_t out[8] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(UINT64_MAX, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 8U));
    FT_ASSERT_EQ(101, out[0]);
    FT_ASSERT_EQ(-101, out[1]);
    FT_ASSERT_EQ(302, out[2]);
    FT_ASSERT_EQ(-302, out[3]);
    FT_ASSERT_EQ(-801, out[4]);
    FT_ASSERT_EQ(801, out[5]);
    FT_ASSERT_EQ(0, out[6]);
    FT_ASSERT_EQ(0, out[7]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, mixer.stop(UINT64_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(UINT64_MAX, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(101, out[0]);
    return (1);
}

FT_TEST(test_audio_mixer_partial_and_wrapped_loop)
{
    ft_audio_mixer mixer;
    int16_t out[8] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 8U));
    FT_ASSERT_EQ(-801, out[0]);
    FT_ASSERT_EQ(101, out[2]);
    FT_ASSERT_EQ(302, out[4]);
    FT_ASSERT_EQ(801, out[7]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(101, out[0]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_sum_before_rounding_and_clipping)
{
    ft_audio_mixer mixer;
    int16_t out[8] = {};
    const int16_t peaks[] = {32767, -32768};
    const int16_t inverse[] = {-32768, 32767};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, {peaks, 2U}, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(2U, {peaks, 2U}, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(3U, {inverse, 2U}, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(32766, out[0]);
    FT_ASSERT_EQ(-32768, out[1]);
    FT_ASSERT_EQ(32767, out[2]);
    FT_ASSERT_EQ(-32768, out[3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_master_gain(250U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(16383, out[0]);
    FT_ASSERT_EQ(-16384, out[1]);
    return (1);
}

FT_TEST(test_audio_mixer_fractional_voices_combine_before_truncation)
{
    ft_audio_mixer mixer;
    int16_t out[8] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 500U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(2U, CLIP, 500U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(101, out[0]);
    FT_ASSERT_EQ(-101, out[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_gain(2U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(151, out[0]);
    FT_ASSERT_EQ(-400, out[2]);
    FT_ASSERT_EQ(400, out[3]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_pause_holds_while_mute_advances)
{
    ft_audio_mixer mixer;
    int16_t out[8] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(2U, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_paused(1U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_master_gain(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 6U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_master_gain(1000U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_paused(1U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(101, out[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_gain(1U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_gain(1U, 1000U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(-801, out[0]);
    return (1);
}

FT_TEST(test_audio_mixer_invalid_views_leave_silence)
{
    ft_audio_mixer mixer;
    int16_t out[8] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.play(0U, CLIP, 1U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.play(1U, {nullptr, 2U}, 1U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.play(1U, {SAMPLES, 0U}, 1U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.play(1U, {SAMPLES, 3U}, 1U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.play(1U, CLIP, 1001U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.play(1U, CLIP, 1U, 2U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mixer.play(1U, {SAMPLES, UINT64_MAX - 1U}, 1U, FT_FALSE));
    FT_ASSERT_EQ(0U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(0, out[0]);
    return (1);
}

FT_TEST(test_audio_mixer_invalid_controls_preserve_cursor)
{
    ft_audio_mixer mixer;
    int16_t out[8] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, mixer.play(1U, CLIP, 0U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.set_gain(1U, 1001U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.set_master_gain(UINT32_MAX));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.set_paused(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.stop(0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.set_gain(0U, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.set_paused(0U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, mixer.set_gain(2U, 1U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, mixer.set_paused(2U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, mixer.stop(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(302, out[0]);
    return (1);
}

FT_TEST(test_audio_mixer_invalid_output_atomic)
{
    ft_audio_mixer mixer;
    int16_t out[8] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_FALSE));
    out[0] = 299;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.mix(nullptr, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.mix(out, 3U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mixer.mix(out, UINT64_MAX - 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(nullptr, 0U));
    FT_ASSERT_EQ(299, out[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(101, out[0]);
    return (1);
}

FT_TEST(test_audio_mixer_overlap_rejected_including_paused_clip)
{
    ft_audio_mixer mixer;
    int16_t out[8] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    out[2] = 88;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(2U, {out + 2, 4U}, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_paused(2U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.mix(out, 4U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.mix(out + 2, 4U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.mix(out + 5, 2U));
    FT_ASSERT_EQ(88, out[2]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(101, out[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out + 6, 2U));
    FT_ASSERT_EQ(302, out[6]);
    return (1);
}

FT_TEST(test_audio_mixer_full_extremes_and_slot_reuse)
{
    ft_audio_mixer mixer;
    int16_t out[8] = {};
    const int16_t peaks[] = {32767, -32768};
    uint32_t id = 1U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    while (id <= FT_MIXER_VOICES)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(id, {peaks, 2U}, 1000U, FT_TRUE));
        ++id;
    }
    FT_ASSERT_EQ(FT_ERR_FULL, mixer.play(id, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, mixer.play(1U, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 8U));
    FT_ASSERT_EQ(32767, out[6]);
    FT_ASSERT_EQ(-32768, out[7]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.stop(15U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(id, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_MIXER_VOICES, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.stop_all());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.stop_all());
    FT_ASSERT_EQ(0U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 8U));
    FT_ASSERT_EQ(0, out[7]);
    return (1);
}
