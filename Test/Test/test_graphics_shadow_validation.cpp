#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Shadow/shadow.hpp"
#include <limits>

FT_TEST(test_graphics_shadow_missing)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    map.values = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_width)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    size.width = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_height)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    size.height = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_x_nan)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    receiver.x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_y_inf)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    receiver.y = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_depth_nan)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    receiver.depth = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_zero)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    receiver.depth = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_bias_negative)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    bias = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_bias_inf)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    bias = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_negative_cell)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    cells[8] = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_nan_cell)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    cells[8] = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_short)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    map.count = 8U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_span)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    map.count = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_left)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    receiver.x = -0.1;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_above)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    receiver.y = -0.1;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_right)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    receiver.x = 3;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_bottom)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    double bias = 0;
    receiver.y = 3;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, shadow_visibility(map, size, receiver, bias, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(-1, visibility);
    cells[8] = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility({cells, 9U}, {3, 3}, {1, 1, 5}, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}
