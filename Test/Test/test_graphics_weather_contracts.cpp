#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Weather/weather.hpp"

FT_TEST(test_graphics_weather_freeze)
{
    ft_weather_layer layer{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, weather_layer({0,-1,500,1000},{},16,layer));
    FT_ASSERT_EQ(8U, layer.amount);
    FT_ASSERT_EQ(1, layer.particle.velocity.y);
    FT_ASSERT_EQ(255, layer.fog_alpha);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, weather_layer({1,3,1000,0},{},16,layer));
    FT_ASSERT_EQ(6, layer.particle.velocity.y);
    FT_ASSERT_EQ(16U, layer.amount);
    return (1);
}

FT_TEST(test_graphics_weather_invalid)
{
    ft_weather_layer layer{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, weather_layer({0,0,1001,0},{},1,layer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, weather_layer({}, {}, UINT32_MAX, layer));
    FT_ASSERT_EQ(0U, layer.amount);
    return (1);
}
