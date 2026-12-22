#include "test_bmp_image_fixture.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"

#ifdef LIBFT_TEST_BUILD

FT_TEST(test_bmp_image_default_fields)
{
    bmp_image image;

    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_UNINITIALISED));
    FT_ASSERT(image._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_bmp_image_destroy_fresh)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.destroy());
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_UNINITIALISED));
    FT_ASSERT(image._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_bmp_image_destroy_already_destroyed)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.destroy());
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(image._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_bmp_image_destroy_synchronized)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.destroy());
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(image._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_bmp_image_disable_without_mutex)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, image.is_thread_safe());
    return (1);
}

FT_TEST(test_bmp_image_error_live)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 0, 1, 2, 3));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.get_error());
    return (1);
}

FT_TEST(test_bmp_image_error_destroyed)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.get_error());
    return (1);
}

FT_TEST(test_bmp_image_error_live_text)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 0, 1, 2, 3));
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_OUT_OF_RANGE), image.get_error_str()));
    return (1);
}

FT_TEST(test_bmp_image_error_destroyed_text)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.destroy());
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_SUCCESS), image.get_error_str()));
    return (1);
}

FT_TEST(test_bmp_image_move_replaces_live)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    bmp_image target;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(BMP_TEST_FILE, 62));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(image));
    FT_ASSERT_EQ(1, check_bmp_pattern(target, pixels));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_bmp_image_reuse_moved_source)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    bmp_image target;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(image));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize(BMP_TEST_FILE, 62));
    FT_ASSERT_EQ(1, check_bmp_decoded(image));
    FT_ASSERT_EQ(FT_TRUE, image.is_thread_safe());
    FT_ASSERT_EQ(1, check_bmp_pattern(target, pixels));
    return (1);
}

FT_TEST(test_bmp_image_move_destroyed_source)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.destroy());
    bmp_image target;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(BMP_TEST_FILE, 62));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(image));
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, check_bmp_empty(target, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_bmp_image_self_move_clears_error)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 0, 1, 2, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.move(image));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.get_error());
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_TRUE, image.is_thread_safe());
    return (1);
}

FT_TEST(test_bmp_image_move_error_from_live)
{
    bmp_image image;
    bmp_image target;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(BMP_TEST_FILE, 62));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 0, 1, 2, 3));
    const int32_t saved = image.get_error();
    FT_ASSERT_NEQ(FT_ERR_SUCCESS, saved);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(image));
    FT_ASSERT_EQ(saved, target.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    return (1);
}

FT_TEST(test_bmp_image_move_error_from_destroyed)
{
    bmp_image image;
    bmp_image target;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(BMP_TEST_FILE, 62));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, image.initialize_rgb(ft_nullptr, 1, 1));
    const int32_t saved = image.get_error();
    FT_ASSERT_NEQ(FT_ERR_SUCCESS, saved);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(image));
    FT_ASSERT_EQ(saved, target.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    return (1);
}

FT_TEST(test_bmp_image_duplicate_initialization_file)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    char path[512];

    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path,
        reinterpret_cast<const char *>(BMP_TEST_FILE), 62));
    const int32_t aborted = test_guard_abort([&]()
    {
        (void)image.initialize(path);
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(1, aborted);
    return (1);
}

FT_TEST(test_bmp_image_duplicate_initialization_data)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const int32_t aborted = test_guard_abort([&]()
    {
        (void)image.initialize(BMP_TEST_FILE, 62);
        return ;
    });
    FT_ASSERT_EQ(1, aborted);
    return (1);
}

FT_TEST(test_bmp_image_mutex_denial_native)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const int32_t status = image.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT_EQ(FT_TRUE, consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(status, image.get_error());
    FT_ASSERT(image._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, image.is_thread_safe());
    return (1);
}

FT_TEST(test_bmp_image_mutex_denial_outer)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    cma_set_alloc_limit(1);
    const int32_t status = image.enable_thread_safety();
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(status, image.get_error());
    FT_ASSERT(image._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, image.is_thread_safe());
    return (1);
}

FT_TEST(test_bmp_image_constructor_preserves_peer_error)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 0, 1, 2, 3));
    bmp_image peer;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.get_error());
    return (1);
}

FT_TEST(test_bmp_image_destructor_preserves_error_fresh)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    test_cma_failure_controller controller;
    int32_t status = FT_ERR_SUCCESS;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    {
        bmp_image peer;
        (void)image.set_pixel(2, 0, 1, 2, 3);
    }
    const int32_t diagnostic = image.get_error();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, diagnostic);
    return (1);
}

FT_TEST(test_bmp_image_destructor_preserves_error_destroyed)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    test_cma_failure_controller controller;
    int32_t status = FT_ERR_SUCCESS;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    {
        bmp_image peer;

        status = peer.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE);
        if (status == FT_ERR_SUCCESS)
            status = peer.destroy();
        (void)image.set_pixel(2, 0, 1, 2, 3);
    }
    const int32_t diagnostic = image.get_error();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, diagnostic);
    return (1);
}

FT_TEST(test_bmp_image_destructor_preserves_error_populated)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    test_cma_failure_controller controller;
    int32_t status = FT_ERR_SUCCESS;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    {
        bmp_image peer;

        status = peer.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE);
        if (status == FT_ERR_SUCCESS)
            status = peer.enable_thread_safety();
        (void)image.set_pixel(2, 0, 1, 2, 3);
    }
    const int32_t diagnostic = image.get_error();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, diagnostic);
    return (1);
}

FT_TEST(test_bmp_image_destroy_resets_peer_error_destroyed)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    bmp_image peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.destroy());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 0, 1, 2, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.get_error());
    return (1);
}

FT_TEST(test_bmp_image_destroy_resets_peer_error_fresh)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    bmp_image peer;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 0, 1, 2, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.get_error());
    return (1);
}

FT_TEST(test_bmp_image_query_resets_error_width)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 0, 1, 2, 3));
    FT_ASSERT_EQ(2U, image.width());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.get_error());
    return (1);
}

FT_TEST(test_bmp_image_query_resets_error_height)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 0, 1, 2, 3));
    FT_ASSERT_EQ(2U, image.height());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.get_error());
    return (1);
}

FT_TEST(test_bmp_image_query_resets_error_data)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 0, 1, 2, 3));
    FT_ASSERT_EQ(pixels, image.data());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.get_error());
    return (1);
}

FT_TEST(test_bmp_image_query_resets_error_pixel_size)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 0, 1, 2, 3));
    FT_ASSERT_EQ(16U, image.pixel_size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.get_error());
    return (1);
}

FT_TEST(test_bmp_image_query_resets_error_is_initialised)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 0, 1, 2, 3));
    FT_ASSERT_EQ(FT_TRUE, image.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.get_error());
    return (1);
}

FT_TEST(test_bmp_image_query_resets_error_is_thread_safe)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 0, 1, 2, 3));
    FT_ASSERT_EQ(FT_TRUE, image.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.get_error());
    return (1);
}
#endif
