#include "test_dumb_wave_fixture.hpp"
#include "../../Modules/Audio/Sound/sound.hpp"

static constexpr int16_t SAMPLES[] = {101, -101, 200, -200};
static constexpr ft_pcm_view CLIP = {SAMPLES, 4U};

FT_TEST(test_audio_sound_assign_copies_and_rejects_bad_replacements)
{
    ft_audio_mixer mixer;
    ft_sound sound;
    int16_t input[] = {11, 12};
    int16_t output[2] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign({input, 2U}));
    input[0] = 77;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.assign({nullptr, 2U}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.assign({input, 0U}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.assign({input, 1U}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, sound.assign({input, UINT64_MAX - 1U}));
    FT_ASSERT_EQ(1U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 2U));
    FT_ASSERT_EQ(11, output[0]);
    FT_ASSERT_EQ(12, output[1]);
    return (1);
}

FT_TEST(test_audio_sound_mono_wav_reversed_chunks_signed_limits)
{
    wave_file file;
    ft_sound sound;
    ft_audio_mixer mixer;
    int16_t output[4] = {};

    file.build(4U, 22050U, 0U, FT_TRUE);
    file.put(20U, 0x7FFF8000U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(22050));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.load_wav(file.path));
    FT_ASSERT_EQ(2U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 4U));
    FT_ASSERT_EQ(INT16_MIN, output[0]);
    FT_ASSERT_EQ(INT16_MIN, output[1]);
    FT_ASSERT_EQ(INT16_MAX, output[2]);
    FT_ASSERT_EQ(INT16_MAX, output[3]);
    return (1);
}

FT_TEST(test_audio_sound_stereo_wav_preserves_channels_and_replaces_clip)
{
    wave_file file;
    ft_sound sound;
    ft_audio_mixer mixer;
    int16_t output[4] = {};

    file.build(8U, 48000U);
    file.put(20U, 0x00020001U);
    file.put(28U, 192000U);
    file.put(32U, 0x00100004U);
    file.put(44U, 0xFFFF0001U);
    file.put(48U, 0x80007FFFU);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.load_wav(file.path));
    FT_ASSERT_EQ(2U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.unload());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 4U));
    FT_ASSERT_EQ(1, output[0]);
    FT_ASSERT_EQ(-1, output[1]);
    FT_ASSERT_EQ(INT16_MAX, output[2]);
    FT_ASSERT_EQ(INT16_MIN, output[3]);
    return (1);
}

FT_TEST(test_audio_sound_wav_rate_preserves_previous)
{
    wave_file file;
    ft_audio_mixer mixer;
    ft_sound sound;
    int16_t output[4] = {};

    file.build(4U, 44100U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.load_wav(file.path));
    FT_ASSERT_EQ(2U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 4U));
    FT_ASSERT_EQ(0, std::memcmp(output, SAMPLES, sizeof(output)));
    return (1);
}

FT_TEST(test_audio_sound_wav_empty_preserves_previous)
{
    wave_file file;
    ft_audio_mixer mixer;
    ft_sound sound;
    int16_t output[4] = {};

    file.build(0U, 48000U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.load_wav(file.path));
    FT_ASSERT_EQ(2U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 4U));
    FT_ASSERT_EQ(0, std::memcmp(output, SAMPLES, sizeof(output)));
    return (1);
}

FT_TEST(test_audio_sound_wav_channels_preserves_previous)
{
    wave_file file;
    ft_audio_mixer mixer;
    ft_sound sound;
    int16_t output[4] = {};

    file.build(6U, 48000U);
    file.put(20U, 0x00030001U);
    file.put(28U, 288000U);
    file.put(32U, 0x00100006U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.load_wav(file.path));
    FT_ASSERT_EQ(2U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 4U));
    FT_ASSERT_EQ(0, std::memcmp(output, SAMPLES, sizeof(output)));
    return (1);
}

FT_TEST(test_audio_sound_wav_encoding_preserves_previous)
{
    wave_file file;
    ft_audio_mixer mixer;
    ft_sound sound;
    int16_t output[4] = {};

    file.build(4U, 48000U);
    file.put(20U, 0x00010003U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_UNSUPPORTED_TYPE, sound.load_wav(file.path));
    FT_ASSERT_EQ(2U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 4U));
    FT_ASSERT_EQ(0, std::memcmp(output, SAMPLES, sizeof(output)));
    return (1);
}

FT_TEST(test_audio_sound_wav_truncated_preserves_previous)
{
    wave_file file;
    ft_audio_mixer mixer;
    ft_sound sound;
    int16_t output[4] = {};

    file.build(4U, 48000U);
    --file.size;
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.load_wav(file.path));
    FT_ASSERT_EQ(2U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 4U));
    FT_ASSERT_EQ(0, std::memcmp(output, SAMPLES, sizeof(output)));
    return (1);
}

FT_TEST(test_audio_sound_wav_missing_preserves_previous)
{
    wave_file file;
    ft_audio_mixer mixer;
    ft_sound sound;
    int16_t output[4] = {};

    file.build(4U, 48000U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(0, unlink(file.path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_IO, sound.load_wav(file.path));
    FT_ASSERT_EQ(2U, sound.frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 4U));
    FT_ASSERT_EQ(0, std::memcmp(output, SAMPLES, sizeof(output)));
    return (1);
}

FT_TEST(test_audio_sound_wav_bad_path_stays_empty)
{
    ft_sound sound;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.load_wav(nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.load_wav(""));
    FT_ASSERT_EQ(0U, sound.frame_count());
    return (1);
}

FT_TEST(test_audio_sound_hot_reload_keeps_loop_and_new_voice_independent)
{
    ft_sound sound;
    ft_audio_mixer mixer;
    const int16_t other[] = {3, 5};
    int16_t output[6] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U, 500U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign({other, 2U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.unload());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.unload());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, sound.play(mixer, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(output, 6U));
    FT_ASSERT_EQ(103, output[0]);
    FT_ASSERT_EQ(-95, output[1]);
    FT_ASSERT_EQ(50, output[2]);
    FT_ASSERT_EQ(-50, output[3]);
    FT_ASSERT_EQ(100, output[4]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.stop(1U));
    return (1);
}

FT_TEST(test_audio_sound_scope_exit_two_mixers_and_paused_move)
{
    ft_audio_mixer first;
    ft_audio_mixer second;
    ft_audio_mixer target;
    int16_t output[4] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    {
        ft_sound sound;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(44100));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(first, 7U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(second, 7U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(target, 8U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, first.set_paused(7U, FT_TRUE));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.mix(output, 4U));
    FT_ASSERT_EQ(0, std::memcmp(output, SAMPLES, sizeof(output)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.mix(output, 4U));
    FT_ASSERT_EQ(0, output[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_paused(7U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.mix(output, 4U));
    FT_ASSERT_EQ(0, std::memcmp(output, SAMPLES, sizeof(output)));
    return (1);
}

FT_TEST(test_audio_sound_full_mixer_failed_plays_and_reuse)
{
    ft_sound sound;
    ft_audio_mixer mixer;
    uint32_t id = 1U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.play(mixer, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.play(mixer, 1U, 1001U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sound.play(mixer, 1U, 500U, 2U));
    while (id <= FT_MIXER_VOICES)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, id));
        ++id;
    }
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_FULL, sound.play(mixer, id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.stop_all());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.play(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sound.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.destroy());
    return (1);
}
