#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Encoding/encoding.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CMA/cma_internal.hpp"

FT_TEST(test_encoding_base64_ebf_m01_base64_decode)
{
    ft_size_t length = 99;
    uint8_t *result = encoding_base64_decode("Zg", 2, &length);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_memcmp(result, "f", 1);
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(1U, length);
    FT_ASSERT_EQ(0, difference);
    return (1);
}

FT_TEST(test_encoding_base64_ebf_m02_base64_decode)
{
    ft_size_t length = 99;
    uint8_t *result = encoding_base64_decode("Zm8", 3, &length);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_memcmp(result, "fo", 2);
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(2U, length);
    FT_ASSERT_EQ(0, difference);
    return (1);
}

FT_TEST(test_encoding_base64_ebf_m03_base64url_decode)
{
    ft_size_t length = 99;
    uint8_t *result = encoding_base64url_decode("-_8=", 4, &length);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_memcmp(result, "\xFB\xFF", 2);
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(2U, length);
    FT_ASSERT_EQ(0, difference);
    return (1);
}

FT_TEST(test_encoding_base64_ebf_m06_base64url_encode)
{
    char *result = encoding_base64url_encode(ft_nullptr, 0, FT_TRUE);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_strcmp(result, "");
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, difference);
    return (1);
}
