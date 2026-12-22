#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Encoding/encoding.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CMA/cma_internal.hpp"

FT_TEST(test_encoding_base32_ebt_01_base32_decode)
{
    ft_size_t length = 99;
    uint8_t *result = encoding_base32_decode("MZXQ", 4, &length);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_memcmp(result, "fo", 2);
    const uint8_t terminator = result[2];
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(2U, length);
    FT_ASSERT_EQ(0, difference);
    FT_ASSERT_EQ(0U, terminator);
    return (1);
}

FT_TEST(test_encoding_base32_ebt_02_base32_decode)
{
    ft_size_t length = 99;
    uint8_t *result = encoding_base32_decode("MZXW6", 5, &length);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_memcmp(result, "foo", 3);
    const uint8_t terminator = result[3];
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(3U, length);
    FT_ASSERT_EQ(0, difference);
    FT_ASSERT_EQ(0U, terminator);
    return (1);
}

FT_TEST(test_encoding_base32_ebt_03_base32_decode)
{
    ft_size_t length = 99;
    uint8_t *result = encoding_base32_decode("MZXW6YQ", 7, &length);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_memcmp(result, "foob", 4);
    const uint8_t terminator = result[4];
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(4U, length);
    FT_ASSERT_EQ(0, difference);
    FT_ASSERT_EQ(0U, terminator);
    return (1);
}

FT_TEST(test_encoding_base32_en_m14_null_nonempty)
{
    FT_ASSERT(encoding_base32_encode(ft_nullptr, 1) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    return (1);
}

FT_TEST(test_encoding_base32_en_m15_size_overflow)
{
    const uint8_t sentinel = 7;

    FT_ASSERT(encoding_base32_encode(&sentinel, FT_SYSTEM_SIZE_MAX) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, encoding_get_error());
    return (1);
}

FT_TEST(test_encoding_base32_en_m16_encode_allocation_failure)
{
    const uint8_t input = 0x66;
    g_cma_malloc_failure_for_test = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1));
    void *result = encoding_base32_encode(&input, 1);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const int32_t status = encoding_get_error();
    const int32_t reset = cma_set_alloc_limit(0);
    g_cma_malloc_failure_for_test = {};
    const ft_bool rejected = result == ft_nullptr;
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT_EQ(FT_TRUE, rejected);
    FT_ASSERT_EQ(9U, failure.size);
    FT_ASSERT_EQ(1U, failure.allocation_limit);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT(failure.phase != ft_nullptr);
    FT_ASSERT_EQ(0, ft_strcmp("allocation limit", failure.phase));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    return (1);
}

FT_TEST(test_encoding_base32_en_m18_decode_allocation_failure)
{
    ft_size_t length = 99;
    g_cma_malloc_failure_for_test = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1));
    void *result = encoding_base32_decode("MY======", 8, &length);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const int32_t status = encoding_get_error();
    const int32_t reset = cma_set_alloc_limit(0);
    g_cma_malloc_failure_for_test = {};
    const ft_bool rejected = result == ft_nullptr;
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT_EQ(FT_TRUE, rejected);
    FT_ASSERT_EQ(6U, failure.size);
    FT_ASSERT_EQ(1U, failure.allocation_limit);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT(failure.phase != ft_nullptr);
    FT_ASSERT_EQ(0, ft_strcmp("allocation limit", failure.phase));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0U, length);
    return (1);
}

FT_TEST(test_encoding_base32_en_m17_decode_rejection)
{
    ft_size_t length = 99;

    FT_ASSERT(encoding_base32_decode(ft_nullptr, 1, &length) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(0U, length);
    return (1);
}

FT_TEST(test_encoding_base32_en_m19_decode_rejection)
{
    ft_size_t length = 99;

    FT_ASSERT(encoding_base32_decode("M=0=====", 8, &length) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(0U, length);
    return (1);
}

FT_TEST(test_encoding_base32_en_m20_decode_rejection)
{
    ft_size_t length = 99;

    FT_ASSERT(encoding_base32_decode("M=======", 8, &length) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(0U, length);
    return (1);
}

FT_TEST(test_encoding_base32_en_m21_decode_rejection)
{
    ft_size_t length = 99;

    FT_ASSERT(encoding_base32_decode("MY=====", 7, &length) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(0U, length);
    return (1);
}

FT_TEST(test_encoding_base32_en_m22_decode_rejection)
{
    ft_size_t length = 99;

    FT_ASSERT(encoding_base32_decode("MZXR====", 8, &length) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(0U, length);
    return (1);
}

FT_TEST(test_encoding_base32_en_m23_decode_rejection)
{
    ft_size_t length = 99;

    FT_ASSERT(encoding_base32_decode("MZXW7===", 8, &length) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(0U, length);
    return (1);
}

FT_TEST(test_encoding_base32_en_m24_decode_rejection)
{
    ft_size_t length = 99;

    FT_ASSERT(encoding_base32_decode("MZXW6YR", 7, &length) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(0U, length);
    return (1);
}

FT_TEST(test_encoding_base32_en_m25_decode_rejection)
{
    ft_size_t length = 99;

    FT_ASSERT(encoding_base32_decode("M", 1, &length) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(0U, length);
    return (1);
}

FT_TEST(test_encoding_base32_er_m03_base32_encode)
{
    char *result = encoding_base32_encode(ft_nullptr, 0);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_strcmp(result, "");
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, difference);
    return (1);
}

FT_TEST(test_encoding_base32_er_m08_base32_decode)
{
    ft_size_t length = 99;
    uint8_t *result = encoding_base32_decode(ft_nullptr, 0, &length);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_memcmp(result, "", 0);
    const uint8_t terminator = result[0];
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, length);
    FT_ASSERT_EQ(0, difference);
    FT_ASSERT_EQ(0U, terminator);
    return (1);
}

FT_TEST(test_encoding_base32_er_m13_base32_decode)
{
    uint8_t *result = encoding_base32_decode("MY======", 8, ft_nullptr);
    const int32_t status = encoding_get_error();

    FT_ASSERT(result != ft_nullptr);
    const int32_t difference = ft_memcmp(result, "f", 1);
    const uint8_t terminator = result[1];
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, difference);
    FT_ASSERT_EQ(0U, terminator);
    return (1);
}
