#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"
#include "test_lifecycle_guard_fixture.hpp"

FT_TEST(test_gpgr_canvas_fresh)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_zero_width)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_negative_width)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({INT32_MIN, 1}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_zero_height)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({1, 0}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_negative_height)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({1, -1}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_destroy_fresh)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_destroy_failed)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_destroy_repeat)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_retry_failed)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_retry_destroyed)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_move_fresh)
{
    ft_gpu_canvas canvas;
    ft_gpu_canvas other;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)other.move(canvas);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_self_fresh)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.move(canvas);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_self_failed)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.move(canvas));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_self_destroyed)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.move(canvas));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_move_failed)
{
    ft_gpu_canvas canvas;
    ft_gpu_canvas other;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({0, 1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.move(canvas));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, other._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_move_destroyed)
{
    ft_gpu_canvas canvas;
    ft_gpu_canvas other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.move(canvas));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, other._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}

FT_TEST(test_gpgr_canvas_replace_destroyed)
{
    ft_gpu_canvas canvas;
    ft_gpu_canvas other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.move(canvas));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, other._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(0U, canvas._array);
    FT_ASSERT_EQ(0U, canvas._framebuffer);
    FT_ASSERT_EQ(0U, canvas._target);
    FT_ASSERT_EQ(0U, canvas._image);
    FT_ASSERT_EQ(0, canvas._size.width);
    FT_ASSERT_EQ(0, canvas._size.height);
    return (1);
}
