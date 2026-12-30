#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Audio/Spatial/spatial.hpp"

static constexpr int16_t DATA[] = {1000, -1000};
static constexpr ft_pcm_view CLIP = {DATA, 2U};

static constexpr ft_audio_source LEFT = {{-1, 0, 0}, 1, 3};
static constexpr ft_audio_source RIGHT = {{1, 0, 0}, 1, 3};
static constexpr ft_audio_source INVALID = {{}, 1, 1};
static constexpr ft_audio_source FAR_SOURCE = {{0, 0, -3}, 1, 3};

FT_TEST(test_audio_spatial_fade_across_listener_keeps_voice_volume)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 500U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, LEFT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, RIGHT, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 8U));
    FT_ASSERT_EQ(375, out[0]);
    FT_ASSERT_EQ(-125, out[1]);
    FT_ASSERT_EQ(250, out[2]);
    FT_ASSERT_EQ(-250, out[3]);
    FT_ASSERT_EQ(125, out[4]);
    FT_ASSERT_EQ(-375, out[5]);
    FT_ASSERT_EQ(0, out[6]);
    FT_ASSERT_EQ(-500, out[7]);
    return (1);
}

FT_TEST(test_audio_spatial_fade_rejected_pose_leaves_transition_intact)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, LEFT, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_position_voice(mixer, 1U, {}, INVALID, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(1000, out[0]);
    FT_ASSERT_EQ(-500, out[1]);
    FT_ASSERT_EQ(1000, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    return (1);
}

FT_TEST(test_audio_spatial_fade_immediate_pose_replaces_balance_only)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, RIGHT, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, LEFT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(500, out[0]);
    FT_ASSERT_EQ(0, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_spatial_fade_distance_to_silence_keeps_voice)
{
    ft_audio_mixer mixer;
    int16_t out[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, FAR_SOURCE, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(500, out[0]);
    FT_ASSERT_EQ(-500, out[1]);
    FT_ASSERT_EQ(0, out[2]);
    FT_ASSERT_EQ(0, out[3]);
    FT_ASSERT_EQ(1U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_position_voice(mixer, 1U, {}, {}, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(out, 4U));
    FT_ASSERT_EQ(500, out[0]);
    FT_ASSERT_EQ(-500, out[1]);
    FT_ASSERT_EQ(1000, out[2]);
    FT_ASSERT_EQ(-1000, out[3]);
    return (1);
}
