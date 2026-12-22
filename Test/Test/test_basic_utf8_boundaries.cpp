#include "../test_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/utf8.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include <cstring>

// BUB-01
FT_TEST(test_basic_bub_01_next_null_index)
{
    uint32_t scalar = 99U;
    ft_size_t length = 88U;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_utf8_next("a", 1,
        ft_nullptr, &scalar, &length));
    FT_ASSERT_EQ(99U, scalar);
    FT_ASSERT_EQ(88U, length);
    return (1);
}

// BUB-02
FT_TEST(test_basic_bub_02_next_null_scalar)
{
    ft_size_t index = 0U;
    ft_size_t length = 88U;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_utf8_next("a", 1,
        &index, ft_nullptr, &length));
    FT_ASSERT_EQ(0U, index);
    FT_ASSERT_EQ(88U, length);
    return (1);
}

// BUB-03
FT_TEST(test_basic_bub_03_next_past_end)
{
    ft_size_t index = 2U;
    uint32_t scalar = 99U;
    ft_size_t length = 88U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ft_utf8_next("a", 1,
        &index, &scalar, &length));
    FT_ASSERT_EQ(2U, index);
    FT_ASSERT_EQ(99U, scalar);
    FT_ASSERT_EQ(88U, length);
    return (1);
}

// BUB-04
FT_TEST(test_basic_bub_04_next_three_byte_minimum)
{
    ft_size_t index = 1U;
    uint32_t scalar = 99U;
    ft_size_t length = 88U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_next("a\xe0\xa0\x80", 4,
        &index, &scalar, &length));
    FT_ASSERT_EQ(4U, index);
    FT_ASSERT_EQ(0x800U, scalar);
    FT_ASSERT_EQ(3U, length);
    return (1);
}

// BUB-05
FT_TEST(test_basic_bub_05_next_embedded_nul)
{
    ft_size_t index = 0U;
    uint32_t scalar = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_next("\0a", 2,
        &index, &scalar, ft_nullptr));
    FT_ASSERT_EQ(1U, index);
    FT_ASSERT_EQ(0U, scalar);
    return (1);
}

// BUB-06
FT_TEST(test_basic_bub_06_next_maximum)
{
    ft_size_t index = 0U;
    uint32_t scalar = 99U;
    ft_size_t length = 88U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_next("\xf4\x8f\xbf\xbf", 4,
        &index, &scalar, &length));
    FT_ASSERT_EQ(4U, index);
    FT_ASSERT_EQ(0x10ffffU, scalar);
    FT_ASSERT_EQ(4U, length);
    return (1);
}

// BUB-07
FT_TEST(test_basic_bub_07_next_bad_continuation)
{
    ft_size_t index = 0U;
    uint32_t scalar = 99U;
    ft_size_t length = 88U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_utf8_next("\xe2!\x80", 3,
        &index, &scalar, &length));
    FT_ASSERT_EQ(0U, index);
    FT_ASSERT_EQ(99U, scalar);
    FT_ASSERT_EQ(88U, length);
    return (1);
}

// BUB-08
FT_TEST(test_basic_bub_08_next_overlong_four)
{
    ft_size_t index = 0U;
    uint32_t scalar = 99U;
    ft_size_t length = 88U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_utf8_next("\xf0\x8f\xbf\xbf", 4,
        &index, &scalar, &length));
    FT_ASSERT_EQ(0U, index);
    FT_ASSERT_EQ(99U, scalar);
    FT_ASSERT_EQ(88U, length);
    return (1);
}

// BUB-09
FT_TEST(test_basic_bub_09_next_bad_starter)
{
    ft_size_t index = 0U;
    uint32_t scalar = 99U;
    ft_size_t length = 88U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_utf8_next("\xff", 1,
        &index, &scalar, &length));
    FT_ASSERT_EQ(0U, index);
    FT_ASSERT_EQ(99U, scalar);
    FT_ASSERT_EQ(88U, length);
    return (1);
}

// BUB-10
FT_TEST(test_basic_bub_10_encode_u7f)
{
    char buffer[3];
    std::memset(buffer, '!', sizeof(buffer));
    ft_size_t length = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_encode(0x7fU, buffer, 2, &length));
    FT_ASSERT_EQ(1U, length);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "\x7f", 2));
    FT_ASSERT_EQ('!', buffer[2]);
    return (1);
}

// BUB-11
FT_TEST(test_basic_bub_11_encode_u80)
{
    char buffer[4];
    std::memset(buffer, '!', sizeof(buffer));
    ft_size_t length = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_encode(0x80U, buffer, 3, &length));
    FT_ASSERT_EQ(2U, length);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "\xc2\x80", 3));
    FT_ASSERT_EQ('!', buffer[3]);
    return (1);
}

// BUB-12
FT_TEST(test_basic_bub_12_encode_u7ff)
{
    char buffer[4];
    std::memset(buffer, '!', sizeof(buffer));
    ft_size_t length = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_encode(0x7ffU, buffer, 3, &length));
    FT_ASSERT_EQ(2U, length);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "\xdf\xbf", 3));
    FT_ASSERT_EQ('!', buffer[3]);
    return (1);
}

// BUB-13
FT_TEST(test_basic_bub_13_encode_u800)
{
    char buffer[5];
    std::memset(buffer, '!', sizeof(buffer));
    ft_size_t length = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_encode(0x800U, buffer, 4, &length));
    FT_ASSERT_EQ(3U, length);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "\xe0\xa0\x80", 4));
    FT_ASSERT_EQ('!', buffer[4]);
    return (1);
}

// BUB-14
FT_TEST(test_basic_bub_14_encode_u10000)
{
    char buffer[6];
    std::memset(buffer, '!', sizeof(buffer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_encode(0x10000U, buffer, 5, ft_nullptr));
    FT_ASSERT_EQ(0, std::memcmp(buffer, "\xf0\x90\x80\x80", 5));
    FT_ASSERT_EQ('!', buffer[5]);
    return (1);
}

// BUB-15
FT_TEST(test_basic_bub_15_encode_u10ffff)
{
    char buffer[6];
    std::memset(buffer, '!', sizeof(buffer));
    ft_size_t length = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_encode(0x10ffffU, buffer, 5, &length));
    FT_ASSERT_EQ(4U, length);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "\xf4\x8f\xbf\xbf", 5));
    FT_ASSERT_EQ('!', buffer[5]);
    return (1);
}

// BUB-32
FT_TEST(test_basic_bub_32_encode_u0)
{
    char buffer[3];
    std::memset(buffer, '!', sizeof(buffer));
    ft_size_t length = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_encode(0x0U, buffer, 2, &length));
    FT_ASSERT_EQ(1U, length);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "\x00", 2));
    FT_ASSERT_EQ('!', buffer[2]);
    return (1);
}

// BUB-16
FT_TEST(test_basic_bub_16_encode_null)
{
    ft_size_t length = 99U;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_utf8_encode('a', ft_nullptr, 2, &length));
    FT_ASSERT_EQ(99U, length);
    return (1);
}

// BUB-17
FT_TEST(test_basic_bub_17_encode_zero_capacity)
{
    ft_size_t length = 99U;
    char buffer[] = "!!";
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ft_utf8_encode('a', buffer, 0, &length));
    FT_ASSERT_EQ(99U, length);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "!!", sizeof(buffer)));
    return (1);
}

// BUB-18
FT_TEST(test_basic_bub_18_validate_null_empty)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_validate(ft_nullptr, 0));
    return (1);
}

// BUB-19
FT_TEST(test_basic_bub_19_validate_empty)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_validate("\xff", 0));
    return (1);
}

// BUB-20
FT_TEST(test_basic_bub_20_validate_after_nul)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_utf8_validate("a\0\xff", 3));
    return (1);
}

// BUB-21
FT_TEST(test_basic_bub_21_count_empty)
{
    ft_size_t count = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_count("", &count));
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// BUB-22
FT_TEST(test_basic_bub_22_count_terminated)
{
    ft_size_t count = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_utf8_count("ab\0\xff", &count));
    FT_ASSERT_EQ(2U, count);
    return (1);
}

// BUB-23
FT_TEST(test_basic_bub_23_count_invalid_suffix)
{
    ft_size_t count = 99U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_utf8_count("ab\xc2!", &count));
    FT_ASSERT_EQ(99U, count);
    return (1);
}

// BUB-24
FT_TEST(test_basic_bub_24_leading_range)
{
    FT_ASSERT_EQ(0, ft_utf8_is_leading_byte(0xc2 - 256));
    return (1);
}

// BUB-25
FT_TEST(test_basic_bub_25_leading_range)
{
    FT_ASSERT_EQ(0, ft_utf8_is_leading_byte(0xc2 + 256));
    return (1);
}

// BUB-26
FT_TEST(test_basic_bub_26_trailing_range)
{
    FT_ASSERT_EQ(0, ft_utf8_is_trailing_byte(0x80 - 256));
    return (1);
}

// BUB-27
FT_TEST(test_basic_bub_27_trailing_range)
{
    FT_ASSERT_EQ(0, ft_utf8_is_trailing_byte(0x80 + 256));
    return (1);
}

// BUB-28
FT_TEST(test_basic_bub_28_wide_empty)
{
    FT_ASSERT_EQ(0U, ft_wstrlen(L""));
    return (1);
}

// BUB-29
FT_TEST(test_basic_bub_29_wide_terminator)
{
    FT_ASSERT_EQ(1U, ft_wstrlen(L"a\0b"));
    return (1);
}

// BUB-30
FT_TEST(test_basic_bub_30_to_utf16_optional_length)
{
    char16_t *output = ft_utf8_to_utf16("\xf0\x9f\x99\x82", 4, ft_nullptr);
    FT_ASSERT(output != ft_nullptr);
    const ft_bool valid = output[0] == 0xd83d && output[1] == 0xde42 && output[2] == 0;
    cma_free(output);
    FT_ASSERT(valid);
    return (1);
}

// BUB-31
FT_TEST(test_basic_bub_31_to_utf32_optional_length)
{
    char32_t *output = ft_utf8_to_utf32("\xf0\x9f\x99\x82", 4, ft_nullptr);
    FT_ASSERT(output != ft_nullptr);
    const ft_bool valid = output[0] == 0x1f642 && output[1] == 0;
    cma_free(output);
    FT_ASSERT(valid);
    return (1);
}

// BTXT-03
FT_TEST(test_basic_btxt_03_isolated_continuation)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_utf8_validate("\x80", 1));
    return (1);
}

// BTXT-04
FT_TEST(test_basic_btxt_04_overlong_three)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_utf8_validate("\xe0\x80\x80", 3));
    return (1);
}

// BTXT-05
FT_TEST(test_basic_btxt_05_next_above_maximum)
{
    ft_size_t index = 0;
    ft_size_t length = 99;
    uint32_t scalar = 42;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        ft_utf8_next("\xf4\x90\x80\x80", 4, &index, &scalar, &length));
    FT_ASSERT_EQ(0, index);
    FT_ASSERT_EQ(99U, length);
    FT_ASSERT_EQ(42U, scalar);
    return (1);
}

// BR-13
FT_TEST(test_basic_br_13_next_at_end)
{
    ft_size_t index = 1;
    ft_size_t length = 99;
    uint32_t scalar = 42;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        ft_utf8_next("a", 1, &index, &scalar, &length));
    FT_ASSERT_EQ(1, index);
    FT_ASSERT_EQ(99U, length);
    FT_ASSERT_EQ(42U, scalar);
    return (1);
}

// BTXT-06
FT_TEST(test_basic_btxt_06_encode_above_maximum)
{
    char buffer[] = "abcd";
    ft_size_t length = 99;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        ft_utf8_encode(0x110000U, buffer, sizeof(buffer), &length));
    FT_ASSERT_EQ(0, std::memcmp(buffer, "abcd", sizeof(buffer)));
    FT_ASSERT_EQ(99U, length);
    return (1);
}

// BTXT-07
FT_TEST(test_basic_btxt_07_utf16_empty)
{
    ft_size_t length = 99;
    char16_t *output = ft_utf8_to_utf16("", 0, &length);
    FT_ASSERT(output != ft_nullptr);
    const ft_bool valid = length == 0U &&
        std::memcmp(output, u"", 1 * sizeof(*output)) == 0;
    cma_free(output);
    FT_ASSERT(valid);
    return (1);
}

// BTXT-09
FT_TEST(test_basic_btxt_09_utf16_embedded_nul)
{
    ft_size_t length = 99;
    char16_t *output = ft_utf8_to_utf16("a\0b", 3, &length);
    FT_ASSERT(output != ft_nullptr);
    const ft_bool valid = length == 3U &&
        std::memcmp(output, u"a\0b", 4 * sizeof(*output)) == 0;
    cma_free(output);
    FT_ASSERT(valid);
    return (1);
}

// BR-16a
FT_TEST(test_basic_br_16a_utf16_invalid_length)
{
    ft_size_t length = 99;
    char16_t *output = ft_utf8_to_utf16("\xff", 1, &length);
    FT_ASSERT(output == ft_nullptr);
    FT_ASSERT_EQ(0U, length);
    return (1);
}

// BTXT-08
FT_TEST(test_basic_btxt_08_utf32_empty)
{
    ft_size_t length = 99;
    char32_t *output = ft_utf8_to_utf32("", 0, &length);
    FT_ASSERT(output != ft_nullptr);
    const ft_bool valid = length == 0U &&
        std::memcmp(output, U"", 1 * sizeof(*output)) == 0;
    cma_free(output);
    FT_ASSERT(valid);
    return (1);
}

// BTXT-10
FT_TEST(test_basic_btxt_10_utf32_embedded_nul)
{
    ft_size_t length = 99;
    char32_t *output = ft_utf8_to_utf32("a\0b", 3, &length);
    FT_ASSERT(output != ft_nullptr);
    const ft_bool valid = length == 3U &&
        std::memcmp(output, U"a\0b", 4 * sizeof(*output)) == 0;
    cma_free(output);
    FT_ASSERT(valid);
    return (1);
}

// BR-16b
FT_TEST(test_basic_br_16b_utf32_invalid_length)
{
    ft_size_t length = 99;
    char32_t *output = ft_utf8_to_utf32("\xff", 1, &length);
    FT_ASSERT(output == ft_nullptr);
    FT_ASSERT_EQ(0U, length);
    return (1);
}

// BTXT-11
FT_TEST(test_basic_btxt_11_invalid_four_byte_prefix)
{
    FT_ASSERT_EQ(0, ft_utf8_is_leading_byte(0xf5));
    return (1);
}

// BR-14
FT_TEST(test_basic_br_14_count_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_utf8_count("a", ft_nullptr));
    return (1);
}

// FND-02a
FT_TEST(test_basic_fnd_02a_utf16_allocation_failure)
{
    ft_size_t length = 99U;
    cma_set_alloc_limit(1);
    char16_t *output = ft_utf8_to_utf16("abc", 3, &length);
    cma_set_alloc_limit(0);
    if (output != ft_nullptr)
        cma_free(output);
    FT_ASSERT(output == ft_nullptr);
    FT_ASSERT_EQ(0U, length);
    return (1);
}

// FND-02b
FT_TEST(test_basic_fnd_02b_utf32_allocation_failure)
{
    ft_size_t length = 99U;
    cma_set_alloc_limit(1);
    char32_t *output = ft_utf8_to_utf32("abc", 3, &length);
    cma_set_alloc_limit(0);
    if (output != ft_nullptr)
        cma_free(output);
    FT_ASSERT(output == ft_nullptr);
    FT_ASSERT_EQ(0U, length);
    return (1);
}
