#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Audio/Surface/surface.hpp"

FT_TEST(test_audio_surface_additional_boundaries)
{
    ft_surface_cue bad{};
    uint64_t sound = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_surface(&bad,1,0,0,0,sound));
    FT_ASSERT_EQ(1U, sound);
    return (1);
}

FT_TEST(test_audio_surface_steps)
{
    ft_surface_cue cues[3] = {{1,1,7},{2,1,8},{1,1,9}};
    uint64_t sound = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_surface(cues,3,1,1,3,sound));
    FT_ASSERT_EQ(9U, sound);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_surface(cues,3,1,1,4,sound));
    FT_ASSERT_EQ(7U, sound);
    return (1);
}

FT_TEST(test_audio_surface_missing)
{
    uint64_t sound = 5;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, audio_surface(nullptr,0,1,1,0,sound));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_surface(nullptr,1,1,1,0,sound));
    FT_ASSERT_EQ(5U, sound);
    return (1);
}
