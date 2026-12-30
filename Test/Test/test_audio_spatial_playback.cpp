#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Audio/Spatial/spatial.hpp"
#include "../../Modules/Audio/Sound/sound.hpp"

static constexpr int16_t SAMPLES[] = {2000, -2000, 4000, -4000, 8000, -8000};
static constexpr ft_pcm_view CLIP = {SAMPLES, 6U};
static constexpr ft_audio_source LEFT = {{-1, 0, 0}, 1, 3};
static constexpr ft_audio_source RIGHT = {{1, 0, 0}, 1, 3};
static constexpr ft_audio_source DISTANT = {{0, 0, -2}, 1, 3};

FT_TEST(test_audio_spatial_position_fresh_mixer_aborts)
{
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)audio_position_voice(mixer, 1U, {}, RIGHT);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_spatial_channel_gain_fresh_mixer_aborts)
{
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)mixer.set_channel_gain(1U, {});
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_spatial_position_destroyed_mixer_aborts)
{
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(1, test_guard_destroy(mixer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)audio_position_voice(mixer, 1U, {}, RIGHT);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_spatial_channel_gain_destroyed_mixer_aborts)
{
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(1, test_guard_destroy(mixer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)mixer.set_channel_gain(1U, {});
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_spatial_moving_source_preserves_playback)
{
    ft_audio_mixer mixer;
    int16_t out[2] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, LEFT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(2000, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(4000, out[0]);
    FT_ASSERT_EQ(-4000, out[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, RIGHT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(-8000, out[1]);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, audio_position_voice(mixer, 1U, {}, LEFT));
    return (1);
}

FT_TEST(test_audio_spatial_gain_layers_compose_independently)
{
    ft_audio_mixer mixer;
    int16_t out[2] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(4U, CLIP, 500U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_master_gain(500U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 4U, {}, DISTANT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(250, out[0]);
    FT_ASSERT_EQ(-250, out[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_gain(4U, 250U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(250, out[0]);
    FT_ASSERT_EQ(-250, out[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_channel_gain(4U, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(1000, out[0]);
    FT_ASSERT_EQ(-1000, out[1]);
    return (1);
}

FT_TEST(test_audio_spatial_invalid_updates_preserve_both_channels)
{
    ft_audio_mixer mixer;
    int16_t out[2] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_channel_gain(1U, {123U, 456U}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.set_channel_gain(1U, {0U, 1001U}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mixer.set_channel_gain(1U, {UINT32_MAX, 0U}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_position_voice(mixer, 0U, {}, RIGHT));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, audio_position_voice(mixer, 2U, {}, LEFT));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_position_voice(mixer, 1U, {}, {{}, 2, 1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(246, out[0]);
    FT_ASSERT_EQ(-912, out[1]);
    return (1);
}

FT_TEST(test_audio_spatial_out_of_range_advances_paused_does_not)
{
    ft_audio_mixer mixer;
    int16_t out[2] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, {{100, 0, 0}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_paused(1U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, LEFT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.set_paused(1U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(4000, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    return (1);
}

FT_TEST(test_audio_spatial_rotating_listener_after_sound_unload_and_mixer_move)
{
    ft_audio_mixer first;
    ft_audio_mixer second;
    ft_sound asset;
    int16_t out[2] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset.initialize(48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset.assign(CLIP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset.play(first, 9U, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset.unload());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(first, 9U, {}, RIGHT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.move(first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.mix(out, 2U));
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(-2000, out[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(second, 9U, {{}, {-1, 0, 0}}, RIGHT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.mix(out, 2U));
    FT_ASSERT_EQ(4000, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    return (1);
}

FT_TEST(test_audio_spatial_slot_reuse_resets_channels)
{
    ft_audio_mixer mixer;
    int16_t out[2] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, LEFT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.stop(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, {SAMPLES, 2U}, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(-2000, out[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(2U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 2U, {}, RIGHT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.stop_all());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(3U, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(2000, out[0]);
    return (1);
}

FT_TEST(test_audio_spatial_multiple_sources_have_independent_direction)
{
    ft_audio_mixer mixer;
    int16_t out[2] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 500U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(2U, CLIP, 750U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, LEFT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 2U, {}, RIGHT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(1000, out[0]);
    FT_ASSERT_EQ(-1500, out[1]);
    return (1);
}

FT_TEST(test_audio_spatial_channels_sum_before_truncation)
{
    ft_audio_mixer mixer;
    const int16_t unit[] = {1, -1};
    int16_t out[2] = {};
    uint32_t id = 1U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    while (id <= 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(id, {unit, 2U}, 500U, FT_FALSE));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, id, {}, DISTANT));
        ++id;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 2U));
    FT_ASSERT_EQ(1, out[0]);
    FT_ASSERT_EQ(-1, out[1]);
    return (1);
}
