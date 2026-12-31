#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Lighting/lighting.hpp"
#include <limits>

FT_TEST(test_graphics_lighting_front)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 1U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    return (1);
}

FT_TEST(test_graphics_lighting_back)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    normal.z = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 1U, color));
    FT_ASSERT_EQ(0x7f000000U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_side)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    normal = {1, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 1U, color));
    FT_ASSERT_EQ(0x7f000000U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_angled)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    normal = {3, 0, 4};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 1U, color));
    FT_ASSERT_EQ(0x7fccccccU, color);
    return (1);
}

FT_TEST(test_graphics_lighting_quarter)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[0].intensity = 0.25;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 1U, color));
    FT_ASSERT_EQ(0x7f404040U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_half)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[0].intensity = 0.5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 1U, color));
    FT_ASSERT_EQ(0x7f808080U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_zero)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[0].intensity = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0x121314U, lights, 1U, color));
    FT_ASSERT_EQ(0x7f121314U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_blue)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[0].rgb = 0xff0000ffU;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 1U, color));
    FT_ASSERT_EQ(0x7f0000ffU, color);
    return (1);
}

FT_TEST(test_graphics_lighting_red_green)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[0].rgb = 0xff0000U;
    lights[1].rgb = 0x00ff00U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 2U, color));
    FT_ASSERT_EQ(0x7fffff00U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_ambient)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[0].rgb = 0x110011U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0xff111111U, lights, 1U, color));
    FT_ASSERT_EQ(0x7f221122U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_saturate)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[0].rgb = 0xff0011U;
    lights[1].rgb = 0x420044U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 2U, color));
    FT_ASSERT_EQ(0x7fff0055U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_huge)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    lights[0].intensity = std::numeric_limits<double>::max();
    lights[0].rgb = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 1U, color));
    FT_ASSERT_EQ(0x7f0000ffU, color);
    return (1);
}

FT_TEST(test_graphics_lighting_tiny)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    normal.z = std::numeric_limits<double>::denorm_min();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 1U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    return (1);
}

FT_TEST(test_graphics_lighting_normalize)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    normal = {1e308, 1e308, 1e308};
    lights[0].toward_light = normal;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 1U, color));
    FT_ASSERT_EQ(0x7fffffffU, color);
    return (1);
}

FT_TEST(test_graphics_lighting_modulate)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    color = 0x7f802010U;
    lights[0].intensity = 0.5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 1U, color));
    FT_ASSERT_EQ(0x7f401008U, color);
    return (1);
}

FT_TEST(test_graphics_lighting_reuse)
{
    ft_directional_light lights[] = {{{0, 0, 2}}, {{0, 0, 1}}};
    ft_render_position normal = {0, 0, 1};
    uint32_t color = 0x7fffffffU;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0x804020U, nullptr, 0U, color));
    FT_ASSERT_EQ(0x7f804020U, color);
    lights[0].rgb = 0x00ff00U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_diffuse(color, normal, 0U, lights, 1U, color));
    FT_ASSERT_EQ(0x7f004000U, color);
    return (1);
}
