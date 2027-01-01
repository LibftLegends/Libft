#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Audio/AdaptiveMusic/adaptive_music.hpp"

FT_TEST(test_audio_adaptive_music_interrupt)
{
    ft_track_blend blend{};
    int16_t first[4]{0,0,0,0}, second[4]{100,-100,100,-100}, output[4]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_transition(blend,65536,4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_blend(blend,first,second,output,2));
    FT_ASSERT_EQ(25, output[0]);
    FT_ASSERT_EQ(-50, output[3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_transition(blend,0,1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_blend(blend,first,second,output,1));
    FT_ASSERT_EQ(0, output[0]);
    return (1);
}

FT_TEST(test_audio_adaptive_music_invalid)
{
    ft_track_blend blend{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_transition(blend,65536,0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_transition(blend,65537,1));
    FT_ASSERT_EQ(65536U, blend.mix);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_blend(blend,nullptr,nullptr,nullptr,1));
    return (1);
}
