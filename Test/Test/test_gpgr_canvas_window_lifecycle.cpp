#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_window.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include <memory>

FT_TEST(test_gpgr_canvas_window_size_fresh_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_window_size_failed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_window_size_destroyed_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_window_uses_composition_fresh_aborts)
{
    std::unique_ptr<ft_gpu_window> window(ft_gpu_window::create_for_canvas());
    FT_ASSERT(window);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)window->uses_composition();
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_window_uses_composition_destroyed_aborts)
{
    std::unique_ptr<ft_gpu_window> window(ft_gpu_window::create_for_canvas());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)window->uses_composition();
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_window_present_canvas_fresh_aborts)
{
    ft_gpu_canvas canvas;
    std::unique_ptr<ft_gpu_window> window(ft_gpu_window::create_for_canvas());
    FT_ASSERT(window);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)window->present_canvas(canvas);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_window_present_canvas_destroyed_aborts)
{
    ft_gpu_canvas canvas;
    std::unique_ptr<ft_gpu_window> window(ft_gpu_window::create_for_canvas());
    FT_ASSERT(window);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window->destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)window->present_canvas(canvas);
        return ;
    }));
    return (1);
}
