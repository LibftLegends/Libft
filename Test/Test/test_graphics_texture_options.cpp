#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Texture/texture.hpp"
#include <limits>

FT_TEST(test_graphics_texture_address)
{
    const uint32_t source = 0xff123456U;
    const ft_sprite_view image = {&source, 1U, {1, 1}, SIZE_MAX};
    uint32_t pixel = 42U;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_sample(image, {2U, 0U}, 0, 0, pixel));
    FT_ASSERT_EQ(42U, pixel);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_REPEAT, FT_TEXTURE_LINEAR}, -0.5, 0.5, pixel));
    FT_ASSERT_EQ(source, pixel);
    return (1);
}

FT_TEST(test_graphics_texture_filter)
{
    const uint32_t source = 0xff123456U;
    const ft_sprite_view image = {&source, 1U, {1, 1}, SIZE_MAX};
    uint32_t pixel = 42U;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_sample(image, {0U, 2U}, 0, 0, pixel));
    FT_ASSERT_EQ(42U, pixel);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_REPEAT, FT_TEXTURE_LINEAR}, -0.5, 0.5, pixel));
    FT_ASSERT_EQ(source, pixel);
    return (1);
}

FT_TEST(test_graphics_texture_u)
{
    const uint32_t source = 0xff123456U;
    const ft_sprite_view image = {&source, 1U, {1, 1}, SIZE_MAX};
    uint32_t pixel = 42U;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_sample(image, {}, std::numeric_limits<double>::quiet_NaN(), 0, pixel));
    FT_ASSERT_EQ(42U, pixel);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_REPEAT, FT_TEXTURE_LINEAR}, -0.5, 0.5, pixel));
    FT_ASSERT_EQ(source, pixel);
    return (1);
}

FT_TEST(test_graphics_texture_v)
{
    const uint32_t source = 0xff123456U;
    const ft_sprite_view image = {&source, 1U, {1, 1}, SIZE_MAX};
    uint32_t pixel = 42U;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_sample(image, {}, 0, std::numeric_limits<double>::infinity(), pixel));
    FT_ASSERT_EQ(42U, pixel);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_REPEAT, FT_TEXTURE_LINEAR}, -0.5, 0.5, pixel));
    FT_ASSERT_EQ(source, pixel);
    return (1);
}
