#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/PostProcessing/post_processing.hpp"

FT_TEST(test_graphics_post_processing_identity)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xffU, pixels[1] >> 24U);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80U, pixels[3] >> 24U);
    FT_ASSERT_EQ(1U, pixels[4] >> 24U);
    return (1);
}

FT_TEST(test_graphics_post_processing_swap)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix = {{{0, 0, 1, 0}, {0, 1, 0, 0}, {1, 0, 0, 0}}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00302010U, pixels[0]);
    FT_ASSERT_EQ(0xffU, pixels[1] >> 24U);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80U, pixels[3] >> 24U);
    FT_ASSERT_EQ(1U, pixels[4] >> 24U);
    return (1);
}

FT_TEST(test_graphics_post_processing_invert)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix = {{{-1, 0, 0, 255}, {0, -1, 0, 255}, {0, 0, -1, 255}}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00efdfcfU, pixels[0]);
    FT_ASSERT_EQ(0xffU, pixels[1] >> 24U);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80U, pixels[3] >> 24U);
    FT_ASSERT_EQ(1U, pixels[4] >> 24U);
    return (1);
}

FT_TEST(test_graphics_post_processing_gray)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix = {{{0.25, 0.5, 0.25, 0}, {0.25, 0.5, 0.25, 0}, {0.25, 0.5, 0.25, 0}}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00202020U, pixels[0]);
    FT_ASSERT_EQ(0xffU, pixels[1] >> 24U);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80U, pixels[3] >> 24U);
    FT_ASSERT_EQ(1U, pixels[4] >> 24U);
    return (1);
}

FT_TEST(test_graphics_post_processing_bias)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 0.5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00112030U, pixels[0]);
    FT_ASSERT_EQ(0xffU, pixels[1] >> 24U);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80U, pixels[3] >> 24U);
    FT_ASSERT_EQ(1U, pixels[4] >> 24U);
    return (1);
}

FT_TEST(test_graphics_post_processing_below)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[2][3] = 0.49;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xffU, pixels[1] >> 24U);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80U, pixels[3] >> 24U);
    FT_ASSERT_EQ(1U, pixels[4] >> 24U);
    return (1);
}

FT_TEST(test_graphics_post_processing_saturate)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][0] = 100;
    matrix.rows[1][1] = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00ff0030U, pixels[0]);
    FT_ASSERT_EQ(0xffU, pixels[1] >> 24U);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80U, pixels[3] >> 24U);
    FT_ASSERT_EQ(1U, pixels[4] >> 24U);
    return (1);
}

FT_TEST(test_graphics_post_processing_black)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix = {{{}, {}, {}}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00000000U, pixels[0]);
    FT_ASSERT_EQ(0xffU, pixels[1] >> 24U);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80U, pixels[3] >> 24U);
    FT_ASSERT_EQ(1U, pixels[4] >> 24U);
    return (1);
}

FT_TEST(test_graphics_post_processing_white)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix = {{{0, 0, 0, 255}, {0, 0, 0, 255}, {0, 0, 0, 255}}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00ffffffU, pixels[0]);
    FT_ASSERT_EQ(0xffU, pixels[1] >> 24U);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80U, pixels[3] >> 24U);
    FT_ASSERT_EQ(1U, pixels[4] >> 24U);
    return (1);
}

FT_TEST(test_graphics_post_processing_reuse)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[1][3] = 20;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x80124856U, pixels[3]);
    FT_ASSERT_EQ(0x010014ffU, pixels[4]);
    matrix.rows[1][3] = -20;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    return (1);
}

FT_TEST(test_graphics_post_processing_null)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(nullptr, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    return (1);
}

FT_TEST(test_graphics_post_processing_stride)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {2, 2}, 1U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    return (1);
}

FT_TEST(test_graphics_post_processing_short)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, 4U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    return (1);
}

FT_TEST(test_graphics_post_processing_span)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, SIZE_MAX, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    return (1);
}

FT_TEST(test_graphics_post_processing_width)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {-1, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    return (1);
}
