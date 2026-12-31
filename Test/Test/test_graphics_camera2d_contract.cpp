#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Camera2D/camera2d.hpp"
#include <limits>

FT_TEST(test_graphics_camera2d_follow)
{
    ft_camera2d camera = {{-10, -5, 110, 65}, {20, 10}, 0, 0};
    ft_render_rect view = {9, 8, 7, 6};
    camera.follow = 0.5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, camera2d_step(camera, 40, 25, view));
    FT_ASSERT_EQ(15, view.x);
    FT_ASSERT_EQ(10, view.y);
    FT_ASSERT_EQ(20, view.width);
    FT_ASSERT_EQ(10, view.height);
    return (1);
}

FT_TEST(test_graphics_camera2d_limits)
{
    ft_camera2d camera = {{-10, -5, 110, 65}, {20, 10}, 0, 0};
    ft_render_rect view = {9, 8, 7, 6};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, camera2d_step(camera, -100, 999, view));
    FT_ASSERT_EQ(-10, view.x);
    FT_ASSERT_EQ(50, view.y);
    return (1);
}

FT_TEST(test_graphics_camera2d_shake)
{
    ft_camera2d camera = {{-10, -5, 110, 65}, {20, 10}, 0, 0};
    ft_render_rect view = {9, 8, 7, 6};
    camera.shake_ticks = 3U;
    camera.amplitude = 5U;
    ft_camera2d copy = camera;
    ft_render_rect other = {};
    int32_t index = 0;
    while (index++ < 4)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, camera2d_step(camera, 40, 25, view));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, camera2d_step(copy, 40, 25, other));
        FT_ASSERT_EQ(other.x, view.x);
        FT_ASSERT_EQ(other.y, view.y);
        FT_ASSERT(view.x >= 25 && view.x <= 35);
    }
    FT_ASSERT_EQ(30, view.x);
    FT_ASSERT_EQ(20, view.y);
    FT_ASSERT_EQ(0U, camera.shake_ticks);
    return (1);
}

FT_TEST(test_graphics_camera2d_bad_follow)
{
    ft_camera2d camera = {{-10, -5, 110, 65}, {20, 10}, 0, 0};
    ft_render_rect view = {9, 8, 7, 6};
    camera.follow = 1.1;
    camera.shake_ticks = 1U;
    FT_ASSERT(camera2d_step(camera, 10, 10, view) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(1U, camera.shake_ticks);
    FT_ASSERT_EQ(9, view.x);
    return (1);
}

FT_TEST(test_graphics_camera2d_invalid_position)
{
    ft_camera2d camera = {{-10, -5, 110, 65}, {20, 10}, 0, 0};
    ft_render_rect view = {9, 8, 7, 6};
    camera.x = std::numeric_limits<double>::quiet_NaN();
    camera.shake_ticks = 1U;
    FT_ASSERT(camera2d_step(camera, 10, 10, view) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(1U, camera.shake_ticks);
    FT_ASSERT_EQ(9, view.x);
    return (1);
}

FT_TEST(test_graphics_camera2d_too_large)
{
    ft_camera2d camera = {{-10, -5, 110, 65}, {20, 10}, 0, 0};
    ft_render_rect view = {9, 8, 7, 6};
    camera.viewport.height = 66;
    camera.shake_ticks = 1U;
    FT_ASSERT(camera2d_step(camera, 10, 10, view) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(1U, camera.shake_ticks);
    FT_ASSERT_EQ(9, view.x);
    return (1);
}

FT_TEST(test_graphics_camera2d_empty)
{
    ft_camera2d camera = {{-10, -5, 110, 65}, {20, 10}, 0, 0};
    ft_render_rect view = {9, 8, 7, 6};
    camera.viewport.width = 0;
    camera.shake_ticks = 1U;
    FT_ASSERT(camera2d_step(camera, 10, 10, view) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(1U, camera.shake_ticks);
    FT_ASSERT_EQ(9, view.x);
    return (1);
}

FT_TEST(test_graphics_camera2d_overflow)
{
    ft_camera2d camera = {{-10, -5, 110, 65}, {20, 10}, 0, 0};
    ft_render_rect view = {9, 8, 7, 6};
    camera.world.x = INT32_MAX;
    camera.shake_ticks = 1U;
    FT_ASSERT(camera2d_step(camera, 10, 10, view) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(1U, camera.shake_ticks);
    FT_ASSERT_EQ(9, view.x);
    return (1);
}

FT_TEST(test_graphics_camera2d_amplitude)
{
    ft_camera2d camera = {{-10, -5, 110, 65}, {20, 10}, 0, 0};
    ft_render_rect view = {9, 8, 7, 6};
    camera.amplitude = 65536U;
    camera.shake_ticks = 1U;
    FT_ASSERT(camera2d_step(camera, 10, 10, view) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(1U, camera.shake_ticks);
    FT_ASSERT_EQ(9, view.x);
    return (1);
}
