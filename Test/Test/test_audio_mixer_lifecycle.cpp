#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Audio/Mixer/mixer.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"

static constexpr int16_t SAMPLES[] = {101, -101, 302, -302, -801, 801};
static constexpr ft_pcm_view CLIP = {SAMPLES, 6U};

FT_TEST(test_audio_mixer_move_preserves_cursor_pause_gain_and_loop)
{
    ft_audio_mixer source;
    ft_audio_mixer target;
    int16_t out[6] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.play(9U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.play(1U, CLIP, 500U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_master_gain(500U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.mix(out, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_paused(1U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._voices[0].clip.samples == nullptr);
    FT_ASSERT_EQ(1U, target.active_count());
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, target.stop(9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.mix(out, 2U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_paused(1U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.mix(out, 6U));
    FT_ASSERT_EQ(75, out[0]);
    FT_ASSERT_EQ(-75, out[1]);
    FT_ASSERT_EQ(-200, out[2]);
    FT_ASSERT_EQ(25, out[4]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0U, source.active_count());
    return (1);
}

FT_TEST(test_audio_mixer_destroy_reinitialize_and_move_destroyed)
{
    ft_audio_mixer first;
    ft_audio_mixer second;
    int16_t out[2] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.set_master_gain(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.move(first));
    FT_ASSERT_EQ(1U, second.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.move(first));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, second._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(0U, second.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.play(1U, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.mix(out, 2U));
    FT_ASSERT_EQ(101, out[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.destroy());
    FT_ASSERT(second._voices[0].clip.samples == nullptr);
    return (1);
}

FT_TEST(test_audio_mixer_play_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            (void)mixer.play(1U, {nullptr, 0U}, 1000U, FT_FALSE);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_stop_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            (void)mixer.stop(1U);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_stop_all_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            (void)mixer.stop_all();
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_set_gain_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            (void)mixer.set_gain(1U, 0U);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_set_paused_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            (void)mixer.set_paused(1U, FT_TRUE);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_set_master_gain_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            (void)mixer.set_master_gain(0U);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_active_count_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            (void)mixer.active_count();
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_mix_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            (void)mixer.mix(nullptr, 0U);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_move_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            (void)mixer.move(mixer);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_play_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            if (mixer.initialize() != FT_ERR_SUCCESS)
                return ;
            if (mixer.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)mixer.play(1U, {nullptr, 0U}, 1000U, FT_FALSE);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_stop_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            if (mixer.initialize() != FT_ERR_SUCCESS)
                return ;
            if (mixer.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)mixer.stop(1U);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_stop_all_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            if (mixer.initialize() != FT_ERR_SUCCESS)
                return ;
            if (mixer.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)mixer.stop_all();
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_set_gain_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            if (mixer.initialize() != FT_ERR_SUCCESS)
                return ;
            if (mixer.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)mixer.set_gain(1U, 0U);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_set_paused_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            if (mixer.initialize() != FT_ERR_SUCCESS)
                return ;
            if (mixer.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)mixer.set_paused(1U, FT_TRUE);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_set_master_gain_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            if (mixer.initialize() != FT_ERR_SUCCESS)
                return ;
            if (mixer.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)mixer.set_master_gain(0U);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_active_count_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            if (mixer.initialize() != FT_ERR_SUCCESS)
                return ;
            if (mixer.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)mixer.active_count();
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_mix_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            if (mixer.initialize() != FT_ERR_SUCCESS)
                return ;
            if (mixer.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)mixer.mix(nullptr, 0U);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_mixer_initialize_live_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            if (mixer.initialize() != FT_ERR_SUCCESS)
                return ;
            (void)mixer.initialize();
            return ;
        }));
    return (1);
}
