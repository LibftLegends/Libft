#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Texture/texture.hpp"

FT_TEST(test_graphics_texture_invisible)
{
    const uint32_t pixels[] = {0x00ffffffU, 0x00112233U};
    const ft_sprite_view image = {pixels, 2U, {1, 2}, 1U};
    uint32_t result = 42U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_LINEAR}, 0.5, 0.5, result));
    FT_ASSERT_EQ(0x00000000U, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 0, 0, result));
    FT_ASSERT_EQ(0x00ffffffU, result);
    return (1);
}

FT_TEST(test_graphics_texture_transparent_red)
{
    const uint32_t pixels[] = {0x00ff0000U, 0xff0000ffU};
    const ft_sprite_view image = {pixels, 2U, {1, 2}, 1U};
    uint32_t result = 42U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_LINEAR}, 0.5, 0.5, result));
    FT_ASSERT_EQ(0x800000ffU, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 0, 0, result));
    FT_ASSERT_EQ(0x00ff0000U, result);
    return (1);
}

FT_TEST(test_graphics_texture_min_alpha)
{
    const uint32_t pixels[] = {0x0100ff00U, 0x00ffffffU};
    const ft_sprite_view image = {pixels, 2U, {1, 2}, 1U};
    uint32_t result = 42U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_LINEAR}, 0.5, 0.5, result));
    FT_ASSERT_EQ(0x0100ff00U, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 0, 0, result));
    FT_ASSERT_EQ(0x0100ff00U, result);
    return (1);
}

FT_TEST(test_graphics_texture_weighted)
{
    const uint32_t pixels[] = {0x80ff0000U, 0x400000ffU};
    const ft_sprite_view image = {pixels, 2U, {1, 2}, 1U};
    uint32_t result = 42U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_LINEAR}, 0.5, 0.5, result));
    FT_ASSERT_EQ(0x60aa0055U, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 0, 0, result));
    FT_ASSERT_EQ(0x80ff0000U, result);
    return (1);
}

FT_TEST(test_graphics_texture_flat)
{
    const uint32_t pixels[] = {0x7f302010U, 0x7f302010U};
    const ft_sprite_view image = {pixels, 2U, {1, 2}, 1U};
    uint32_t result = 42U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_LINEAR}, 0.5, 0.5, result));
    FT_ASSERT_EQ(0x7f302010U, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 0, 0, result));
    FT_ASSERT_EQ(0x7f302010U, result);
    return (1);
}
