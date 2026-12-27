#include "test_encoding_allocation_probe.hpp"

using encoding_into = int32_t (*)(const uint8_t *, ft_size_t, ft_bool, char *, ft_size_t);

static int32_t encoding_check_into(encoding_into encode, const uint8_t *input,
    ft_size_t length, ft_bool flag, ft_size_t capacity, int32_t expected, const char *text)
{
    char output[] = "yyyyyX";
    char *destination = output;
    if (capacity == 0U)
    {
        destination = ft_nullptr;
        capacity = 5U;
    }
    encoding_probe probe;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(expected, encode(input, length, flag, destination, capacity));
    FT_ASSERT_EQ(expected, encoding_get_error());
    FT_ASSERT(probe.released(0U));
    FT_ASSERT_EQ('X', output[5]);
    if (expected == FT_ERR_SUCCESS)
    {
        FT_ASSERT_EQ(0, ft_memcmp(output, text, capacity));
        if (capacity == 1U)
            FT_ASSERT_EQ('y', output[1]);
    }
    else
        FT_ASSERT_EQ(0, ft_memcmp(output, "yyyyyX", sizeof(output)));
    return (1);
}

// EN-M04
FT_TEST(test_encoding_base64url_into_null_destination)
{
    const uint8_t bytes[] = {0xfbU, 0xffU};
    return (encoding_check_into(encoding_base64url_encode_into, bytes,
        2U, FT_FALSE, 0U,
        FT_ERR_INVALID_ARGUMENT, ft_nullptr));
}

// EN-M05
FT_TEST(test_encoding_base64url_into_invalid_span)
{
    return (encoding_check_into(encoding_base64url_encode_into, ft_nullptr,
        1U, FT_FALSE, 5U,
        FT_ERR_INVALID_ARGUMENT, ft_nullptr));
}

// EN-M06
FT_TEST(test_encoding_base64url_into_overflow)
{
    const uint8_t bytes[] = {0xfbU, 0xffU};
    return (encoding_check_into(encoding_base64url_encode_into, bytes,
        (FT_SYSTEM_SIZE_MAX / 4U) * 3U + 1U, FT_FALSE, 5U,
        FT_ERR_OUT_OF_RANGE, ft_nullptr));
}

// ER-M16
FT_TEST(test_encoding_base64url_into_empty_null)
{
    return (encoding_check_into(encoding_base64url_encode_into, ft_nullptr,
        0U, FT_FALSE, 1U,
        FT_ERR_SUCCESS, ""));
}

// EBF-M04
FT_TEST(test_encoding_base64url_into_exact_width)
{
    const uint8_t bytes[] = {0xfbU, 0xffU};
    return (encoding_check_into(encoding_base64url_encode_into, bytes,
        2U, FT_TRUE, 5U,
        FT_ERR_SUCCESS, "-_8="));
}

// EN-M30
FT_TEST(test_encoding_hex_into_null_destination)
{
    const uint8_t bytes[] = {0xabU, 0x05U};
    return (encoding_check_into(encoding_hex_encode_into, bytes,
        2U, FT_FALSE, 0U,
        FT_ERR_INVALID_ARGUMENT, ft_nullptr));
}

// EN-M29
FT_TEST(test_encoding_hex_into_invalid_span)
{
    return (encoding_check_into(encoding_hex_encode_into, ft_nullptr,
        1U, FT_FALSE, 5U,
        FT_ERR_INVALID_ARGUMENT, ft_nullptr));
}

// EN-M31
FT_TEST(test_encoding_hex_into_overflow)
{
    const uint8_t bytes[] = {0xabU, 0x05U};
    return (encoding_check_into(encoding_hex_encode_into, bytes,
        FT_SYSTEM_SIZE_MAX / 2U + 1U, FT_FALSE, 5U,
        FT_ERR_OUT_OF_RANGE, ft_nullptr));
}

// ER-M18
FT_TEST(test_encoding_hex_into_empty_null)
{
    return (encoding_check_into(encoding_hex_encode_into, ft_nullptr,
        0U, FT_FALSE, 1U,
        FT_ERR_SUCCESS, ""));
}

// EHP-02
FT_TEST(test_encoding_hex_into_exact_width)
{
    const uint8_t bytes[] = {0xabU, 0x05U};
    return (encoding_check_into(encoding_hex_encode_into, bytes,
        2U, FT_FALSE, 5U,
        FT_ERR_SUCCESS, "ab05"));
}

// EN-M11
FT_TEST(test_encoding_url_decode_into_null_size)
{
    encoding_probe probe;
    uint8_t output[] = {0xa1U, 0xb2U, 0xc3U};
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_base64url_decode_into(
        "Zg==", 4U, output, 2U, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(0xa1U, output[0]);
    FT_ASSERT_EQ(0xb2U, output[1]);
    FT_ASSERT_EQ(0xc3U, output[2]);
    FT_ASSERT(probe.released(0U));
    return (1);
}

// EN-M12
FT_TEST(test_encoding_url_decode_into_null_destination)
{
    encoding_probe probe;
    uint8_t output[] = {0xa1U, 0xb2U, 0xc3U};
    ft_size_t size = 51U;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_base64url_decode_into(
        "Zg==", 4U, ft_nullptr, 2U, &size));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(0xa1U, output[0]);
    FT_ASSERT_EQ(0xb2U, output[1]);
    FT_ASSERT_EQ(0xc3U, output[2]);
    FT_ASSERT(probe.released(0U));
    return (1);
}

// EN-M13
FT_TEST(test_encoding_url_decode_into_excess_padding)
{
    encoding_probe probe;
    uint8_t output[] = {0xa1U, 0xb2U, 0xc3U};
    ft_size_t size = 51U;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_base64url_decode_into(
        "==", 2U, output, 2U, &size));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(0xa1U, output[0]);
    FT_ASSERT_EQ(0xb2U, output[1]);
    FT_ASSERT_EQ(0xc3U, output[2]);
    FT_ASSERT(probe.released(0U));
    return (1);
}

// ER-M17
FT_TEST(test_encoding_url_decode_into_empty_null)
{
    encoding_probe probe;
    uint8_t output[] = {0xa1U, 0xb2U, 0xc3U};
    ft_size_t size = 51U;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_base64url_decode_into(
        ft_nullptr, 0U, output, 0U, &size));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_get_error());
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(0xa1U, output[0]);
    FT_ASSERT_EQ(0xb2U, output[1]);
    FT_ASSERT_EQ(0xc3U, output[2]);
    FT_ASSERT(probe.released(0U));
    return (1);
}

// ER-M19
FT_TEST(test_encoding_url_decode_into_invalid_span)
{
    encoding_probe probe;
    uint8_t output[] = {0xa1U, 0xb2U, 0xc3U};
    ft_size_t size = 51U;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_base64url_decode_into(
        ft_nullptr, 1U, output, 2U, &size));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(0xa1U, output[0]);
    FT_ASSERT_EQ(0xb2U, output[1]);
    FT_ASSERT_EQ(0xc3U, output[2]);
    FT_ASSERT(probe.released(0U));
    return (1);
}

// ER-M20
FT_TEST(test_encoding_url_decode_into_one_symbol)
{
    encoding_probe probe;
    uint8_t output[] = {0xa1U, 0xb2U, 0xc3U};
    ft_size_t size = 51U;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_base64url_decode_into(
        "A", 1U, output, 2U, &size));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(0xa1U, output[0]);
    FT_ASSERT_EQ(0xb2U, output[1]);
    FT_ASSERT_EQ(0xc3U, output[2]);
    FT_ASSERT(probe.released(0U));
    return (1);
}

// EBF-M05
FT_TEST(test_encoding_url_decode_into_exact_tail)
{
    encoding_probe probe;
    uint8_t output[] = {0xa1U, 0xb2U, 0xc3U};
    ft_size_t size = 51U;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_base64url_decode_into(
        "-_8", 3U, output, 2U, &size));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_get_error());
    FT_ASSERT_EQ(2U, size);
    FT_ASSERT_EQ(0xfbU, output[0]);
    FT_ASSERT_EQ(0xffU, output[1]);
    FT_ASSERT_EQ(0xc3U, output[2]);
    FT_ASSERT(probe.released(0U));
    return (1);
}

// EHP-10
FT_TEST(test_encoding_percent_allocation_exact_limit)
{
    ft_size_t size = 91U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_percent_allocation_size(
        FT_SYSTEM_SIZE_MAX - 3U, 1U, size));
    FT_ASSERT_EQ(FT_SYSTEM_SIZE_MAX, size);
    return (1);
}

// EHP-11
FT_TEST(test_encoding_percent_allocation_overflow)
{
    ft_size_t size = 91U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, encoding_percent_allocation_size(
        FT_SYSTEM_SIZE_MAX - 2U, 1U, size));
    FT_ASSERT_EQ(91U, size);
    return (1);
}
