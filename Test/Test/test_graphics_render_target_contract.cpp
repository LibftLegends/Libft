#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/RenderTarget/render_target.hpp"

FT_TEST(test_graphics_render_target_rescale_padding_and_alpha)
{
    const uint32_t pixels[] = {0x00112233U, 0x80445566U, 0U, 0xff778899U, 0xffaabbccU};
    uint32_t output[11] = {};
    const ft_sprite_view source = {pixels, 5U, {2, 2}, 3U};
    const ft_render_target target = {output, 11U, {3, 3}, 4U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, render_target_resolve(source, target));
    ft_size_t index = 0U;
    while (index < 11U)
    {
        if (index % 4U == 3U)
            FT_ASSERT_EQ(0U, output[index]);
        else
            FT_ASSERT_EQ(pixels[index / 8U * 3U + index % 4U / 2U], output[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_graphics_render_target_downscale_and_clamp)
{
    const uint32_t pixels[] = {0x80112233U, 0xffffffffU};
    uint32_t output = 0U;
    const ft_color_matrix matrix = {{{0, 0, 1, 0}, {0, 1, 0, -100}, {1, 0, 0, 255}}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render_target_resolve({pixels, 2U, {2, 1}, 2U},
        {&output, 1U, {1, 1}, 1U}, matrix));
    FT_ASSERT_EQ(0x803300ffU, output);
    return (1);
}

FT_TEST(test_graphics_render_target_overlap_both_directions)
{
    uint32_t pixels[] = {1U, 2U, 3U};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render_target_resolve({pixels, 2U, {2, 1}, 2U},
        {pixels + 1, 2U, {2, 1}, 2U}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render_target_resolve({pixels + 1, 2U, {2, 1}, 2U},
        {pixels, 2U, {2, 1}, 2U}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render_target_resolve({pixels, 1U, {1, 1}, 1U},
        {pixels, 1U, {1, 1}, 1U}));
    FT_ASSERT_EQ(2U, pixels[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render_target_resolve({pixels, 1U, {1, 1}, 1U},
        {pixels + 1, 1U, {1, 1}, 1U}));
    FT_ASSERT_EQ(1U, pixels[1]);
    return (1);
}

FT_TEST(test_graphics_render_target_matrix_errors_preserve_output)
{
    const uint32_t pixel = 0xfedcba98U;
    uint32_t output = 123U;
    ft_size_t index = 0U;
    while (index < 12U)
    {
        ft_color_matrix matrix = {};
        double &value = matrix.rows[index / 4U][index % 4U];
        value = std::numeric_limits<double>::quiet_NaN();
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render_target_resolve({&pixel, 1U, {1, 1}, 1U},
            {&output, 1U, {1, 1}, 1U}, matrix));
        value = std::numeric_limits<double>::infinity();
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render_target_validate_matrix(matrix));
        value = -std::numeric_limits<double>::max();
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render_target_resolve({&pixel, 1U, {1, 1}, 1U},
            {&output, 1U, {1, 1}, 1U}, matrix));
        FT_ASSERT_EQ(123U, output);
        ++index;
    }
    return (1);
}

FT_TEST(test_graphics_render_target_source_null)
{
    uint32_t pixel = 123U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render_target_resolve(
        {nullptr, 1U, {1, 1}, 1U}, {&pixel, 1U, {1, 1}, 1U}));
    FT_ASSERT_EQ(123U, pixel);
    return (1);
}

FT_TEST(test_graphics_render_target_source_width)
{
    uint32_t pixel = 123U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render_target_resolve(
        {&pixel, 1U, {0, 1}, 1U}, {&pixel, 1U, {1, 1}, 1U}));
    FT_ASSERT_EQ(123U, pixel);
    return (1);
}

FT_TEST(test_graphics_render_target_source_height)
{
    uint32_t pixel = 123U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render_target_resolve(
        {&pixel, 1U, {1, -2}, 1U}, {&pixel, 1U, {1, 1}, 1U}));
    FT_ASSERT_EQ(123U, pixel);
    return (1);
}

FT_TEST(test_graphics_render_target_source_stride)
{
    uint32_t pixel = 123U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render_target_resolve(
        {&pixel, 2U, {2, 1}, 1U}, {&pixel, 1U, {1, 1}, 1U}));
    FT_ASSERT_EQ(123U, pixel);
    return (1);
}

FT_TEST(test_graphics_render_target_source_short)
{
    uint32_t pixel = 123U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render_target_resolve(
        {&pixel, 1U, {1, 2}, 2U}, {&pixel, 1U, {1, 1}, 1U}));
    FT_ASSERT_EQ(123U, pixel);
    return (1);
}

FT_TEST(test_graphics_render_target_source_count)
{
    uint32_t pixel = 123U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render_target_resolve(
        {&pixel, SIZE_MAX, {1, 1}, 1U}, {&pixel, 1U, {1, 1}, 1U}));
    FT_ASSERT_EQ(123U, pixel);
    return (1);
}

FT_TEST(test_graphics_render_target_target_null)
{
    uint32_t pixel = 123U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render_target_resolve(
        {&pixel, 1U, {1, 1}, 1U}, {nullptr, 1U, {1, 1}, 1U}));
    FT_ASSERT_EQ(123U, pixel);
    return (1);
}

FT_TEST(test_graphics_render_target_target_width)
{
    uint32_t pixel = 123U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render_target_resolve(
        {&pixel, 1U, {1, 1}, 1U}, {&pixel, 1U, {0, 1}, 1U}));
    FT_ASSERT_EQ(123U, pixel);
    return (1);
}

FT_TEST(test_graphics_render_target_target_height)
{
    uint32_t pixel = 123U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render_target_resolve(
        {&pixel, 1U, {1, 1}, 1U}, {&pixel, 1U, {1, -2}, 1U}));
    FT_ASSERT_EQ(123U, pixel);
    return (1);
}

FT_TEST(test_graphics_render_target_target_stride)
{
    uint32_t pixel = 123U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render_target_resolve(
        {&pixel, 1U, {1, 1}, 1U}, {&pixel, 2U, {2, 1}, 1U}));
    FT_ASSERT_EQ(123U, pixel);
    return (1);
}

FT_TEST(test_graphics_render_target_target_short)
{
    uint32_t pixel = 123U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render_target_resolve(
        {&pixel, 1U, {1, 1}, 1U}, {&pixel, 1U, {1, 2}, 2U}));
    FT_ASSERT_EQ(123U, pixel);
    return (1);
}

FT_TEST(test_graphics_render_target_target_count)
{
    uint32_t pixel = 123U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render_target_resolve(
        {&pixel, 1U, {1, 1}, 1U}, {&pixel, SIZE_MAX, {1, 1}, 1U}));
    FT_ASSERT_EQ(123U, pixel);
    return (1);
}
