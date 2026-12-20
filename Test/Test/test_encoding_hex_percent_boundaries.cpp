#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Encoding/encoding.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CMA/cma_internal.hpp"

FT_TEST(test_encoding_hex_percent_ehp_01_hex_encode)
{
    const uint8_t input[] = {0xAB, 0x05};
    char *result = encoding_hex_encode(input, 2, FT_FALSE);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_strcmp(result, "ab05");
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, difference);
    return (1);
}

FT_TEST(test_encoding_hex_percent_ehp_03_hex_decode)
{
    ft_size_t length = 99;
    uint8_t *result = encoding_hex_decode("aB0f", 4, &length);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_memcmp(result, "\xAB\x0F", 2);
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(2U, length);
    FT_ASSERT_EQ(0, difference);
    return (1);
}

FT_TEST(test_encoding_hex_percent_ehp_05_percent_encode)
{
    const uint8_t input[] = "AZaz09-._~";
    char *result = encoding_percent_encode(input, sizeof(input) - 1);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_strcmp(result, "AZaz09-._~");
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, difference);
    return (1);
}

FT_TEST(test_encoding_hex_percent_ehp_06_percent_encode)
{
    const uint8_t input[] = {0x00, 0xFF, '%', '+'};
    char *result = encoding_percent_encode(input, sizeof(input));
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_strcmp(result, "%00%FF%25%2B");
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, difference);
    return (1);
}

FT_TEST(test_encoding_hex_percent_ehp_07_percent_decode)
{
    ft_size_t length = 99;
    uint8_t *result = encoding_percent_decode("a+\0b", 4, &length);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_memcmp(result, "a+\0b", 4);
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(4U, length);
    FT_ASSERT_EQ(0, difference);
    return (1);
}
