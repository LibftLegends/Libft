#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Audio/Ambience/ambience.hpp"

FT_TEST(test_audio_ambience_additional_boundaries)
{
    ft_ambient_layer layer{1,0,900,450,50};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_ambience(&layer,1,0,2));
    FT_ASSERT_EQ(350U, layer.current);
    return (1);
}

FT_TEST(test_audio_ambience_transition)
{
    ft_ambient_layer layers[2] = {{1,2,900,0,50},{2,0,500,0,10}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_ambience(layers,2,1,5));
    FT_ASSERT_EQ(250U, layers[0].current);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_ambience(layers,2,3,UINT32_MAX));
    FT_ASSERT_EQ(0U, layers[0].current);
    FT_ASSERT_EQ(500U, layers[1].current);
    return (1);
}

FT_TEST(test_audio_ambience_invalid)
{
    ft_ambient_layer layers[2] = {{1,0,900,0,5},{}};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_ambience(layers,2,1,5));
    FT_ASSERT_EQ(0U, layers[0].current);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_ambience(nullptr,1,1,5));
    return (1);
}
