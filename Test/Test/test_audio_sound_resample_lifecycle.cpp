#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Audio/Sound/sound.hpp"

static constexpr int16_t DATA[] = {75, -75, 125, -125};
static constexpr ft_pcm_view CLIP = {DATA, 4U};

FT_TEST(test_audio_sound_assign_resampled_fresh_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.assign_resampled(CLIP, 24000, 4U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_assign_resampled_destroyed_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.assign_resampled(CLIP, 24000, 4U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_load_wav_resampled_fresh_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.load_wav_resampled("unused", 4U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_load_wav_resampled_destroyed_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.load_wav_resampled("unused", 4U);
        return ;
    }));
    return (1);
}

static int32_t check_rejection(ft_pcm_view input, int32_t rate, ft_size_t limit, int32_t error)
{
    ft_audio_mixer mixer;
    ft_sound sound;
    int16_t out[4] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
    FT_ASSERT_EQ(error, sound.assign_resampled(input, rate, limit));
    FT_ASSERT_EQ(2U, sound.frame_count());
    FT_ASSERT_EQ(48000, sound.sample_rate());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(75, out[0]);
    FT_ASSERT_EQ(-125, out[3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign_resampled(CLIP, 24000, 4U));
    FT_ASSERT_EQ(4U, sound.frame_count());
    return (1);
}

FT_TEST(test_audio_sound_resample_reject_null)
{
    return (check_rejection({nullptr, 2U}, 24000, 2U, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_sound_resample_reject_empty)
{
    return (check_rejection({DATA, 0U}, 24000, 2U, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_sound_resample_reject_odd)
{
    return (check_rejection({DATA, 3U}, 24000, 2U, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_sound_resample_reject_zero_rate)
{
    return (check_rejection(CLIP, 0, 4U, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_sound_resample_reject_negative_rate)
{
    return (check_rejection(CLIP, INT32_MIN, 4U, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_sound_resample_reject_empty_budget)
{
    return (check_rejection(CLIP, 24000, 0U, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_audio_sound_resample_reject_expansion_limit)
{
    return (check_rejection(CLIP, 24000, 3U, FT_ERR_OUT_OF_RANGE));
}

FT_TEST(test_audio_sound_resample_reject_identity_limit)
{
    return (check_rejection(CLIP, 48000, 1U, FT_ERR_OUT_OF_RANGE));
}

FT_TEST(test_audio_sound_resample_reject_partial_tail_limit)
{
    return (check_rejection(CLIP, 72000, 1U, FT_ERR_OUT_OF_RANGE));
}

FT_TEST(test_audio_sound_resample_reject_input_overflow)
{
    return (check_rejection({DATA, SIZE_MAX - 1U}, 24000, SIZE_MAX, FT_ERR_OUT_OF_RANGE));
}

FT_TEST(test_audio_sound_resample_reject_output_overflow)
{
    return (check_rejection({DATA, (PTRDIFF_MAX / 4U) * 2U}, 1, SIZE_MAX, FT_ERR_OUT_OF_RANGE));
}

FT_TEST(test_audio_sound_resample_reject_huge_expansion)
{
    return (check_rejection(CLIP, 1, 95999U, FT_ERR_OUT_OF_RANGE));
}

FT_TEST(test_audio_sound_resample_keeps_copies_and_old_playback)
{
    ft_audio_mixer mixer;
    ft_sound sound;
    int16_t input[4] = {2, -2, 6, -6};
    int16_t out[8] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign_resampled({input, 4U}, 24000, 4U));
    input[0] = 100;
    input[2] = 500;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign_resampled(CLIP, 96000, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.unload());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 8U));
    FT_ASSERT_EQ(102, out[0]);
    FT_ASSERT_EQ(-102, out[1]);
    FT_ASSERT_EQ(4, out[2]);
    FT_ASSERT_EQ(6, out[4]);
    FT_ASSERT_EQ(-6, out[7]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_sound_resample_move_destroy_and_reinitialize)
{
    ft_sound source;
    ft_sound target;
    ft_audio_mixer mixer;
    int16_t out[2] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(24000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(8000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.assign_resampled(CLIP, 48000, SIZE_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(24000, target.sample_rate());
    FT_ASSERT_EQ(1U, target.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.assign_resampled(CLIP, 24000, 4U));
    FT_ASSERT_EQ(4U, source.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.play(mixer, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(100, out[0]);
    FT_ASSERT_EQ(-100, out[1]);
    return (1);
}
