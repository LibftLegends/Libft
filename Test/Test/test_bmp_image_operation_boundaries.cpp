#include "test_bmp_image_fixture.hpp"
#include "test_cma_failure_injection.hpp"

#ifdef LIBFT_TEST_BUILD

FT_TEST(test_bmp_crop_rejects_zero_width)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.crop(0, 0, 0, 1));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.get_error());
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_crop_rejects_zero_height)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.crop(0, 0, 1, 0));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.get_error());
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_crop_rejects_origin_y)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.crop(0, 2, 1, 1));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.get_error());
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_crop_rejects_origin_x)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.crop(2, 0, 1, 1));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.get_error());
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_crop_rejects_width_overhang)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.crop(1, 0, 2, 1));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.get_error());
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_crop_rejects_height_overhang)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.crop(0, 1, 1, 2));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.get_error());
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_resize_zero_width)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = image.resize_nearest(0, 2);
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, status);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_resize_zero_height)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = image.resize_nearest(2, 0);
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, status);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_resize_above_limit)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = image.resize_nearest(2, BMP_HARD_MAX_FILE_SIZE / 8 + 1);
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, status);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_resize_unchanged)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = image.resize_nearest(2, 2);
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_empty_fill)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.fill(1, 2, 3));
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_INITIALISED));
    return (1);
}

FT_TEST(test_bmp_empty_flip_horizontal)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.flip_horizontal());
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_INITIALISED));
    return (1);
}

FT_TEST(test_bmp_empty_flip_vertical)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.flip_vertical());
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_INITIALISED));
    return (1);
}

FT_TEST(test_bmp_empty_grayscale)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.grayscale());
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_INITIALISED));
    return (1);
}

FT_TEST(test_bmp_empty_invert_colors)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.invert_colors());
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_INITIALISED));
    return (1);
}

FT_TEST(test_bmp_empty_adjust_brightness)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.adjust_brightness(21));
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_INITIALISED));
    return (1);
}

FT_TEST(test_bmp_fill_default_alpha)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.fill(1, 2, 3));
    const uint8_t expected[] = {1, 2, 3, 255};
    ft_size_t index = 0;
    while (index < sizeof(BMP_TEST_RGBA))
    {
        FT_ASSERT_EQ(0, std::memcmp(image.data() + index, expected, 4));
        index += 4;
    }
    return (1);
}

FT_TEST(test_bmp_set_pixel_default_alpha)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.set_pixel(1, 1, 7, 8, 9));
    const uint8_t expected[] = {7, 8, 9, 255};
    FT_ASSERT_EQ(0, std::memcmp(image.data(), BMP_TEST_RGBA, 12));
    FT_ASSERT_EQ(0, std::memcmp(image.data() + 12, expected, 4));
    return (1);
}

FT_TEST(test_bmp_set_pixel_preserves_image_x_limit)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(2, 1, 1, 2, 3, 4));
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_set_pixel_preserves_image_y_limit)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.set_pixel(1, 2, 1, 2, 3, 4));
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_get_pixel_no_red)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    uint8_t channels[] = {4, 5, 6, 7};
    const uint8_t expected[] = {4, 5, 6, 7};
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, image.get_pixel(0, 0,
        ft_nullptr, channels + 1, channels + 2, channels + 3));
    FT_ASSERT_EQ(0, std::memcmp(channels, expected, sizeof(expected)));
    return (1);
}

FT_TEST(test_bmp_get_pixel_no_green)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    uint8_t channels[] = {4, 5, 6, 7};
    const uint8_t expected[] = {4, 5, 6, 7};
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, image.get_pixel(0, 0,
        channels, ft_nullptr, channels + 2, channels + 3));
    FT_ASSERT_EQ(0, std::memcmp(channels, expected, sizeof(expected)));
    return (1);
}

FT_TEST(test_bmp_get_pixel_no_blue)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    uint8_t channels[] = {4, 5, 6, 7};
    const uint8_t expected[] = {4, 5, 6, 7};
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, image.get_pixel(0, 0,
        channels, channels + 1, ft_nullptr, channels + 3));
    FT_ASSERT_EQ(0, std::memcmp(channels, expected, sizeof(expected)));
    return (1);
}

FT_TEST(test_bmp_get_pixel_no_alpha)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    uint8_t channels[] = {4, 5, 6, 7};
    const uint8_t expected[] = {4, 5, 6, 7};
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, image.get_pixel(0, 0,
        channels, channels + 1, channels + 2, ft_nullptr));
    FT_ASSERT_EQ(0, std::memcmp(channels, expected, sizeof(expected)));
    return (1);
}

FT_TEST(test_bmp_odd_horizontal_flip)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 3, 1, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.flip_horizontal());
    FT_ASSERT_EQ(0, std::memcmp(image.data(), BMP_TEST_RGBA + 8, 4));
    FT_ASSERT_EQ(0, std::memcmp(image.data() + 4, BMP_TEST_RGBA + 4, 4));
    FT_ASSERT_EQ(0, std::memcmp(image.data() + 8, BMP_TEST_RGBA, 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.flip_horizontal());
    FT_ASSERT_EQ(0, std::memcmp(image.data(), BMP_TEST_RGBA, 12));
    return (1);
}

FT_TEST(test_bmp_odd_vertical_flip)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 1, 3, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.flip_vertical());
    FT_ASSERT_EQ(0, std::memcmp(image.data(), BMP_TEST_RGBA + 8, 4));
    FT_ASSERT_EQ(0, std::memcmp(image.data() + 4, BMP_TEST_RGBA + 4, 4));
    FT_ASSERT_EQ(0, std::memcmp(image.data() + 8, BMP_TEST_RGBA, 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.flip_vertical());
    FT_ASSERT_EQ(0, std::memcmp(image.data(), BMP_TEST_RGBA, 12));
    return (1);
}

FT_TEST(test_bmp_encoded_size_null_output)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, image.encoded_size(24, ft_nullptr));
    return (1);
}

FT_TEST(test_bmp_encoded_size_empty_image)
{
    bmp_image image;
    ft_size_t size = 123;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, image.encoded_size(24, &size));
    FT_ASSERT_EQ(0U, size);
    return (1);
}

FT_TEST(test_bmp_encode_untouched_short_24)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    ft_size_t written = 42;
    uint8_t buffer[76];
    uint8_t expected[76];

    std::memset(buffer, 0x5a, sizeof(buffer));
    std::memset(expected, 0x5a, sizeof(expected));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        image.encode(buffer, 69, &written, 24));
    FT_ASSERT_EQ(0U, written);
    FT_ASSERT_EQ(0, std::memcmp(buffer, expected, sizeof(expected)));
    return (1);
}

FT_TEST(test_bmp_encode_untouched_short_32)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    ft_size_t written = 42;
    uint8_t buffer[76];
    uint8_t expected[76];

    std::memset(buffer, 0x5a, sizeof(buffer));
    std::memset(expected, 0x5a, sizeof(expected));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        image.encode(buffer, 69, &written, 32));
    FT_ASSERT_EQ(0U, written);
    FT_ASSERT_EQ(0, std::memcmp(buffer, expected, sizeof(expected)));
    return (1);
}

FT_TEST(test_bmp_encode_untouched_unsupported)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    ft_size_t written = 42;
    uint8_t buffer[76];
    uint8_t expected[76];

    std::memset(buffer, 0x5a, sizeof(buffer));
    std::memset(expected, 0x5a, sizeof(expected));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        image.encode(buffer, 70, &written, 8));
    FT_ASSERT_EQ(0U, written);
    FT_ASSERT_EQ(0, std::memcmp(buffer, expected, sizeof(expected)));
    return (1);
}

FT_TEST(test_bmp_encode_untouched_empty)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize());
    ft_size_t written = 42;
    uint8_t buffer[76];
    uint8_t expected[76];

    std::memset(buffer, 0x5a, sizeof(buffer));
    std::memset(expected, 0x5a, sizeof(expected));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        image.encode(buffer, 70, &written, 24));
    FT_ASSERT_EQ(0U, written);
    FT_ASSERT_EQ(0, std::memcmp(buffer, expected, sizeof(expected)));
    return (1);
}
#endif
