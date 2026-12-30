#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Audio/Effects/effects.hpp"

FT_TEST(test_audio_effects_delay_default_echo)
{
    ft_audio_delay delay;
    int16_t block[] = {100, -100, 0, 0, 0, 0, 0, 0, 0, 0};
    const int16_t expected[] = {100, -100, 0, 0, 50, -50, 0, 0, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 10U));
    ft_size_t index = 0U;
    while (index < 10U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_one_frame_wet_only)
{
    ft_audio_delay delay;
    int16_t block[] = {1, -1, 20, -20, 300, -300, 0, 0};
    const int16_t expected[] = {0, 0, 1, -1, 20, -20, 300, -300};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 1000U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 8U));
    ft_size_t index = 0U;
    while (index < 8U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_dry_only)
{
    ft_audio_delay delay;
    int16_t block[] = {32767, -32768, 123, -321, 0, 0};
    const int16_t expected[] = {32767, -32768, 123, -321, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {1000U, 0U, 999U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 6U));
    ft_size_t index = 0U;
    while (index < 6U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_silent_mix)
{
    ft_audio_delay delay;
    int16_t block[] = {32767, -32768, 123, -321, 0, 0};
    const int16_t expected[] = {0, 0, 0, 0, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 0U, 999U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 6U));
    ft_size_t index = 0U;
    while (index < 6U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_feedback_repeats)
{
    ft_audio_delay delay;
    int16_t block[] = {1000, -1000, 0, 0, 0, 0, 0, 0, 0, 0};
    const int16_t expected[] = {1000, -1000, 1000, -1000, 500, -500, 250, -250, 125, -125};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {1000U, 1000U, 500U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 10U));
    ft_size_t index = 0U;
    while (index < 10U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_feedback_repeats_at_interval)
{
    ft_audio_delay delay;
    int16_t block[] = {120, -80, 0, 0, 0, 0, 0, 0, 0, 0};
    const int16_t expected[] = {0, 0, 0, 0, 120, -80, 0, 0, 30, -20};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(2U, {0U, 1000U, 250U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 10U));
    ft_size_t index = 0U;
    while (index < 10U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_no_bleed_between_channels)
{
    ft_audio_delay delay;
    int16_t block[] = {64, 0, 0, 0, 0, 16, 0, 0};
    const int16_t expected[] = {0, 0, 64, 0, 32, 0, 16, 16};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 1000U, 500U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 8U));
    ft_size_t index = 0U;
    while (index < 8U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_positive_and_negative_clipping)
{
    ft_audio_delay delay;
    int16_t block[] = {32767, -32768, 2, -2, 0, 0};
    const int16_t expected[] = {32767, -32768, 32767, -32768, 2, -2};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {1000U, 1000U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 6U));
    ft_size_t index = 0U;
    while (index < 6U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_feedback_storage_saturates)
{
    ft_audio_delay delay;
    int16_t block[] = {32767, -32768, 10000, -10000, 0, 0};
    const int16_t expected[] = {0, 0, 32767, -32768, 32767, -32768};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 1000U, 999U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 6U));
    ft_size_t index = 0U;
    while (index < 6U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_opposite_signs_cancel_before_clipping)
{
    ft_audio_delay delay;
    int16_t block[] = {32767, -32768, -32768, 32767, 0, 0};
    const int16_t expected[] = {32767, -32768, -1, -1, -32768, 32767};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {1000U, 1000U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 6U));
    ft_size_t index = 0U;
    while (index < 6U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_output_rounds_once)
{
    ft_audio_delay delay;
    int16_t block[] = {1, -1, 1, -1, 0, 0};
    const int16_t expected[] = {0, 0, 1, -1, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {500U, 500U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 6U));
    ft_size_t index = 0U;
    while (index < 6U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_feedback_truncates_toward_zero)
{
    ft_audio_delay delay;
    int16_t block[] = {3, -3, 0, 0, 0, 0, 0, 0};
    const int16_t expected[] = {0, 0, 3, -3, 1, -1, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 1000U, 500U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 8U));
    ft_size_t index = 0U;
    while (index < 8U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_maximum_feedback_decays_unit_sample)
{
    ft_audio_delay delay;
    int16_t block[] = {1, -1, 0, 0, 0, 0};
    const int16_t expected[] = {0, 0, 1, -1, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 1000U, 999U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 6U));
    ft_size_t index = 0U;
    while (index < 6U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_wet_gain_does_not_change_feedback)
{
    ft_audio_delay delay;
    int16_t block[] = {800, -800, 0, 0, 0, 0};
    const int16_t expected[] = {0, 0, 200, -200, 100, -100};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 250U, 500U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 6U));
    ft_size_t index = 0U;
    while (index < 6U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_silence_stays_silent)
{
    ft_audio_delay delay;
    int16_t block[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    const int16_t expected[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(3U, {1000U, 1000U, 999U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 10U));
    ft_size_t index = 0U;
    while (index < 10U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_history_adds_input)
{
    ft_audio_delay delay;
    int16_t block[] = {40, -40, 30, -30, -25, 25, 0, 0};
    const int16_t expected[] = {0, 0, 40, -40, 50, -50, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(1U, {0U, 1000U, 500U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 8U));
    ft_size_t index = 0U;
    while (index < 8U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_audio_effects_delay_non_power_of_two_wrap)
{
    ft_audio_delay delay;
    int16_t block[] = {1, -1, 2, -2, 3, -3, 4, -4, 5, -5, 6, -6, 7, -7, 8, -8};
    const int16_t expected[] = {0, 0, 0, 0, 0, 0, 1, -1, 2, -2, 3, -3, 4, -4, 5, -5};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(3U, {0U, 1000U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 16U));
    ft_size_t index = 0U;
    while (index < 16U)
    {
        FT_ASSERT_EQ(expected[index], block[index]);
        ++index;
    }
    return (1);
}
