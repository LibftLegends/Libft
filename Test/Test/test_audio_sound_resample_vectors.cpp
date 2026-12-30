#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Audio/Sound/sound.hpp"

static int32_t check_samples(ft_pcm_view input, int32_t from, int32_t to,
    ft_pcm_view expected)
{
    ft_audio_mixer mixer;
    ft_sound sound;
    int16_t output[32] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(to));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign_resampled(input, from, expected.count / 2U));
    FT_ASSERT_EQ(to, sound.sample_rate());
    FT_ASSERT_EQ(expected.count / 2U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, expected.count));
    FT_ASSERT_EQ(0U, mixer.active_count());
    ft_size_t index = 0U;
    while (index < expected.count)
    {
        FT_ASSERT_EQ(expected.samples[index], output[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_sound_resample_same_rate_extremes)
{
    const int16_t input[] = {-32768, 32767, 0, -1};
    const int16_t output[] = {-32768, 32767, 0, -1};

    return (check_samples({input, 4U}, 48000, 48000, {output, 4U}));
}

FT_TEST(test_audio_sound_resample_same_rate_single_frame)
{
    const int16_t input[] = {3, 5};
    const int16_t output[] = {3, 5};

    return (check_samples({input, 2U}, 1, 1, {output, 2U}));
}

FT_TEST(test_audio_sound_resample_upsample_single_hold)
{
    const int16_t input[] = {-32768, 32767};
    const int16_t output[] = {-32768, 32767, -32768, 32767, -32768, 32767, -32768, 32767};

    return (check_samples({input, 2U}, 1, 4, {output, 8U}));
}

FT_TEST(test_audio_sound_resample_upsample_two_to_three)
{
    const int16_t input[] = {0, 12, 12, 0};
    const int16_t output[] = {0, 12, 8, 4, 12, 0};

    return (check_samples({input, 4U}, 2, 3, {output, 6U}));
}

FT_TEST(test_audio_sound_resample_upsample_three_to_four)
{
    const int16_t input[] = {-8, 4, 0, 8, 8, 12};
    const int16_t output[] = {-8, 4, -2, 7, 4, 10, 8, 12};

    return (check_samples({input, 6U}, 3, 4, {output, 8U}));
}

FT_TEST(test_audio_sound_resample_upsample_double)
{
    const int16_t input[] = {10, 20, 20, 30, 30, 40};
    const int16_t output[] = {10, 20, 15, 25, 20, 30, 25, 35, 30, 40, 30, 40};

    return (check_samples({input, 6U}, 22050, 44100, {output, 12U}));
}

FT_TEST(test_audio_sound_resample_upsample_signed_ties)
{
    const int16_t input[] = {-1, 1, 0, 0};
    const int16_t output[] = {-1, 1, -1, 1, 0, 0, 0, 0};

    return (check_samples({input, 4U}, 1, 2, {output, 8U}));
}

FT_TEST(test_audio_sound_resample_upsample_full_scale_crossing)
{
    const int16_t input[] = {-32768, 32767, 32767, -32768};
    const int16_t output[] = {-32768, 32767, -1, -1, 32767, -32768, 32767, -32768};

    return (check_samples({input, 4U}, 24000, 48000, {output, 8U}));
}

FT_TEST(test_audio_sound_resample_upsample_fractional_tail)
{
    const int16_t input[] = {3, -6, 8, 4};
    const int16_t output[] = {3, -6, 6, 0, 8, 4, 8, 4};

    return (check_samples({input, 4U}, 3, 5, {output, 8U}));
}

FT_TEST(test_audio_sound_resample_upsample_high_rate_precision)
{
    const int16_t input[] = {32767, -32768, -32768, 32767};
    const int16_t output[] = {32767, -32768, -32768, 32767, -32768, 32767};

    return (check_samples({input, 4U}, 536870910, 536870911, {output, 6U}));
}

FT_TEST(test_audio_sound_resample_downsample_pair_mean)
{
    const int16_t input[] = {100, -100, 300, -300, 200, -200, 400, -400};
    const int16_t output[] = {200, -200, 300, -300};

    return (check_samples({input, 8U}, 48000, 24000, {output, 4U}));
}

FT_TEST(test_audio_sound_resample_downsample_single_frame)
{
    const int16_t input[] = {324, -100};
    const int16_t output[] = {324, -100};

    return (check_samples({input, 2U}, 48000, 1, {output, 2U}));
}

FT_TEST(test_audio_sound_resample_downsample_clip_shorter_than_interval)
{
    const int16_t input[] = {90, -30, 0, -60, 0, 0};
    const int16_t output[] = {30, -30};

    return (check_samples({input, 6U}, 192000, 8000, {output, 2U}));
}

FT_TEST(test_audio_sound_resample_downsample_odd_tail_not_padded)
{
    const int16_t input[] = {10, 100, 20, 50, 30, -100};
    const int16_t output[] = {15, 75, 30, -100};

    return (check_samples({input, 6U}, 4, 2, {output, 4U}));
}

FT_TEST(test_audio_sound_resample_downsample_fractional_overlap)
{
    const int16_t input[] = {30, 60, 60, 30, 90, 0};
    const int16_t output[] = {40, 50, 80, 10};

    return (check_samples({input, 6U}, 3, 2, {output, 4U}));
}

FT_TEST(test_audio_sound_resample_downsample_fractional_tail)
{
    const int16_t input[] = {30, -30, 60, -60, 90, -90, 120, -120};
    const int16_t output[] = {42, -42, 90, -90, 120, -120};

    return (check_samples({input, 8U}, 5, 3, {output, 6U}));
}

FT_TEST(test_audio_sound_resample_downsample_signed_ties)
{
    const int16_t input[] = {1, -1, 0, 0};
    const int16_t output[] = {1, -1};

    return (check_samples({input, 4U}, 2, 1, {output, 2U}));
}

FT_TEST(test_audio_sound_resample_downsample_alternating_cancels)
{
    const int16_t input[] = {32767, -32767, -32767, 32767, 1, -1, -1, 1};
    const int16_t output[] = {0, 0, 0, 0};

    return (check_samples({input, 8U}, 44100, 22050, {output, 4U}));
}

FT_TEST(test_audio_sound_resample_downsample_extreme_input_rate)
{
    const int16_t input[] = {32767, -32768, 32767, -32768, 32767, -32768, 32767, -32768};
    const int16_t output[] = {32767, -32768};

    return (check_samples({input, 8U}, 2147483647, 536870911, {output, 2U}));
}

FT_TEST(test_audio_sound_resample_downsample_full_range)
{
    const int16_t input[] = {-32768, 32767, 32767, -32768};
    const int16_t output[] = {-1, -1};

    return (check_samples({input, 4U}, 2, 1, {output, 2U}));
}

FT_TEST(test_audio_sound_resample_downsample_left_only)
{
    const int16_t input[] = {30, 0, 90, 0, -30, 0};
    const int16_t output[] = {30, 0};

    return (check_samples({input, 6U}, 3, 1, {output, 2U}));
}
