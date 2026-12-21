#include "test_bmp_image_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t check_bmp_rejected(const uint8_t *data, ft_size_t size,
    ft_size_t limit, int32_t expected)
{
    bmp_image image;

    FT_ASSERT_EQ(expected, image.initialize(data, size, limit));
    FT_ASSERT_EQ(expected, image.get_error());
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize(BMP_TEST_FILE, sizeof(BMP_TEST_FILE)));
    FT_ASSERT_EQ(1, check_bmp_decoded(image));
    return (1);
}

FT_TEST(test_bmp_decode_null)
{
    FT_ASSERT_EQ(1, check_bmp_rejected(ft_nullptr, 62, 62, FT_ERR_INVALID_POINTER));
    return (1);
}

FT_TEST(test_bmp_decode_short_header)
{
    FT_ASSERT_EQ(1, check_bmp_rejected(BMP_TEST_FILE, 53, 62, FT_ERR_OUT_OF_RANGE));
    return (1);
}

FT_TEST(test_bmp_decode_zero_limit)
{
    FT_ASSERT_EQ(1, check_bmp_rejected(BMP_TEST_FILE, 62, 0, FT_ERR_OUT_OF_RANGE));
    return (1);
}

FT_TEST(test_bmp_decode_first_signature)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[0] = 0;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_second_signature)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[1] = 0;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_dib_too_small)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[14] = 39;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_dib_overrun)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[14] = 49;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_offset_inside_header)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[10] = 53;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_offset_at_end)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[10] = 62;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_offset_past_end)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[10] = 63;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_width_zero)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[18] = 0;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_width_negative)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[18] = 255;
    data[19] = 255;
    data[20] = 255;
    data[21] = 255;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_height_zero)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[22] = 0;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_height_minimum)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[22] = 0;
    data[25] = 128;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_no_planes)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[26] = 0;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_multiple_planes)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[26] = 2;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_truncated_second_row)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[22] = 2;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 128,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_encoded_rows_limit)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[22] = 8;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_OUT_OF_RANGE));
    return (1);
}

FT_TEST(test_bmp_decode_decoded_width_limit)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[18] = 16;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_OUT_OF_RANGE));
    return (1);
}

FT_TEST(test_bmp_decode_decoded_height_limit)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[18] = 4;
    data[22] = 4;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_OUT_OF_RANGE));
    return (1);
}

FT_TEST(test_bmp_decode_unsupported_bits)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[28] = 16;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_compressed)
{
    uint8_t data[sizeof(BMP_TEST_FILE)];

    std::memcpy(data, BMP_TEST_FILE, sizeof(data));
    data[30] = 1;
    FT_ASSERT_EQ(1, check_bmp_rejected(data, sizeof(data), 62,
        FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_bmp_decode_exact_limit)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize(BMP_TEST_FILE, 62, 62));
    FT_ASSERT_EQ(1, check_bmp_decoded(image));
    return (1);
}

FT_TEST(test_bmp_rgb_height_over_limit)
{
    bmp_image image;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, image.initialize_rgb(BMP_TEST_RGBA, 2,
        BMP_HARD_MAX_FILE_SIZE / 8 + 1, FT_TRUE));
    FT_ASSERT_EQ(1, check_bmp_empty(image, FT_CLASS_STATE_DESTROYED));
    return (1);
}

FT_TEST(test_bmp_rgb_default_packing)
{
    bmp_image image;
    const uint8_t input[] = {10, 20, 30, 40, 50, 60};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize_rgb(input, 2, 1));
    FT_ASSERT_EQ(1, check_bmp_decoded(image));
    return (1);
}
#endif
