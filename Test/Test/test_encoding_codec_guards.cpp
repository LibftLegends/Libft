#include "test_encoding_allocation_probe.hpp"

using encoding_decoder = uint8_t *(*)(const char *, ft_size_t, ft_size_t *);

static int32_t encoding_reject_decode(encoding_decoder decode, const char *input,
    ft_size_t length, int32_t error, ft_size_t bytes)
{
    encoding_probe probe;
    ft_size_t size = 43U;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, decode(input, length, &size));
    FT_ASSERT_EQ(error, encoding_get_error());
    FT_ASSERT_EQ(0U, size);
    if (bytes == 0U)
        FT_ASSERT(probe.released(0U));
    else
        FT_ASSERT(probe.released(1U, bytes));
    return (1);
}

static int32_t encoding_empty_text(char *result)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_get_error());
    FT_ASSERT(result && result[0] == '\0');
    cma_free(result);
    return (1);
}

static int32_t encoding_empty_decode(encoding_decoder decode)
{
    ft_size_t size = 47U;
    uint8_t *result = decode(ft_nullptr, 0U, &size);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_get_error());
    FT_ASSERT_EQ(0U, size);
    cma_free(result);
    return (1);
}

static int32_t encoding_omitted_size(encoding_decoder decode, const char *input)
{
    uint8_t *result = decode(input, ft_strlen_size_t(input), ft_nullptr);
    FT_ASSERT(result && result[0] == 'f');
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_get_error());
    cma_free(result);
    return (1);
}

// EN-M01a
FT_TEST(test_encoding_base64_encode_reject_null_span)
{
    encoding_probe probe;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, encoding_base64_encode(ft_nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT(probe.released(0U));
    return (1);
}

// EN-M02a
FT_TEST(test_encoding_base64_encode_size_overflow)
{
    encoding_probe probe;
    const uint8_t input_byte = 'a';
    const ft_size_t size = (FT_SYSTEM_SIZE_MAX / 4U) * 3U + 1U;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, encoding_base64_encode(&input_byte, size));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, encoding_get_error());
    FT_ASSERT(probe.released(0U));
    return (1);
}

// EN-M07a
FT_TEST(test_encoding_base64_decode_reject_null_span)
{
    return (encoding_reject_decode(encoding_base64_decode, ft_nullptr, 1U,
        FT_ERR_INVALID_ARGUMENT, 0U));
}

// EN-M08a
FT_TEST(test_encoding_base64_decode_reject_length)
{
    return (encoding_reject_decode(encoding_base64_decode, "A", 1U,
        FT_ERR_INVALID_ARGUMENT, 0U));
}

// ER-M01
FT_TEST(test_encoding_base64_encode_empty_null)
{
    return (encoding_empty_text(encoding_base64_encode(ft_nullptr, 0U)));
}

// ER-M06
FT_TEST(test_encoding_base64_decode_empty_null)
{
    return (encoding_empty_decode(encoding_base64_decode));
}

// ER-M11
FT_TEST(test_encoding_base64_decode_omitted_length)
{
    return (encoding_omitted_size(encoding_base64_decode, "Zg=="));
}

// EN-M01b
FT_TEST(test_encoding_base64url_encode_reject_null_span)
{
    encoding_probe probe;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, encoding_base64url_encode(ft_nullptr, 1U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT(probe.released(0U));
    return (1);
}

// EN-M02b
FT_TEST(test_encoding_base64url_encode_size_overflow)
{
    encoding_probe probe;
    const uint8_t input_byte = 'a';
    const ft_size_t size = (FT_SYSTEM_SIZE_MAX / 4U) * 3U + 1U;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, encoding_base64url_encode(&input_byte, size, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, encoding_get_error());
    FT_ASSERT(probe.released(0U));
    return (1);
}

// EN-M07b
FT_TEST(test_encoding_base64url_decode_reject_null_span)
{
    return (encoding_reject_decode(encoding_base64url_decode, ft_nullptr, 1U,
        FT_ERR_INVALID_ARGUMENT, 0U));
}

// EN-M08b
FT_TEST(test_encoding_base64url_decode_reject_length)
{
    return (encoding_reject_decode(encoding_base64url_decode, "A", 1U,
        FT_ERR_INVALID_ARGUMENT, 0U));
}

// ER-M02
FT_TEST(test_encoding_base64url_encode_empty_null)
{
    return (encoding_empty_text(encoding_base64url_encode(ft_nullptr, 0U, FT_FALSE)));
}

// ER-M07
FT_TEST(test_encoding_base64url_decode_empty_null)
{
    return (encoding_empty_decode(encoding_base64url_decode));
}

// ER-M12
FT_TEST(test_encoding_base64url_decode_omitted_length)
{
    return (encoding_omitted_size(encoding_base64url_decode, "Zg=="));
}

// EN-M26
FT_TEST(test_encoding_hex_encode_reject_null_span)
{
    encoding_probe probe;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, encoding_hex_encode(ft_nullptr, 1U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT(probe.released(0U));
    return (1);
}

// EN-M27
FT_TEST(test_encoding_hex_encode_size_overflow)
{
    encoding_probe probe;
    const uint8_t input_byte = 'a';
    const ft_size_t size = FT_SYSTEM_SIZE_MAX / 2U + 1U;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, encoding_hex_encode(&input_byte, size, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, encoding_get_error());
    FT_ASSERT(probe.released(0U));
    return (1);
}

// EN-M32
FT_TEST(test_encoding_hex_decode_reject_null_span)
{
    return (encoding_reject_decode(encoding_hex_decode, ft_nullptr, 1U,
        FT_ERR_INVALID_ARGUMENT, 0U));
}

// EN-M33
FT_TEST(test_encoding_hex_decode_reject_length)
{
    return (encoding_reject_decode(encoding_hex_decode, "A", 1U,
        FT_ERR_INVALID_ARGUMENT, 0U));
}

// ER-M04
FT_TEST(test_encoding_hex_encode_empty_null)
{
    return (encoding_empty_text(encoding_hex_encode(ft_nullptr, 0U, FT_FALSE)));
}

// ER-M09
FT_TEST(test_encoding_hex_decode_empty_null)
{
    return (encoding_empty_decode(encoding_hex_decode));
}

// ER-M14
FT_TEST(test_encoding_hex_decode_omitted_length)
{
    return (encoding_omitted_size(encoding_hex_decode, "66"));
}

// EN-M35
FT_TEST(test_encoding_percent_encode_reject_null_span)
{
    encoding_probe probe;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, encoding_percent_encode(ft_nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT(probe.released(0U));
    return (1);
}

// EN-M36
FT_TEST(test_encoding_percent_encode_size_overflow)
{
    encoding_probe probe;
    const uint8_t input_byte = 'a';
    const ft_size_t size = FT_SYSTEM_SIZE_MAX;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, encoding_percent_encode(&input_byte, size));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, encoding_get_error());
    FT_ASSERT(probe.released(0U));
    return (1);
}

// EN-M38
FT_TEST(test_encoding_percent_decode_reject_null_span)
{
    return (encoding_reject_decode(encoding_percent_decode, ft_nullptr, 1U,
        FT_ERR_INVALID_ARGUMENT, 0U));
}

// EN-M39
FT_TEST(test_encoding_percent_decode_reject_length)
{
    return (encoding_reject_decode(encoding_percent_decode, "A", FT_SYSTEM_SIZE_MAX,
        FT_ERR_OUT_OF_RANGE, 0U));
}

// ER-M05
FT_TEST(test_encoding_percent_encode_empty_null)
{
    return (encoding_empty_text(encoding_percent_encode(ft_nullptr, 0U)));
}

// ER-M10
FT_TEST(test_encoding_percent_decode_empty_null)
{
    return (encoding_empty_decode(encoding_percent_decode));
}

// ER-M15
FT_TEST(test_encoding_percent_decode_omitted_length)
{
    return (encoding_omitted_size(encoding_percent_decode, "%66"));
}

// EN-M09
FT_TEST(test_encoding_base64_invalid_ascii)
{
    return (encoding_reject_decode(encoding_base64_decode, "Z!AA", 4U,
        FT_ERR_INVALID_ARGUMENT, 0U));
}

// EN-M41
FT_TEST(test_encoding_percent_malformed_high)
{
    return (encoding_reject_decode(encoding_percent_decode, "x%G1", 4U,
        FT_ERR_INVALID_ARGUMENT, 5U));
}

// EHP-04
FT_TEST(test_encoding_hex_late_invalid)
{
    return (encoding_reject_decode(encoding_hex_decode, "4142G5", 6U,
        FT_ERR_INVALID_ARGUMENT, 4U));
}

// EHP-08
FT_TEST(test_encoding_percent_late_low)
{
    return (encoding_reject_decode(encoding_percent_decode, "x%41%2G", 7U,
        FT_ERR_INVALID_ARGUMENT, 8U));
}

// EHP-09
FT_TEST(test_encoding_percent_late_short)
{
    return (encoding_reject_decode(encoding_percent_decode, "x%4", 3U,
        FT_ERR_INVALID_ARGUMENT, 4U));
}
