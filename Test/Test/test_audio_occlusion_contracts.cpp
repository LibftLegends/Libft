#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Audio/Occlusion/occlusion.hpp"

FT_TEST(test_audio_occlusion_additional_boundaries)
{
    uint32_t gain = 17;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_occlusion(0,0,1,1,nullptr,1,gain));
    FT_ASSERT_EQ(17U, gain);
    return (1);
}

FT_TEST(test_audio_occlusion_walls)
{
    ft_sound_wall walls[2] = {{1,-1,1,1,500},{2,-1,2,1,300}};
    uint32_t gain = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_occlusion(0,0,3,0,walls,2,gain));
    FT_ASSERT_EQ(150U, gain);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_occlusion(3,0,0,0,walls,2,gain));
    FT_ASSERT_EQ(150U, gain);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_occlusion(0,1,3,1,walls,2,gain));
    FT_ASSERT_EQ(1000U, gain);
    return (1);
}

FT_TEST(test_audio_occlusion_invalid)
{
    ft_sound_wall wall{};
    uint32_t gain = 71;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_occlusion(0,0,1,1,&wall,1,gain));
    FT_ASSERT_EQ(71U, gain);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_occlusion(0,0,1,1,nullptr,0,gain));
    FT_ASSERT_EQ(1000U, gain);
    return (1);
}
