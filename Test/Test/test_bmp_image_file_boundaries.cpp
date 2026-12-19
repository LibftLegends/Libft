#include "test_bmp_image_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include <string>

#ifdef LIBFT_TEST_BUILD

template <typename Operation>
static int32_t check_bmp_denial(ft_size_t size, Operation operation)
{
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = operation();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(size, controller.denied_size);
    return (1);
}

FT_TEST(test_bmp_allocation_denied_decode)
{
    bmp_image image;
    uint8_t data[58];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[2] = 58;
    data[18] = 1;
    data[34] = 4;
    data[57] = 0;

    FT_ASSERT_EQ(1, check_bmp_denial(4, [&]()
    {
        return (image.initialize(data, 58));
    }));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, image.get_error());
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize(data, 58));
    FT_ASSERT_EQ(4U, image.pixel_size());
    return (1);
}

FT_TEST(test_bmp_allocation_denied_rgb)
{
    bmp_image image;

    FT_ASSERT_EQ(1, check_bmp_denial(16, [&]()
    {
        return (image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    }));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, image.get_error());
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    FT_ASSERT_EQ(16U, image.pixel_size());
    return (1);
}

FT_TEST(test_bmp_allocation_denied_crop)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(1, check_bmp_denial(8, [&]()
    {
        return (image.crop(1, 0, 1, 2));
    }));
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.crop(1, 0, 1, 2));
    FT_ASSERT_EQ(8U, image.pixel_size());
    return (1);
}

FT_TEST(test_bmp_allocation_denied_resize)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(1, check_bmp_denial(60, [&]()
    {
        return (image.resize_nearest(3, 5));
    }));
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.resize_nearest(3, 5));
    FT_ASSERT_EQ(60U, image.pixel_size());
    return (1);
}

FT_TEST(test_bmp_allocation_denied_save)
{
    bmp_image image;
    ft_string contents;
    char path[512];

    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, "old", 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, contents.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 1, 1, FT_TRUE));
    const uint8_t *pixels = image.data();
    const int32_t checked = check_bmp_denial(58, [&]()
    {
        return (image.save(path));
    });
    const int32_t status = file_read_all(path, contents);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(1, checked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, std::strcmp("old", contents.c_str()));
    FT_ASSERT(image.data() == pixels);
    FT_ASSERT_EQ(0, std::memcmp(BMP_TEST_RGBA, pixels, 4));
    return (1);
}

FT_TEST(test_bmp_path_load_null)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, image.initialize(static_cast<const char *>(ft_nullptr)));
    return (1);
}

FT_TEST(test_bmp_path_save_null)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, image.save(static_cast<const char *>(ft_nullptr)));
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_path_load_empty)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, image.initialize(""));
    return (1);
}

FT_TEST(test_bmp_path_save_empty)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, image.save(""));
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_path_missing_file)
{
    bmp_image image;
    char path[512];

    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, image.initialize(path));
    return (1);
}

FT_TEST(test_bmp_path_save_missing_parent)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(BMP_TEST_RGBA, 2, 2, FT_TRUE));
    const uint8_t *pixels = image.data();
    char path[512];

    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    const std::string destination = std::string(path) + "/result.bmp";
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, image.save(destination.c_str()));
    FT_ASSERT_EQ(1, check_bmp_pattern(image, pixels));
    return (1);
}

FT_TEST(test_bmp_path_load_limit_zero)
{
    bmp_image image;
    char path[512];

    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        file_write_all(path, reinterpret_cast<const char *>(BMP_TEST_FILE), 62));
    const int32_t status = image.initialize(path, 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, status);
    return (1);
}

FT_TEST(test_bmp_path_load_limit_too_large)
{
    bmp_image image;
    char path[512];

    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        file_write_all(path, reinterpret_cast<const char *>(BMP_TEST_FILE), 62));
    const int32_t status = image.initialize(path, BMP_HARD_MAX_FILE_SIZE + 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, status);
    return (1);
}

FT_TEST(test_bmp_path_load_limit_exact)
{
    bmp_image image;
    char path[512];

    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        file_write_all(path, reinterpret_cast<const char *>(BMP_TEST_FILE), 62));
    const int32_t status = image.initialize(path, 62);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(1, check_bmp_decoded(image));
    return (1);
}

FT_TEST(test_bmp_path_load_limit_one_short)
{
    bmp_image image;
    char path[512];

    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        file_write_all(path, reinterpret_cast<const char *>(BMP_TEST_FILE), 62));
    const int32_t status = image.initialize(path, 61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, status);
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_bmp_path_save_empty_image)
{
    bmp_image image;
    ft_string contents;
    char path[512];

    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, "old", 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, contents.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize());
    const int32_t status = image.save(path, 32);
    const int32_t read_status = file_read_all(path, contents);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status);
    FT_ASSERT_EQ(0, std::strcmp("old", contents.c_str()));
    return (1);
}

FT_TEST(test_bmp_path_save_unsupported_depth)
{
    bmp_image image;
    ft_string contents;
    char path[512];

    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, "old", 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, contents.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize(BMP_TEST_FILE, 62));
    const int32_t status = image.save(path, 8);
    const int32_t read_status = file_read_all(path, contents);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status);
    FT_ASSERT_EQ(0, std::strcmp("old", contents.c_str()));
    return (1);
}

FT_TEST(test_bmp_path_save_rgb24_round_trip)
{
    bmp_image image;
    bmp_image reloaded;
    const uint8_t pixels[] = {10, 20, 30, 7, 40, 50, 60, 12};
    char path[512];

    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(pixels, 2, 1, FT_TRUE));
    const int32_t status = image.save(path, BMP_BIT_DEPTH_RGB24);
    const int32_t read_status = reloaded.initialize(path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status);
    FT_ASSERT_EQ(1, check_bmp_decoded(reloaded));
    FT_ASSERT_EQ(0, std::memcmp(image.data(), pixels, sizeof(pixels)));
    return (1);
}
#endif
