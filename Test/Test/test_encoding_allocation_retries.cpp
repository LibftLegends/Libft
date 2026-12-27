#include "test_encoding_allocation_probe.hpp"

using encoding_decoder = uint8_t *(*)(const char *, ft_size_t, ft_size_t *);

template <typename Encode>
static int32_t encoding_check_encode_denial(Encode encode, ft_size_t bytes, const char *expected)
{
    encoding_probe probe;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        probe.memory, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(ft_nullptr, encode());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, encoding_get_error());
    FT_ASSERT(probe.released(1U, bytes));
    FT_ASSERT_EQ(bytes, probe.memory.denied_size);
    char *result = encode();
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_get_error());
    FT_ASSERT_EQ(0, ft_strcmp(result, expected));
    cma_free(result);
    FT_ASSERT(probe.released(2U, bytes));
    return (1);
}

static int32_t encoding_check_decode_denial(encoding_decoder decode, const char *input,
    ft_size_t bytes, const char *expected)
{
    encoding_probe probe;
    ft_size_t size = 51U;
    const ft_size_t length = ft_strlen_size_t(input);
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        probe.memory, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(ft_nullptr, decode(input, length, &size));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, encoding_get_error());
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT(probe.released(1U, bytes));
    FT_ASSERT_EQ(bytes, probe.memory.denied_size);
    uint8_t *result = decode(input, length, &size);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_get_error());
    FT_ASSERT_EQ(ft_strlen_size_t(expected), size);
    FT_ASSERT_EQ(0, ft_memcmp(expected, result, size));
    cma_free(result);
    FT_ASSERT(probe.released(2U, bytes));
    return (1);
}

// EN-M03a
FT_TEST(test_encoding_base64_encode_denied_retry)
{
    const uint8_t input_byte = 'f';
    return (encoding_check_encode_denial([&input_byte]()
    {
        return (encoding_base64_encode(&input_byte, 1U));
    }, 5U, "Zg=="));
}

// EN-M10a
FT_TEST(test_encoding_base64_decode_denied_retry)
{
    return (encoding_check_decode_denial(encoding_base64_decode, "Zg==", 4U, "f"));
}

// EN-M03b
FT_TEST(test_encoding_base64url_encode_denied_retry)
{
    const uint8_t input_byte = 'f';
    return (encoding_check_encode_denial([&input_byte]()
    {
        return (encoding_base64url_encode(&input_byte, 1U, FT_FALSE));
    }, 3U, "Zg"));
}

// EN-M10b
FT_TEST(test_encoding_base64url_decode_denied_retry)
{
    return (encoding_check_decode_denial(encoding_base64url_decode, "-_8=", 4U, "\xfb\xff"));
}

// EN-M28
FT_TEST(test_encoding_hex_encode_denied_retry)
{
    const uint8_t input_byte = 'f';
    return (encoding_check_encode_denial([&input_byte]()
    {
        return (encoding_hex_encode(&input_byte, 1U, FT_FALSE));
    }, 3U, "66"));
}

// EN-M34
FT_TEST(test_encoding_hex_decode_denied_retry)
{
    return (encoding_check_decode_denial(encoding_hex_decode, "66", 2U, "f"));
}

// EN-M37
FT_TEST(test_encoding_percent_encode_denied_retry)
{
    const uint8_t input_byte = ' ';
    return (encoding_check_encode_denial([&input_byte]()
    {
        return (encoding_percent_encode(&input_byte, 1U));
    }, 4U, "%20"));
}

// EN-M40
FT_TEST(test_encoding_percent_decode_denied_retry)
{
    return (encoding_check_decode_denial(encoding_percent_decode, "%20", 4U, " "));
}
