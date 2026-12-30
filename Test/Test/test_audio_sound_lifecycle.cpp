#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Audio/Sound/sound.hpp"

static constexpr int16_t SAMPLES[] = {200, -200, 400, -400};
static constexpr ft_pcm_view CLIP = {SAMPLES, 4U};

FT_TEST(test_audio_sound_invalid_rate_retry_destroy_and_reinitialize)
{
    ft_sound sound;
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.initialize(0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.initialize(-1));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, sound.initialize(INT32_MAX));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, sound._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(48000, sound.sample_rate());
    FT_ASSERT_EQ(0U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(44100));
    FT_ASSERT_EQ(44100, sound.sample_rate());
    FT_ASSERT_EQ(0U, sound.frame_count());
    return (1);
}

FT_TEST(test_audio_sound_move_replaces_live_and_preserves_playing_destination)
{
    ft_sound source;
    ft_sound target;
    ft_audio_mixer mixer;
    const int16_t other[] = {7, 9};
    int16_t output[4] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.assign({other, 2U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._storage == nullptr);
    FT_ASSERT_EQ(2U, target.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.play(mixer, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 4U));
    FT_ASSERT_EQ(207, output[0]);
    FT_ASSERT_EQ(-191, output[1]);
    FT_ASSERT_EQ(400, output[2]);
    FT_ASSERT_EQ(-400, output[3]);
    return (1);
}

FT_TEST(test_audio_sound_move_to_fresh_retains_rate_and_samples)
{
    ft_sound source;
    ft_sound target;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(8000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(8000, target.sample_rate());
    FT_ASSERT_EQ(2U, target.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(44100));
    FT_ASSERT_EQ(0U, source.frame_count());
    return (1);
}

FT_TEST(test_audio_sound_assign_fresh_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.assign(CLIP);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_load_wav_fresh_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.load_wav(nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_unload_fresh_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.unload();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_frame_count_fresh_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.frame_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_sample_rate_fresh_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.sample_rate();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_play_fresh_aborts)
{
    ft_sound sound;
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.play(mixer, 1U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_move_fresh_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.move(sound);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_assign_destroyed_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.assign(CLIP);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_load_wav_destroyed_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.load_wav(nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_unload_destroyed_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.unload();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_frame_count_destroyed_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.frame_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_sample_rate_destroyed_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.sample_rate();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_play_destroyed_aborts)
{
    ft_sound sound;
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.play(mixer, 1U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_initialize_live_aborts)
{
    ft_sound sound;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.initialize(0);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_play_fresh_mixer_aborts_in_mixer)
{
    ft_sound sound;
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.play(mixer, 1U);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_sound_play_destroyed_mixer_aborts_in_mixer)
{
    ft_sound sound;
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
    FT_ASSERT_EQ(1, test_guard_destroy(mixer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)sound.play(mixer, 1U);
        return ;
    }));
    return (1);
}
