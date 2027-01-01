#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Lighting2D/lighting2d.hpp"

FT_TEST(test_graphics_lighting2d_additional_boundaries)
{
    ft_point_light source{{9,1},10,99};
    ft_render_rect wall{2,0,1,2};
    uint8_t result = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light_sample({0,1},0,&source,1,&wall,1,result));
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, light_sample({},0,nullptr,1,nullptr,0,result));
    wall.width = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, light_sample({},0,&source,1,&wall,1,result));
    return (1);
}

FT_TEST(test_graphics_lighting2d_occlusion)
{
    ft_point_light source{{0,0},10,100};
    ft_render_rect wall{2,-1,1,2};
    uint8_t result = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light_sample({5,0},10,&source,1,&wall,1,result));
    FT_ASSERT_EQ(10, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light_sample({0,5},10,&source,1,&wall,1,result));
    FT_ASSERT_EQ(85, result);
    source.position = {5,0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light_sample({5,0},200,&source,1,&wall,1,result));
    FT_ASSERT_EQ(255, result);
    return (1);
}

FT_TEST(test_graphics_lighting2d_edges)
{
    ft_point_light source{{0,0},10,100};
    uint8_t result = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light_sample({6,8},15,&source,1,nullptr,0,result));
    FT_ASSERT_EQ(15, result);
    source.radius = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, light_sample({},0,&source,1,nullptr,0,result));
    FT_ASSERT_EQ(15, result);
    return (1);
}
