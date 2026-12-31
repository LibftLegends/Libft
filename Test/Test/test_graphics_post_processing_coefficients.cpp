#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/PostProcessing/post_processing.hpp"
#include <limits>

FT_TEST(test_graphics_post_processing_nan_0)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[0][0] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_overflow_0)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[0][0] = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_nan_1)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[0][1] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_overflow_1)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[0][1] = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_nan_2)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[0][2] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_overflow_2)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[0][2] = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_nan_3)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[0][3] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_overflow_3)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[0][3] = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_nan_4)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[1][0] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_overflow_4)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[1][0] = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_nan_5)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[1][1] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_overflow_5)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[1][1] = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_nan_6)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[1][2] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_overflow_6)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[1][2] = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_nan_7)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[1][3] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_overflow_7)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[1][3] = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_nan_8)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[2][0] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_overflow_8)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[2][0] = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_nan_9)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[2][1] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_overflow_9)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[2][1] = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_nan_10)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[2][2] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_overflow_10)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[2][2] = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_nan_11)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[2][3] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}

FT_TEST(test_graphics_post_processing_overflow_11)
{
    uint32_t pixels[] = {0x00102030U, 0xff110033U, 0xdecade00U, 0x80123456U, 0x010000ffU};
    ft_color_matrix matrix;

    matrix.rows[0][3] = 5;
    matrix.rows[2][3] = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00102030U, pixels[0]);
    FT_ASSERT_EQ(0xff110033U, pixels[1]);
    FT_ASSERT_EQ(0xdecade00U, pixels[2]);
    FT_ASSERT_EQ(0x80123456U, pixels[3]);
    FT_ASSERT_EQ(0x010000ffU, pixels[4]);
    matrix = {};
    matrix.rows[0][3] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, post_process_color(pixels, 5U, {2, 2}, 3U, matrix));
    FT_ASSERT_EQ(0x00152030U, pixels[0]);
    return (1);
}
