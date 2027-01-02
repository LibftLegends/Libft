#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"
#include "../../Modules/Backends/GPGR/gpgr_texture_internal.hpp"
#include "test_lifecycle_guard_fixture.hpp"

FT_TEST(test_gpgr_texture_fresh_and_repeat_destroy)
{
    ft_gpu_texture texture;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, texture._initialised_state);
    FT_ASSERT_EQ(0U, texture._image);
    FT_ASSERT_EQ(0U, texture._key.asset);
    FT_ASSERT_EQ(0U, texture._key.revision);
    FT_ASSERT_EQ(0, texture._size.width);
    FT_ASSERT_EQ(0, texture._size.height);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, texture._initialised_state);
    return (1);
}

FT_TEST(test_gpgr_texture_move_destroyed_and_self)
{
    ft_gpu_texture texture;
    ft_gpu_texture other;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.move(other));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, texture._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, other._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.move(texture));
    FT_ASSERT_EQ(0U, texture._image);
    return (1);
}

FT_TEST(test_gpgr_texture_rejects_null)
{
    ft_gpu_texture texture;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        texture.initialize({nullptr, 1U, {1, 1}, 1U}, {123U, 9U}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, texture._initialised_state);
    FT_ASSERT_EQ(0U, texture._image);
    FT_ASSERT_EQ(0U, texture._key.asset);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture.initialize({}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    return (1);
}

FT_TEST(test_gpgr_texture_rejects_width)
{
    ft_gpu_texture texture;
    const uint32_t pixel = 0U;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        texture.initialize({&pixel, 1U, {0, 1}, 1U}, {123U, 9U}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, texture._initialised_state);
    FT_ASSERT_EQ(0U, texture._image);
    FT_ASSERT_EQ(0U, texture._key.asset);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture.initialize({}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    return (1);
}

FT_TEST(test_gpgr_texture_rejects_height)
{
    ft_gpu_texture texture;
    const uint32_t pixel = 0U;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        texture.initialize({&pixel, 1U, {1, -1}, 1U}, {123U, 9U}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, texture._initialised_state);
    FT_ASSERT_EQ(0U, texture._image);
    FT_ASSERT_EQ(0U, texture._key.asset);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture.initialize({}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    return (1);
}

FT_TEST(test_gpgr_texture_rejects_stride)
{
    ft_gpu_texture texture;
    const uint32_t pixel = 0U;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        texture.initialize({&pixel, 1U, {2, 1}, 1U}, {123U, 9U}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, texture._initialised_state);
    FT_ASSERT_EQ(0U, texture._image);
    FT_ASSERT_EQ(0U, texture._key.asset);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture.initialize({}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    return (1);
}

FT_TEST(test_gpgr_texture_rejects_short)
{
    ft_gpu_texture texture;
    const uint32_t pixel = 0U;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        texture.initialize({&pixel, 1U, {1, 2}, 1U}, {123U, 9U}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, texture._initialised_state);
    FT_ASSERT_EQ(0U, texture._image);
    FT_ASSERT_EQ(0U, texture._key.asset);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture.initialize({}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    return (1);
}

FT_TEST(test_gpgr_texture_rejects_count)
{
    ft_gpu_texture texture;
    const uint32_t pixel = 0U;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        texture.initialize({&pixel, SIZE_MAX, {1, 1}, 1U}, {123U, 9U}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, texture._initialised_state);
    FT_ASSERT_EQ(0U, texture._image);
    FT_ASSERT_EQ(0U, texture._key.asset);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture.initialize({}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    return (1);
}

FT_TEST(test_gpgr_texture_rejects_gl_stride)
{
    ft_gpu_texture texture;
    const uint32_t pixel = 0U;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        texture.initialize({&pixel, 1U, {1, 1}, 2147483648U}, {123U, 9U}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, texture._initialised_state);
    FT_ASSERT_EQ(0U, texture._image);
    FT_ASSERT_EQ(0U, texture._key.asset);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture.initialize({}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    return (1);
}

FT_TEST(test_gpgr_texture_size_fresh_aborts)
{
    ft_gpu_texture texture;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)texture.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_texture_matches_fresh_aborts)
{
    ft_gpu_texture texture;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)texture.matches({});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_texture_refresh_fresh_aborts)
{
    ft_gpu_texture texture;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)texture.refresh({});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_texture_move_fresh_aborts)
{
    ft_gpu_texture texture;
    ft_gpu_texture target;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.move(texture);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_texture_self_move_fresh_aborts)
{
    ft_gpu_texture texture;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)texture.move(texture);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_texture_draw_fresh_aborts)
{
    ft_gpu_texture texture;
    ft_gpu_canvas canvas;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.draw(texture, nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_texture_size_destroyed_aborts)
{
    ft_gpu_texture texture;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)texture.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_texture_matches_destroyed_aborts)
{
    ft_gpu_texture texture;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)texture.matches({});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_texture_refresh_destroyed_aborts)
{
    ft_gpu_texture texture;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)texture.refresh({});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_texture_size_failed_aborts)
{
    ft_gpu_texture texture;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture.initialize({}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)texture.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_texture_matches_failed_aborts)
{
    ft_gpu_texture texture;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture.initialize({}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)texture.matches({});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_texture_refresh_failed_aborts)
{
    ft_gpu_texture texture;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture.initialize({}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)texture.refresh({});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_texture_initialize_active_aborts)
{
    ft_gpu_texture texture;

    texture._initialised_state = FT_CLASS_STATE_INITIALISED;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)texture.initialize({});
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    return (1);
}

FT_TEST(test_gpgr_canvas_no_context_preserves_destroyed_state)
{
    ft_gpu_canvas canvas;

    if (gpgr_has_current_context())
        return (1);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, canvas.initialize({1, 1}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, canvas._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    return (1);
}

FT_TEST(test_gpgr_texture_no_context_preserves_destroyed_state)
{
    ft_gpu_texture texture;
    const uint32_t pixel = 0xff123456U;

    if (gpgr_has_current_context())
        return (1);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, texture.initialize({&pixel, 1U, {1, 1}, 1U}));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, texture._initialised_state);
    FT_ASSERT_EQ(0U, texture._image);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture.destroy());
    return (1);
}
