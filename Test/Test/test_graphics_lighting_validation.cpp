#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Lighting/lighting.hpp"
#include <limits>

FT_TEST(test_graphics_lighting_zero_normal)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    normal = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_diffuse(color, normal, 0U, lights, 2U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    lights[1] = {{0, 0, 1}, 0x112233U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, {0, 0, 1}, 0U, &lights[1], 1U, color));
    FT_ASSERT_EQ(0x7f112233U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_late_zero)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[1].toward_light = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_diffuse(color, normal, 0U, lights, 2U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    lights[1] = {{0, 0, 1}, 0x112233U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, {0, 0, 1}, 0U, &lights[1], 1U, color));
    FT_ASSERT_EQ(0x7f112233U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_negative)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[1].intensity = -0.5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_diffuse(color, normal, 0U, lights, 2U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    lights[1] = {{0, 0, 1}, 0x112233U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, {0, 0, 1}, 0U, &lights[1], 1U, color));
    FT_ASSERT_EQ(0x7f112233U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_nan)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[1].intensity = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_diffuse(color, normal, 0U, lights, 2U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    lights[1] = {{0, 0, 1}, 0x112233U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, {0, 0, 1}, 0U, &lights[1], 1U, color));
    FT_ASSERT_EQ(0x7f112233U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_infinite)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[1].intensity = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_diffuse(color, normal, 0U, lights, 2U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    lights[1] = {{0, 0, 1}, 0x112233U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, {0, 0, 1}, 0U, &lights[1], 1U, color));
    FT_ASSERT_EQ(0x7f112233U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_missing)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_diffuse(color, normal, 0U, nullptr, 2U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    lights[1] = {{0, 0, 1}, 0x112233U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, {0, 0, 1}, 0U, &lights[1], 1U, color));
    FT_ASSERT_EQ(0x7f112233U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_oversize)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, lighting_diffuse(color, normal, 0U, lights, SIZE_MAX, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    lights[1] = {{0, 0, 1}, 0x112233U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, {0, 0, 1}, 0U, &lights[1], 1U, color));
    FT_ASSERT_EQ(0x7f112233U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_normal_x)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    normal.x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_diffuse(color, normal, 0U, lights, 2U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    lights[1] = {{0, 0, 1}, 0x112233U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, {0, 0, 1}, 0U, &lights[1], 1U, color));
    FT_ASSERT_EQ(0x7f112233U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_source_x)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[1].toward_light.x = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_diffuse(color, normal, 0U, lights, 2U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    lights[1] = {{0, 0, 1}, 0x112233U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, {0, 0, 1}, 0U, &lights[1], 1U, color));
    FT_ASSERT_EQ(0x7f112233U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_normal_y)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    normal.y = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_diffuse(color, normal, 0U, lights, 2U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    lights[1] = {{0, 0, 1}, 0x112233U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, {0, 0, 1}, 0U, &lights[1], 1U, color));
    FT_ASSERT_EQ(0x7f112233U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_source_y)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[1].toward_light.y = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_diffuse(color, normal, 0U, lights, 2U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    lights[1] = {{0, 0, 1}, 0x112233U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, {0, 0, 1}, 0U, &lights[1], 1U, color));
    FT_ASSERT_EQ(0x7f112233U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_normal_z)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    normal.z = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_diffuse(color, normal, 0U, lights, 2U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    lights[1] = {{0, 0, 1}, 0x112233U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, {0, 0, 1}, 0U, &lights[1], 1U, color));
    FT_ASSERT_EQ(0x7f112233U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_source_z)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[1].toward_light.z = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_diffuse(color, normal, 0U, lights, 2U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    lights[1] = {{0, 0, 1}, 0x112233U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, {0, 0, 1}, 0U, &lights[1], 1U, color));
    FT_ASSERT_EQ(0x7f112233U, color);
    return (1);
}
