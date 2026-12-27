#include "../test_internal.hpp"
#include "../../Modules/URI/uri.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

static int32_t uri_check_encoding(const uint8_t *input, ft_size_t size,
    ft_bool keep_slash, const char *expected, int32_t status)
{
    char *output = uri_percent_encode_component(input, size, keep_slash);
    const int32_t error = uri_get_error();
    ft_bool matches = output == ft_nullptr;
    if (expected != ft_nullptr)
        matches = output != ft_nullptr && ft_strcmp(output, expected) == 0;
    cma_free(output);
    FT_ASSERT_EQ(status, error);
    FT_ASSERT(matches);
    return (1);
}

static int32_t uri_check_decoding(const char *input, ft_size_t size, ft_bool report_size,
    const char *expected, ft_size_t length, int32_t status)
{
    ft_size_t actual = 97U;
    ft_size_t *destination = ft_nullptr;
    if (report_size)
        destination = &actual;
    uint8_t *output = uri_percent_decode_component(input, size, destination);
    const int32_t error = uri_get_error();
    ft_bool matches = output == ft_nullptr;
    if (expected != ft_nullptr)
        matches = output != ft_nullptr && std::memcmp(output, expected,
            FT_UINT64_TO_NATIVE_SIZE_CAST(length + 1U)) == 0;
    cma_free(output);
    FT_ASSERT_EQ(status, error);
    if (report_size)
        FT_ASSERT_EQ(length, actual);
    FT_ASSERT(matches);
    return (1);
}

// URI-O06
FT_TEST(test_uri_encode_keep_slash)
{
    const uint8_t bytes[] = {'a', '/', '?', '#'};
    return (uri_check_encoding(bytes, 4U,
        FT_TRUE, "a/%3F%23", FT_ERR_SUCCESS));
}

// URI-O07
FT_TEST(test_uri_encode_invalid_null)
{
    return (uri_check_encoding(ft_nullptr, 1U,
        FT_FALSE, ft_nullptr, FT_ERR_INVALID_ARGUMENT));
}

// URI-O08
FT_TEST(test_uri_encode_multiplication_limit)
{
    const uint8_t bytes[] = {'x'};
    return (uri_check_encoding(bytes, (FT_SYSTEM_SIZE_MAX - 1U) / 3U + 1U,
        FT_FALSE, ft_nullptr, FT_ERR_OUT_OF_RANGE));
}

// URI-CF02
FT_TEST(test_uri_encode_binary)
{
    const uint8_t bytes[] = {0U, 0xFFU, 'a'};
    return (uri_check_encoding(bytes, 3U,
        FT_FALSE, "%00%FFa", FT_ERR_SUCCESS));
}

// URI-CF03
FT_TEST(test_uri_encode_null_empty)
{
    return (uri_check_encoding(ft_nullptr, 0U,
        FT_FALSE, "", FT_ERR_SUCCESS));
}

// URI-CF04
FT_TEST(test_uri_encode_live_empty)
{
    const uint8_t bytes[] = {'x'};
    return (uri_check_encoding(bytes, 0U,
        FT_FALSE, "", FT_ERR_SUCCESS));
}

// URI-O10
FT_TEST(test_uri_decode_trailing_percent)
{
    return (uri_check_decoding("%", 1U, FT_TRUE,
        ft_nullptr, 0U, FT_ERR_INVALID_ARGUMENT));
}

// URI-O11
FT_TEST(test_uri_decode_short_escape)
{
    return (uri_check_decoding("%4", 2U, FT_TRUE,
        ft_nullptr, 0U, FT_ERR_INVALID_ARGUMENT));
}

// URI-O12
FT_TEST(test_uri_decode_high_nibble)
{
    return (uri_check_decoding("%Z1", 3U, FT_TRUE,
        ft_nullptr, 0U, FT_ERR_INVALID_ARGUMENT));
}

// URI-O13
FT_TEST(test_uri_decode_low_nibble)
{
    return (uri_check_decoding("%1Z", 3U, FT_TRUE,
        ft_nullptr, 0U, FT_ERR_INVALID_ARGUMENT));
}

// URI-O14
FT_TEST(test_uri_decode_escaped_zero)
{
    return (uri_check_decoding("%00", 3U, FT_TRUE,
        "\0", 1U, FT_ERR_SUCCESS));
}

// URI-O15
FT_TEST(test_uri_decode_invalid_null)
{
    return (uri_check_decoding(ft_nullptr, 1U, FT_TRUE,
        ft_nullptr, 0U, FT_ERR_INVALID_ARGUMENT));
}

// URI-O16
FT_TEST(test_uri_decode_oversized)
{
    return (uri_check_decoding("x", FT_SYSTEM_SIZE_MAX, FT_TRUE,
        ft_nullptr, 0U, FT_ERR_OUT_OF_RANGE));
}

// URI-CF01
FT_TEST(test_uri_decode_empty_without_size)
{
    return (uri_check_decoding("", 0U, FT_FALSE,
        "", 0U, FT_ERR_SUCCESS));
}

// URI-CF05
FT_TEST(test_uri_decode_null_empty)
{
    return (uri_check_decoding(ft_nullptr, 0U, FT_TRUE,
        "", 0U, FT_ERR_SUCCESS));
}

// URI-CF06
FT_TEST(test_uri_decode_escape_without_size)
{
    return (uri_check_decoding("%61", 3U, FT_FALSE,
        "a", 1U, FT_ERR_SUCCESS));
}

// URI-CF07
FT_TEST(test_uri_decode_literal_binary)
{
    return (uri_check_decoding("a\0+b", 4U, FT_TRUE,
        "a\0+b", 4U, FT_ERR_SUCCESS));
}
