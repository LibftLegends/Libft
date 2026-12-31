#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Parallax/parallax.hpp"
#include <limits>

FT_TEST(test_graphics_parallax_wrap)
{
    ft_parallax_layer layers[2] = {{{0, 0, 8, 8}, 0, 0}, {{8, 0, 8, 8}, 0.5, 1}};
    ft_sprite_instance output[8] = {};
    ft_size_t count = 42U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, parallax_build({-3, 10, 8, 8}, layers, 2U, output, 8U, count));
    FT_ASSERT_EQ(5U, count);
    FT_ASSERT_EQ(0, output[0].destination.x);
    FT_ASSERT_EQ(-6, output[1].destination.x);
    FT_ASSERT_EQ(-2, output[1].destination.y);
    FT_ASSERT_EQ(2, output[4].destination.x);
    FT_ASSERT_EQ(6, output[4].destination.y);
    return (1);
}

FT_TEST(test_graphics_parallax_exact)
{
    ft_parallax_layer layers[2] = {{{0, 0, 8, 8}, 0, 0}, {{8, 0, 8, 8}, 0.5, 1}};
    ft_sprite_instance output[8] = {};
    ft_size_t count = 42U;
    layers[1].origin = {4, 8};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, parallax_build({8, 8, 16, 16}, layers, 2U, output, 8U, count));
    FT_ASSERT_EQ(8U, count);
    FT_ASSERT_EQ(8, output[4].source.x);
    return (1);
}

FT_TEST(test_graphics_parallax_short)
{
    ft_parallax_layer layers[2] = {{{0, 0, 8, 8}, 0, 0}, {{8, 0, 8, 8}, 0.5, 1}};
    ft_sprite_instance output[8] = {};
    ft_size_t count = 42U;

    output[0].destination.x = 91;
    FT_ASSERT(parallax_build({0, 0, 8, 8}, layers, 2U, output, 1U, count) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, count);
    FT_ASSERT_EQ(91, output[0].destination.x);
    return (1);
}

FT_TEST(test_graphics_parallax_bad_tile)
{
    ft_parallax_layer layers[2] = {{{0, 0, 8, 8}, 0, 0}, {{8, 0, 8, 8}, 0.5, 1}};
    ft_sprite_instance output[8] = {};
    ft_size_t count = 42U;
    layers[1].source.width = 0;
    output[0].destination.x = 91;
    FT_ASSERT(parallax_build({0, 0, 8, 8}, layers, 2U, output, 8U, count) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, count);
    FT_ASSERT_EQ(91, output[0].destination.x);
    return (1);
}

FT_TEST(test_graphics_parallax_bad_rate)
{
    ft_parallax_layer layers[2] = {{{0, 0, 8, 8}, 0, 0}, {{8, 0, 8, 8}, 0.5, 1}};
    ft_sprite_instance output[8] = {};
    ft_size_t count = 42U;
    layers[1].factor_x = std::numeric_limits<double>::infinity();
    output[0].destination.x = 91;
    FT_ASSERT(parallax_build({0, 0, 8, 8}, layers, 2U, output, 8U, count) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, count);
    FT_ASSERT_EQ(91, output[0].destination.x);
    return (1);
}

FT_TEST(test_graphics_parallax_negative)
{
    ft_parallax_layer layers[2] = {{{0, 0, 8, 8}, 0, 0}, {{8, 0, 8, 8}, 0.5, 1}};
    ft_sprite_instance output[8] = {};
    ft_size_t count = 42U;
    layers[1].source.x = -1;
    output[0].destination.x = 91;
    FT_ASSERT(parallax_build({0, 0, 8, 8}, layers, 2U, output, 8U, count) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, count);
    FT_ASSERT_EQ(91, output[0].destination.x);
    return (1);
}
