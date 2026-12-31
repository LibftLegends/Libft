#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Material/material.hpp"

FT_TEST(test_graphics_material_default)
{
    ft_material material;
    ft_material_sample output = {99U, FT_FALSE};

    material.tint = 0xffffffffU;
    material.mode = FT_MATERIAL_OPAQUE;
    material.cutoff = 128U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0xffffffffU, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_opaque_zero)
{
    ft_material material;
    ft_material_sample output = {99U, FT_FALSE};

    material.tint = 0x00123456U;
    material.mode = FT_MATERIAL_OPAQUE;
    material.cutoff = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0xff123456U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_opaque_half)
{
    ft_material material;
    ft_material_sample output = {99U, FT_FALSE};

    material.tint = 0x80fedcbaU;
    material.mode = FT_MATERIAL_OPAQUE;
    material.cutoff = 255U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0xfffedcbaU, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_below)
{
    ft_material material;
    ft_material_sample output = {99U, FT_FALSE};

    material.tint = 0x7f123456U;
    material.mode = FT_MATERIAL_MASK;
    material.cutoff = 128U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0x00000000U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_equal)
{
    ft_material material;
    ft_material_sample output = {99U, FT_FALSE};

    material.tint = 0x80123456U;
    material.mode = FT_MATERIAL_MASK;
    material.cutoff = 128U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0xff123456U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_above)
{
    ft_material material;
    ft_material_sample output = {99U, FT_FALSE};

    material.tint = 0x81123456U;
    material.mode = FT_MATERIAL_MASK;
    material.cutoff = 128U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0xff123456U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_zero)
{
    ft_material material;
    ft_material_sample output = {99U, FT_FALSE};

    material.tint = 0x00000000U;
    material.mode = FT_MATERIAL_MASK;
    material.cutoff = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0xff000000U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_maximum)
{
    ft_material material;
    ft_material_sample output = {99U, FT_FALSE};

    material.tint = 0xff123456U;
    material.mode = FT_MATERIAL_MASK;
    material.cutoff = 255U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0xff123456U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_near_max)
{
    ft_material material;
    ft_material_sample output = {99U, FT_FALSE};

    material.tint = 0xfe123456U;
    material.mode = FT_MATERIAL_MASK;
    material.cutoff = 255U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0x00000000U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_blend_empty)
{
    ft_material material;
    ft_material_sample output = {99U, FT_FALSE};

    material.tint = 0x00ffffffU;
    material.mode = FT_MATERIAL_BLEND;
    material.cutoff = 128U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0x00000000U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_blend_min)
{
    ft_material material;
    ft_material_sample output = {99U, FT_FALSE};

    material.tint = 0x01001234U;
    material.mode = FT_MATERIAL_BLEND;
    material.cutoff = 255U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0x01001234U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_blend_half)
{
    ft_material material;
    ft_material_sample output = {99U, FT_FALSE};

    material.tint = 0x80778899U;
    material.mode = FT_MATERIAL_BLEND;
    material.cutoff = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0x80778899U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_material_blend_full)
{
    ft_material material;
    ft_material_sample output = {99U, FT_FALSE};

    material.tint = 0xff123456U;
    material.mode = FT_MATERIAL_BLEND;
    material.cutoff = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, material_sample(material, 0, 0, output));
    FT_ASSERT_EQ(0xff123456U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}
