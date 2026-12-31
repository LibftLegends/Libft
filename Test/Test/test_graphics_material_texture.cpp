#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Material/material.hpp"
#include <limits>

FT_TEST(test_graphics_material_invalid_mode)
{
    uint32_t pixels[] = {0x80ff0020U, 0x8000ff80U};
    ft_sprite_view image = {pixels, 2U, {2, 1}, 2U};
    ft_material material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    ft_material_sample output = {42U, FT_TRUE};

    material.mode = 3U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(42U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    image = {pixels, 2U, {2, 1}, 2U};
    material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 1, 0, output));
    FT_ASSERT_EQ(0x8000ff80U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_invalid_pixels)
{
    uint32_t pixels[] = {0x80ff0020U, 0x8000ff80U};
    ft_sprite_view image = {pixels, 2U, {2, 1}, 2U};
    ft_material material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    ft_material_sample output = {42U, FT_TRUE};

    image.pixels = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(42U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    image = {pixels, 2U, {2, 1}, 2U};
    material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 1, 0, output));
    FT_ASSERT_EQ(0x8000ff80U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_short)
{
    uint32_t pixels[] = {0x80ff0020U, 0x8000ff80U};
    ft_sprite_view image = {pixels, 2U, {2, 1}, 2U};
    ft_material material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    ft_material_sample output = {42U, FT_TRUE};

    image.count = 1U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(42U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    image = {pixels, 2U, {2, 1}, 2U};
    material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 1, 0, output));
    FT_ASSERT_EQ(0x8000ff80U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_invalid_filter)
{
    uint32_t pixels[] = {0x80ff0020U, 0x8000ff80U};
    ft_sprite_view image = {pixels, 2U, {2, 1}, 2U};
    ft_material material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    ft_material_sample output = {42U, FT_TRUE};

    material.sampler.filter = 9U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(42U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    image = {pixels, 2U, {2, 1}, 2U};
    material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 1, 0, output));
    FT_ASSERT_EQ(0x8000ff80U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_invalid_address)
{
    uint32_t pixels[] = {0x80ff0020U, 0x8000ff80U};
    ft_sprite_view image = {pixels, 2U, {2, 1}, 2U};
    ft_material material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    ft_material_sample output = {42U, FT_TRUE};

    material.sampler.address = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(42U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    image = {pixels, 2U, {2, 1}, 2U};
    material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 1, 0, output));
    FT_ASSERT_EQ(0x8000ff80U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_invalid_stride)
{
    uint32_t pixels[] = {0x80ff0020U, 0x8000ff80U};
    ft_sprite_view image = {pixels, 2U, {2, 1}, 2U};
    ft_material material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    ft_material_sample output = {42U, FT_TRUE};

    image.stride = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(42U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    image = {pixels, 2U, {2, 1}, 2U};
    material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 1, 0, output));
    FT_ASSERT_EQ(0x8000ff80U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_invalid_width)
{
    uint32_t pixels[] = {0x80ff0020U, 0x8000ff80U};
    ft_sprite_view image = {pixels, 2U, {2, 1}, 2U};
    ft_material material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    ft_material_sample output = {42U, FT_TRUE};

    image.size.width = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(42U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    image = {pixels, 2U, {2, 1}, 2U};
    material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 1, 0, output));
    FT_ASSERT_EQ(0x8000ff80U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_bad_coordinate)
{
    uint32_t pixels[] = {0x80ff0020U, 0x8000ff80U};
    ft_sprite_view image = {pixels, 2U, {2, 1}, 2U};
    ft_material material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    ft_material_sample output = {42U, FT_TRUE};

    double u = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, material_sample(material, u, 0, output));
    FT_ASSERT_EQ(42U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    image = {pixels, 2U, {2, 1}, 2U};
    material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 1, 0, output));
    FT_ASSERT_EQ(0x8000ff80U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_rebind)
{
    uint32_t pixels[] = {0x80ff0020U, 0x8000ff80U};
    ft_sprite_view image = {pixels, 2U, {2, 1}, 2U};
    ft_material material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    ft_material_sample output = {42U, FT_TRUE};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0x80ff0020U, output.color);
    pixels[0] = 0x40102030U;
    FT_ASSERT_EQ(0x80ff0020U, output.color);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0x40102030U, output.color);
    material = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, std::numeric_limits<double>::infinity(), 0, output));
    FT_ASSERT_EQ(0xffffffffU, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_mask_after_tint)
{
    uint32_t pixels[] = {0x80ff0020U, 0x8000ff80U};
    ft_sprite_view image = {pixels, 2U, {2, 1}, 2U};
    ft_material material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    ft_material_sample output = {42U, FT_TRUE};

    material.tint = 0x80808080U;
    material.mode = FT_MATERIAL_MASK;
    material.cutoff = 65U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    material.cutoff = 64U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0xff800010U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_sample_before_tint)
{
    uint32_t pixels[] = {0x80ff0020U, 0x8000ff80U};
    ft_sprite_view image = {pixels, 2U, {2, 1}, 2U};
    ft_material material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    ft_material_sample output = {42U, FT_TRUE};

    material.sampler = {FT_TEXTURE_REPEAT, FT_TEXTURE_LINEAR};
    material.tint = 0xff807fffU;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, -1, 0, output));
    FT_ASSERT_EQ(0x80404050U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}
