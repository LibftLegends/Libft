#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Texture/texture.hpp"

FT_TEST(test_graphics_texture_origin)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_NEAREST}, 0, 0, result));
    FT_ASSERT_EQ(0xffff0000U, result);
    return (1);
}

FT_TEST(test_graphics_texture_max)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_NEAREST}, 1, 1, result));
    FT_ASSERT_EQ(0xffffffffU, result);
    return (1);
}

FT_TEST(test_graphics_texture_bottom)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_NEAREST}, 0, 1, result));
    FT_ASSERT_EQ(0xff0000ffU, result);
    return (1);
}

FT_TEST(test_graphics_texture_right)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_NEAREST}, 1, 0, result));
    FT_ASSERT_EQ(0xff00ff00U, result);
    return (1);
}

FT_TEST(test_graphics_texture_center)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_NEAREST}, 0.5, 0.5, result));
    FT_ASSERT_EQ(0xffffffffU, result);
    return (1);
}

FT_TEST(test_graphics_texture_clamp)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_NEAREST}, -99, 18, result));
    FT_ASSERT_EQ(0xff0000ffU, result);
    return (1);
}

FT_TEST(test_graphics_texture_huge)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_NEAREST}, 1e300, -1e300, result));
    FT_ASSERT_EQ(0xff00ff00U, result);
    return (1);
}

FT_TEST(test_graphics_texture_wrap)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_REPEAT, FT_TEXTURE_NEAREST}, 1, 1, result));
    FT_ASSERT_EQ(0xffff0000U, result);
    return (1);
}

FT_TEST(test_graphics_texture_negative)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_REPEAT, FT_TEXTURE_NEAREST}, -0.25, -0.75, result));
    FT_ASSERT_EQ(0xff00ff00U, result);
    return (1);
}

FT_TEST(test_graphics_texture_many)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_REPEAT, FT_TEXTURE_NEAREST}, 5.75, -24.25, result));
    FT_ASSERT_EQ(0xffffffffU, result);
    return (1);
}

FT_TEST(test_graphics_texture_tiny_negative)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_REPEAT, FT_TEXTURE_NEAREST}, -1e-100, 0, result));
    FT_ASSERT_EQ(0xff00ff00U, result);
    return (1);
}

FT_TEST(test_graphics_texture_linear_center)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_LINEAR}, 0.5, 0.5, result));
    FT_ASSERT_EQ(0xff808080U, result);
    return (1);
}

FT_TEST(test_graphics_texture_linear_left)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_LINEAR}, 0, 0.5, result));
    FT_ASSERT_EQ(0xff800080U, result);
    return (1);
}

FT_TEST(test_graphics_texture_linear_top)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_LINEAR}, 0.5, 0, result));
    FT_ASSERT_EQ(0xff808000U, result);
    return (1);
}

FT_TEST(test_graphics_texture_linear_right)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_LINEAR}, 1, 0.5, result));
    FT_ASSERT_EQ(0xff80ff80U, result);
    return (1);
}

FT_TEST(test_graphics_texture_linear_bottom)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_LINEAR}, 0.5, 1, result));
    FT_ASSERT_EQ(0xff8080ffU, result);
    return (1);
}

FT_TEST(test_graphics_texture_linear_corner)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_LINEAR}, -5, 10, result));
    FT_ASSERT_EQ(0xff0000ffU, result);
    return (1);
}

FT_TEST(test_graphics_texture_linear_exact)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_LINEAR}, 0.75, 0.25, result));
    FT_ASSERT_EQ(0xff00ff00U, result);
    return (1);
}

FT_TEST(test_graphics_texture_seam)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_REPEAT, FT_TEXTURE_LINEAR}, 0, 0, result));
    FT_ASSERT_EQ(0xff808080U, result);
    return (1);
}

FT_TEST(test_graphics_texture_repeat_center)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_REPEAT, FT_TEXTURE_LINEAR}, 1.25, -0.75, result));
    FT_ASSERT_EQ(0xffff0000U, result);
    return (1);
}

FT_TEST(test_graphics_texture_quarter)
{
    const uint32_t pixels[] = {0xffff0000U, 0xff00ff00U, 0xdeadbeefU, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t result = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {FT_TEXTURE_CLAMP, FT_TEXTURE_LINEAR}, 0.375, 0.25, result));
    FT_ASSERT_EQ(0xffbf4000U, result);
    return (1);
}
