#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Shader/shader.hpp"
#include <limits>

struct stage_probe
{
    uint32_t digit;
    uint32_t calls = 0U;
    ft_bool discard = FT_FALSE;
    int32_t status = FT_ERR_SUCCESS;
};

static int32_t append_digit(void *context, const ft_fragment &fragment, ft_material_sample &sample) noexcept
{
    stage_probe &probe = *static_cast<stage_probe *>(context);

    ++probe.calls;
    if (fragment.position.x != -7 || fragment.position.y != 3 || fragment.depth < 1.5
        || fragment.depth > 1.5 || fragment.u < 0.25 || fragment.u > 0.25
        || fragment.v < 0.75 || fragment.v > 0.75)
        return (FT_ERR_INVALID_STATE);
    sample.color = (sample.color & 0x00ffffffU) * 10U + probe.digit;
    sample.discard = probe.discard;
    return (probe.status);
}

FT_TEST(test_graphics_shader_callback0)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    probes[0].status = FT_ERR_NO_MEMORY;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(1U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    probes[0] = {1U};
    stages[0].apply = append_digit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_shader_bad_flag0)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    probes[0].discard = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(1U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    probes[0] = {1U};
    stages[0].apply = append_digit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_shader_no_function0)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    stages[0].apply = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(0U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    probes[0] = {1U};
    stages[0].apply = append_digit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_shader_discard0)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    probes[0].discard = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(0U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(1U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    probes[0] = {1U};
    stages[0].apply = append_digit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_shader_callback1)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    probes[1].status = FT_ERR_NO_MEMORY;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(1U, probes[0].calls);
    FT_ASSERT_EQ(1U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    probes[1] = {2U};
    stages[1].apply = append_digit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_shader_bad_flag1)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    probes[1].discard = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(1U, probes[0].calls);
    FT_ASSERT_EQ(1U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    probes[1] = {2U};
    stages[1].apply = append_digit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_shader_no_function1)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    stages[1].apply = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(0U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    probes[1] = {2U};
    stages[1].apply = append_digit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_shader_discard1)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    probes[1].discard = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(0U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(1U, probes[0].calls);
    FT_ASSERT_EQ(1U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    probes[1] = {2U};
    stages[1].apply = append_digit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_shader_callback2)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    probes[2].status = FT_ERR_NO_MEMORY;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(1U, probes[0].calls);
    FT_ASSERT_EQ(1U, probes[1].calls);
    FT_ASSERT_EQ(1U, probes[2].calls);
    probes[2] = {3U};
    stages[2].apply = append_digit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_shader_bad_flag2)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    probes[2].discard = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(1U, probes[0].calls);
    FT_ASSERT_EQ(1U, probes[1].calls);
    FT_ASSERT_EQ(1U, probes[2].calls);
    probes[2] = {3U};
    stages[2].apply = append_digit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_shader_no_function2)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    stages[2].apply = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(0U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    probes[2] = {3U};
    stages[2].apply = append_digit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_shader_discard2)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    probes[2].discard = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(0U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(1U, probes[0].calls);
    FT_ASSERT_EQ(1U, probes[1].calls);
    FT_ASSERT_EQ(1U, probes[2].calls);
    probes[2] = {3U};
    stages[2].apply = append_digit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    return (1);
}

FT_TEST(test_graphics_shader_negative)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    fragment.depth = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(0U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    return (1);
}

FT_TEST(test_graphics_shader_nan)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    fragment.depth = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(0U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    return (1);
}

FT_TEST(test_graphics_shader_u)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    fragment.u = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(0U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    return (1);
}

FT_TEST(test_graphics_shader_v)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    fragment.v = -std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(0U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    return (1);
}

FT_TEST(test_graphics_shader_material)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    material.mode = 99U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(0U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    return (1);
}

FT_TEST(test_graphics_shader_texture)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    const uint32_t source = 3U;
    const ft_sprite_view image = {&source, 0U, {1, 1}, 1U};
    material.texture = &image;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(0U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    return (1);
}

FT_TEST(test_graphics_shader_oversize)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shader_fragment(material, fragment, stages, SIZE_MAX, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(0U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    return (1);
}

FT_TEST(test_graphics_shader_no_stages)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shader_fragment(material, fragment, nullptr, 1U, output));
    FT_ASSERT_EQ(88U, output.color);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, nullptr, 0U, output));
    FT_ASSERT_EQ(0xff000004U, output.color);
    FT_ASSERT_EQ(FT_FALSE, output.discard);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    return (1);
}

FT_TEST(test_graphics_shader_masked)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    material.cutoff = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(0U, output.color);
    FT_ASSERT_EQ(FT_TRUE, output.discard);
    FT_ASSERT_EQ(0U, probes[0].calls);
    FT_ASSERT_EQ(0U, probes[1].calls);
    FT_ASSERT_EQ(0U, probes[2].calls);
    return (1);
}

FT_TEST(test_graphics_shader_reuse)
{
    ft_material material = {4U, nullptr, {}, FT_MATERIAL_MASK, 0U};
    ft_fragment fragment = {{-7, 3}, 0.25, 0.75, 1.5};
    stage_probe probes[] = {{1U}, {2U}, {3U}};
    ft_shader_stage stages[] = {{append_digit, &probes[0]}, {append_digit, &probes[1]},
        {append_digit, &probes[2]}};
    ft_material_sample output = {88U, FT_TRUE};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4123U, output.color);
    FT_ASSERT_EQ(1U, probes[0].calls);
    FT_ASSERT_EQ(1U, probes[1].calls);
    FT_ASSERT_EQ(1U, probes[2].calls);
    stages[0].context = &probes[2];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shader_fragment(material, fragment, stages, 3U, output));
    FT_ASSERT_EQ(4323U, output.color);
    FT_ASSERT_EQ(3U, probes[2].calls);
    return (1);
}
