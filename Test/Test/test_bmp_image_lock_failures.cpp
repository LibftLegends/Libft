#include "test_bmp_image_fixture.hpp"
#include "test_lifecycle_guard_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

template <typename Operation>
static int32_t check_bmp_moved_guard(Operation operation)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    bmp_image target;
    const pt_recursive_mutex *mutex = image._mutex;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(image));
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(mutex && image._mutex == mutex);
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const int32_t aborted = test_guard_abort([&]()
    {
        operation(image);
        return ;
    });
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(1, aborted);
    FT_ASSERT_EQ(1, check_bmp_pattern(target, pixels));
    return (1);
}

FT_TEST(test_bmp_lock_failure_encoded_size)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    ft_size_t size = 123;
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.encoded_size(24, &size);
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(123U, size);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.encoded_size(24, &size));
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_encoded_size)
{
    ft_size_t size = 123;
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.encoded_size(24, &size);
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_encode)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    ft_size_t size = 123;
    uint8_t buffer[70];
    std::memset(buffer, 0x5a, sizeof(buffer));
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.encode(buffer, sizeof(buffer), &size, 24);
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(0U, size);
    uint8_t expected[70];
    std::memset(expected, 0x5a, sizeof(expected));
    FT_ASSERT_EQ(0, std::memcmp(buffer, expected, sizeof(expected)));
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.encode(buffer, sizeof(buffer), &size, 24));
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_encode)
{
    ft_size_t size = 123;
    uint8_t buffer[70];
    std::memset(buffer, 0x5a, sizeof(buffer));
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.encode(buffer, sizeof(buffer), &size, 24);
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_save)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    char path[512];
    FT_ASSERT_EQ(1, bmp_temp_file(path));
    ft_string contents;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, contents.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, "old", 3));
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.save(path);
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    const int32_t read_status = file_read_all(path, contents);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status);
    FT_ASSERT_EQ(0, std::strcmp("old", contents.c_str()));
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_save)
{
    char path[512];
    FT_ASSERT_EQ(1, bmp_temp_file(path));
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.save(path);
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_fill)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.fill(2, 4, 6);
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.fill(2, 4, 6));
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_fill)
{
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.fill(2, 4, 6);
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_flip_horizontal)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.flip_horizontal();
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.flip_horizontal());
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_flip_horizontal)
{
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.flip_horizontal();
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_flip_vertical)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.flip_vertical();
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.flip_vertical());
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_flip_vertical)
{
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.flip_vertical();
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_grayscale)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.grayscale();
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.grayscale());
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_grayscale)
{
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.grayscale();
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_invert_colors)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.invert_colors();
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.invert_colors());
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_invert_colors)
{
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.invert_colors();
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_adjust_brightness)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.adjust_brightness(5);
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.adjust_brightness(5));
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_adjust_brightness)
{
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.adjust_brightness(5);
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_crop)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.crop(0, 0, 1, 1);
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.crop(0, 0, 1, 1));
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_crop)
{
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.crop(0, 0, 1, 1);
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_resize_nearest)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.resize_nearest(3, 2);
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.resize_nearest(3, 2));
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_resize_nearest)
{
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.resize_nearest(3, 2);
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_get_pixel)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    uint8_t channels[4] = {9, 8, 7, 6};
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.get_pixel(0, 0, channels, channels + 1, channels + 2, channels + 3);
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    const uint8_t expected[] = {9, 8, 7, 6};
    FT_ASSERT_EQ(0, std::memcmp(channels, expected, 4));
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.get_pixel(0, 0, channels, channels + 1, channels + 2, channels + 3));
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_get_pixel)
{
    uint8_t channels[4] = {9, 8, 7, 6};
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.get_pixel(0, 0, channels, channels + 1, channels + 2, channels + 3);
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_set_pixel)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.set_pixel(0, 0, 1, 2, 3);
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.set_pixel(0, 0, 1, 2, 3));
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_set_pixel)
{
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.set_pixel(0, 0, 1, 2, 3);
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_data)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.data();
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_data)
{
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.data();
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_width)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.width();
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(0U, result);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_width)
{
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.width();
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_height)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.height();
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(0U, result);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_height)
{
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.height();
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_lock_failure_pixel_size)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const auto result = image.pixel_size();
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(0U, result);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_moved_guard_before_lock_pixel_size)
{
    const int32_t checked = check_bmp_moved_guard([&](bmp_image &image)
    {
        (void)image.pixel_size();
        return ;
    });
    FT_ASSERT_EQ(1, checked);
    return (1);
}

FT_TEST(test_bmp_moved_retry_default)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    bmp_image target;
    const pt_recursive_mutex *mutex = image._mutex;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(image));
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(mutex && image._mutex == mutex);
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const int32_t status = image.initialize();
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(status, error);
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, check_bmp_pattern(target, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize());
    FT_ASSERT(image._mutex == mutex);
    FT_ASSERT_EQ(FT_TRUE, image.is_initialised());
    return (1);
}

FT_TEST(test_bmp_moved_retry_data)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    bmp_image target;
    const pt_recursive_mutex *mutex = image._mutex;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(image));
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(mutex && image._mutex == mutex);
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const int32_t status = image.initialize(BMP_TEST_FILE, 62);
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(status, error);
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, check_bmp_pattern(target, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize(BMP_TEST_FILE, 62));
    FT_ASSERT(image._mutex == mutex);
    FT_ASSERT_EQ(FT_TRUE, image.is_initialised());
    return (1);
}

FT_TEST(test_bmp_moved_retry_rgb)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.enable_thread_safety());
    const uint8_t *pixels = image.data();
    bmp_image target;
    const pt_recursive_mutex *mutex = image._mutex;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(image));
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(mutex && image._mutex == mutex);
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = image._mutex;
    const int32_t status = image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE);
    const int32_t error = image.get_error();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(status, error);
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(1, check_bmp_pattern(target, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT(image._mutex == mutex);
    FT_ASSERT_EQ(FT_TRUE, image.is_initialised());
    return (1);
}
#endif
