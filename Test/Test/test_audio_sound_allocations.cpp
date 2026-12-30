#include "test_dumb_wave_fixture.hpp"
#include "../../Modules/Audio/Sound/sound.hpp"

namespace
{
struct sound_allocations
{
    test_cma_failure_controller control{};

    ~sound_allocations()
    {
        if (control.active)
            (void)test_cma_failure_controller_end(control);
        return ;
    }
};

static constexpr int16_t DATA[] = {51, -51, 52, -52};

static int32_t check_sound_failure(ft_size_t depth, ft_bool load, ft_bool resample = FT_FALSE)
{
    wave_file file;
    sound_allocations scope;
    ft_sound sound;
    ft_audio_mixer mixer;
    int16_t output[2] = {};

    if (resample)
        file.build(8U, 24000U);
    else
        file.build(8U, 48000U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign({DATA, 4U}));
    const ft_size_t before = scope.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(scope.control,
        TEST_CMA_FAILURE_ALLOCATE, depth));
    int32_t status;
    if (load && resample)
        status = sound.load_wav_resampled(file.path, 8U);
    else if (load)
        status = sound.load_wav(file.path);
    else if (resample)
        status = sound.assign_resampled({DATA, 4U}, 96000, 1U);
    else
        status = sound.assign({DATA + 2, 2U});
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(before, scope.control.allocation_slots);
    FT_ASSERT_EQ(2U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 2U));
    FT_ASSERT_EQ(51, output[0]);
    FT_ASSERT_EQ(-51, output[1]);
    if (resample)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.load_wav_resampled(file.path, 8U));
        FT_ASSERT_EQ(8U, sound.frame_count());
    }
    else
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.load_wav(file.path));
        FT_ASSERT_EQ(4U, sound.frame_count());
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.destroy());
    FT_ASSERT_EQ(0U, scope.control.allocation_slots);
    return (1);
}
}

FT_TEST(test_audio_sound_assign_owner_allocation_failure)
{
    return (check_sound_failure(0U, FT_FALSE));
}

FT_TEST(test_audio_sound_assign_buffer_allocation_failure)
{
    return (check_sound_failure(1U, FT_FALSE));
}

FT_TEST(test_audio_sound_wav_spec_allocation_failure)
{
    return (check_sound_failure(0U, FT_TRUE));
}

FT_TEST(test_audio_sound_wav_input_allocation_failure)
{
    return (check_sound_failure(1U, FT_TRUE));
}

FT_TEST(test_audio_sound_wav_owner_allocation_failure)
{
    return (check_sound_failure(2U, FT_TRUE));
}

FT_TEST(test_audio_sound_wav_buffer_allocation_failure)
{
    return (check_sound_failure(3U, FT_TRUE));
}

FT_TEST(test_audio_sound_last_voice_releases_storage_without_playback_allocations)
{
    sound_allocations scope;
    ft_audio_mixer first;
    ft_audio_mixer second;
    ft_sound sound;
    int16_t output[4] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign({DATA, 4U}));
    const ft_size_t attempts = scope.control.allocation_attempts;
    FT_ASSERT(scope.control.allocation_slots > 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(first, 1U));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, sound.play(first, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(second, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.unload());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.stop(1U));
    FT_ASSERT(scope.control.allocation_slots > 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.mix(output, 4U));
    FT_ASSERT_EQ(52, output[2]);
    FT_ASSERT_EQ(0U, scope.control.allocation_slots);
    FT_ASSERT_EQ(attempts, scope.control.allocation_attempts);
    return (1);
}

FT_TEST(test_audio_sound_fade_release_at_last_frame_without_allocations)
{
    sound_allocations scope;
    ft_audio_mixer mixer;
    ft_sound sound;
    int16_t output[4] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign({DATA, 4U}));
    const ft_size_t attempts = scope.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 2U, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(2U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_channels(2U, {0U, 0U}, 6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 4U));
    FT_ASSERT_EQ(1U, mixer.active_count());
    FT_ASSERT(scope.control.allocation_slots > 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 2U));
    FT_ASSERT_EQ(0U, mixer.active_count());
    FT_ASSERT_EQ(0U, scope.control.allocation_slots);
    FT_ASSERT_EQ(attempts, scope.control.allocation_attempts);
    return (1);
}

FT_TEST(test_audio_sound_resample_pcm_owner_allocation_failure)
{
    return (check_sound_failure(0U, FT_FALSE, FT_TRUE));
}

FT_TEST(test_audio_sound_resample_pcm_buffer_allocation_failure)
{
    return (check_sound_failure(1U, FT_FALSE, FT_TRUE));
}

FT_TEST(test_audio_sound_resample_wav_spec_allocation_failure)
{
    return (check_sound_failure(0U, FT_TRUE, FT_TRUE));
}

FT_TEST(test_audio_sound_resample_wav_input_allocation_failure)
{
    return (check_sound_failure(1U, FT_TRUE, FT_TRUE));
}

FT_TEST(test_audio_sound_resample_wav_owner_allocation_failure)
{
    return (check_sound_failure(2U, FT_TRUE, FT_TRUE));
}

FT_TEST(test_audio_sound_resample_wav_buffer_allocation_failure)
{
    return (check_sound_failure(3U, FT_TRUE, FT_TRUE));
}
