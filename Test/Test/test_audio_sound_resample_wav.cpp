#include "test_dumb_wave_fixture.hpp"
#include "../../Modules/Audio/Sound/sound.hpp"

namespace
{
static void stereo_file(wave_file &file, uint32_t rate)
{
    file.build(8U, rate);
    file.put(20U, 0x00020001U);
    file.put(28U, rate * 4U);
    file.put(32U, 0x00100004U);
    file.put(44U, 0xFF9C0064U);
    file.put(48U, 0xFED4012CU);
    return ;
}
}

FT_TEST(test_audio_sound_resample_wav_mono_expands_both_channels)
{
    wave_file file;
    ft_sound sound;
    ft_audio_mixer mixer;
    int16_t output[8] = {};

    file.build(4U, 24000U);
    file.put(44U, 0x7FFF8000U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.load_wav(file.path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.load_wav_resampled(file.path, 4U));
    FT_ASSERT_EQ(4U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 8U));
    FT_ASSERT_EQ(INT16_MIN, output[0]);
    FT_ASSERT_EQ(INT16_MIN, output[1]);
    FT_ASSERT_EQ(-1, output[2]);
    FT_ASSERT_EQ(-1, output[3]);
    FT_ASSERT_EQ(INT16_MAX, output[4]);
    FT_ASSERT_EQ(INT16_MAX, output[7]);
    return (1);
}

FT_TEST(test_audio_sound_resample_wav_stereo_reduces_channels_separately)
{
    wave_file file;
    ft_sound sound;
    ft_audio_mixer mixer;
    int16_t output[2] = {};

    stereo_file(file, 48000U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(24000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.load_wav_resampled(file.path, 1U));
    FT_ASSERT_EQ(1U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 2U));
    FT_ASSERT_EQ(200, output[0]);
    FT_ASSERT_EQ(-200, output[1]);
    return (1);
}

FT_TEST(test_audio_sound_resample_wav_budget_rejection_keeps_old_samples)
{
    wave_file file;
    ft_sound sound;
    ft_audio_mixer mixer;
    int16_t output[4] = {};

    stereo_file(file, 24000U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.load_wav_resampled(file.path, 4U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, sound.load_wav_resampled(file.path, 3U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.load_wav(file.path));
    FT_ASSERT_EQ(4U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 4U));
    FT_ASSERT_EQ(100, output[0]);
    FT_ASSERT_EQ(-100, output[1]);
    FT_ASSERT_EQ(200, output[2]);
    FT_ASSERT_EQ(-200, output[3]);
    return (1);
}

FT_TEST(test_audio_sound_resample_wav_identity_preserves_stereo)
{
    wave_file file;
    ft_sound sound;
    ft_audio_mixer mixer;
    int16_t output[4] = {};

    stereo_file(file, 44100U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(44100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.load_wav_resampled(file.path, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 4U));
    FT_ASSERT_EQ(100, output[0]);
    FT_ASSERT_EQ(-100, output[1]);
    FT_ASSERT_EQ(300, output[2]);
    FT_ASSERT_EQ(-300, output[3]);
    return (1);
}

FT_TEST(test_audio_sound_resample_wav_rejects_bad_arguments)
{
    ft_sound sound;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.load_wav_resampled(nullptr, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.load_wav_resampled("", 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.load_wav_resampled("unused", 0U));
    FT_ASSERT_EQ(0U, sound.frame_count());
    return (1);
}

FT_TEST(test_audio_sound_resample_wav_rejects_surround)
{
    wave_file file;
    ft_sound sound;

    file.build(6U, 24000U);
    file.put(20U, 0x00030001U);
    file.put(28U, 144000U);
    file.put(32U, 0x00100006U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.load_wav_resampled(file.path, 2U));
    FT_ASSERT_EQ(0U, sound.frame_count());
    return (1);
}

FT_TEST(test_audio_sound_resample_wav_malformed_preserves_asset)
{
    wave_file file;
    ft_sound sound;
    const int16_t samples[] = {101, -101};

    file.build();
    file.put(0U, 0U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign({samples, 2U}));
    const int32_t error = sound.load_wav(file.path);
    FT_ASSERT(error != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(error, sound.load_wav_resampled(file.path, 10U));
    FT_ASSERT_EQ(1U, sound.frame_count());
    return (1);
}
