#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"
#include "test_lifecycle_guard_fixture.hpp"

FT_TEST(test_gpgr_canvas_resize_fresh_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.resize({1, 1});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_resize_failed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.resize({1, 1});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_resize_destroyed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.resize({1, 1});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_clear_fresh_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.clear(0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_clear_failed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.clear(0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_clear_destroyed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.clear(0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_upload_fresh_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.upload({});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_upload_failed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.upload({});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_upload_destroyed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.upload({});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_draw_fresh_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.draw(nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_draw_failed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.draw(nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_draw_destroyed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.draw(nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_capture_fresh_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.capture(nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_capture_failed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.capture(nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_capture_destroyed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.capture(nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_present_fresh_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.present({1, 1});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_present_failed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.present({1, 1});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_present_destroyed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.present({1, 1});
        return ;
    }));
    return (1);
}
