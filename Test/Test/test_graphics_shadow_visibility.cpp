#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Shadow/shadow.hpp"

FT_TEST(test_graphics_shadow_empty)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    receiver = {0, 0, 9};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0, 0U, visibility));
    FT_ASSERT_DOUBLE_EQ(1.0 / 1.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_equal)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    receiver = {1, 1, 4};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0, 0U, visibility));
    FT_ASSERT_DOUBLE_EQ(1.0 / 1.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_behind)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    receiver = {1, 1, 5};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0, 0U, visibility));
    FT_ASSERT_DOUBLE_EQ(0.0 / 1.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_front)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    receiver = {1, 1, 3};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0, 0U, visibility));
    FT_ASSERT_DOUBLE_EQ(1.0 / 1.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_bias)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    receiver = {1, 1, 4.125};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0.125, 0U, visibility));
    FT_ASSERT_DOUBLE_EQ(1.0 / 1.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_insufficient)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    receiver = {1, 1, 4.25};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0.125, 0U, visibility));
    FT_ASSERT_DOUBLE_EQ(0.0 / 1.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_center)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    receiver = {1, 1, 5};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_corner)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    receiver = {0, 0, 5};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(1.0 / 4.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_edge)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    receiver = {1, 0, 5};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(2.0 / 6.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_last)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    receiver = {2.99, 2.99, 5};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(3.0 / 4.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_huge)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    receiver = {2, 2, 5};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0, UINT32_MAX, visibility));
    FT_ASSERT_DOUBLE_EQ(5.0 / 9.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_wide_bias)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    receiver = {1, 1, 10};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 10, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(1.0 / 1.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_half)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    receiver = {2, 0, 3};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0, 1U, visibility));
    FT_ASSERT_DOUBLE_EQ(2.0 / 4.0, visibility);
    return (1);
}

FT_TEST(test_graphics_shadow_reuse)
{
    double cells[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    ft_depth_buffer map = {cells, 9U};
    ft_render_size size = {3, 3};
    ft_camera_sample receiver = {1.5, 1.5, 5};
    double visibility = -1;

    cells[8] = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0, 0U, visibility));
    FT_ASSERT_DOUBLE_EQ(0, visibility);
    cells[4] = 0;
    FT_ASSERT_DOUBLE_EQ(0, visibility);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shadow_visibility(map, size, receiver, 0, 0U, visibility));
    FT_ASSERT_DOUBLE_EQ(1, visibility);
    return (1);
}
