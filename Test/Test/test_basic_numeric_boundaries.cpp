#include "../test_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

// BNB-01
FT_TEST(test_basic_bnb_01_atol_maximum)
{
    FT_ASSERT_EQ(FT_LLONG_MAX, ft_atol("9223372036854775807"));
    return (1);
}

// BNB-02
FT_TEST(test_basic_bnb_02_atol_minimum)
{
    FT_ASSERT_EQ(FT_LLONG_MIN, ft_atol("-9223372036854775808"));
    return (1);
}

FT_TEST(test_basic_atol_positive_wrap)
{
    FT_ASSERT_EQ(FT_LLONG_MIN, ft_atol("9223372036854775808"));
    return (1);
}

FT_TEST(test_basic_atol_negative_wrap)
{
    FT_ASSERT_EQ(FT_LLONG_MAX, ft_atol("-9223372036854775809"));
    return (1);
}

FT_TEST(test_basic_atol_full_wrap)
{
    FT_ASSERT_EQ(0, ft_atol("18446744073709551616"));
    return (1);
}

// BNB-03
FT_TEST(test_basic_bnb_03_atol_sign_only)
{
    FT_ASSERT_EQ(0, ft_atol(" \t-"));
    return (1);
}

// BNB-04
FT_TEST(test_basic_bnb_04_atoi_full_wrap)
{
    FT_ASSERT_EQ(0, ft_atoi("4294967296"));
    return (1);
}

// BNB-05
FT_TEST(test_basic_bnb_05_strtol_decimal)
{
    const char input[] = "127!";
    char *end = ft_nullptr;
    FT_ASSERT_EQ(127, ft_strtol(input, &end, 0));
    FT_ASSERT(end == input + 3);
    return (1);
}

// BNB-06
FT_TEST(test_basic_bnb_06_strtoul_decimal)
{
    const char input[] = "127!";
    char *end = ft_nullptr;
    FT_ASSERT_EQ(127U, ft_strtoul(input, &end, 0));
    FT_ASSERT(end == input + 3);
    return (1);
}

// BNB-07
FT_TEST(test_basic_bnb_07_strtoul_octal)
{
    const char input[] = "017!";
    char *end = ft_nullptr;
    FT_ASSERT_EQ(15U, ft_strtoul(input, &end, 0));
    FT_ASSERT(end == input + 3);
    return (1);
}

// BNB-08
FT_TEST(test_basic_bnb_08_strtol_hex_overflow)
{
    const char input[] = "0x8000000000000000abc!";
    char *end = ft_nullptr;
    FT_ASSERT_EQ(FT_LLONG_MAX, ft_strtol(input, &end, 16));
    FT_ASSERT(end == input + 21);
    return (1);
}

// BNB-09
FT_TEST(test_basic_bnb_09_strtoul_negative_overflow)
{
    const char input[] = "-184467440737095516169!";
    char *end = ft_nullptr;
    FT_ASSERT_EQ(FT_ULLONG_MAX, ft_strtoul(input, &end, 10));
    FT_ASSERT(end == input + 22);
    return (1);
}

// BNB-10
FT_TEST(test_basic_bnb_10_strtoul_hex_prefix)
{
    const char input[] = "0xA3!";
    char *end = ft_nullptr;
    FT_ASSERT_EQ(163U, ft_strtoul(input, &end, 16));
    FT_ASSERT(end == input + 4);
    return (1);
}

// BNB-11
FT_TEST(test_basic_bnb_11_strtol_whitespace)
{
    const char input[] = " \t\n";
    char *end = ft_nullptr;
    FT_ASSERT_EQ(0, ft_strtol(input, &end, 10));
    FT_ASSERT(end == input);
    return (1);
}

// BNB-12
FT_TEST(test_basic_bnb_12_strtoul_whitespace)
{
    const char input[] = " \t\n";
    char *end = ft_nullptr;
    FT_ASSERT_EQ(0U, ft_strtoul(input, &end, 10));
    FT_ASSERT(end == input);
    return (1);
}

// BNB-13
FT_TEST(test_basic_bnb_13_validate_below_minimum)
{
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ft_validate_int("-2147483649"));
    return (1);
}

// BNB-14
FT_TEST(test_basic_bnb_14_validate_leading_zeroes)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_validate_int("0000000000042"));
    return (1);
}

// BNB-15
FT_TEST(test_basic_bnb_15_parse_uint32_plus)
{
    const char input[] = "+42!";
    uint32_t value = 91;
    char *end = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_parse_uint32(input, &end, &value));
    FT_ASSERT_EQ(42U, value);
    FT_ASSERT(end == input + 3);
    return (1);
}

// BNB-16
FT_TEST(test_basic_bnb_16_parse_uint32_sign_only)
{
    const char input[] = " \t+";
    uint32_t value = 91;
    char *end = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_parse_uint32(input, &end, &value));
    FT_ASSERT_EQ(91U, value);
    FT_ASSERT(end == input);
    return (1);
}

// BNB-17
FT_TEST(test_basic_bnb_17_parse_uint64_optional_end)
{
    const char input[] = "4294967296";
    uint64_t value = 91;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_parse_uint64(input, ft_nullptr, &value));
    FT_ASSERT_EQ(UINT64_C(4294967296), value);
    return (1);
}

// BNB-18
FT_TEST(test_basic_bnb_18_parse_int64_negative)
{
    const char input[] = "-745!";
    int64_t value = 91;
    char *end = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_parse_int64(input, &end, &value));
    FT_ASSERT_EQ(-745, value);
    FT_ASSERT(end == input + 4);
    return (1);
}

// BNB-19
FT_TEST(test_basic_bnb_19_parse_int64_sign_only)
{
    const char input[] = " \t-";
    int64_t value = 91;
    char *end = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_parse_int64(input, &end, &value));
    FT_ASSERT_EQ(91, value);
    FT_ASSERT(end == input);
    return (1);
}

// BNB-20
FT_TEST(test_basic_bnb_20_parse_int64_above_cutoff)
{
    const char input[] = "9223372036854775810!";
    int64_t value = 91;
    char *end = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ft_parse_int64(input, &end, &value));
    FT_ASSERT_EQ(91, value);
    FT_ASSERT(end == input + 18);
    return (1);
}

// BR-09
FT_TEST(test_basic_br_09_parse_uint32_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_parse_uint32("12", ft_nullptr, ft_nullptr));
    return (1);
}

// BR-12a
FT_TEST(test_basic_br_12a_parse_uint32_null_input)
{
    char sentinel = '!';
    char *end = &sentinel;
    uint32_t value = 42;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_parse_uint32(ft_nullptr, &end, &value));
    FT_ASSERT(end == &sentinel);
    FT_ASSERT_EQ(42, value);
    return (1);
}

// BR-10
FT_TEST(test_basic_br_10_parse_uint64_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_parse_uint64("12", ft_nullptr, ft_nullptr));
    return (1);
}

// BR-12b
FT_TEST(test_basic_br_12b_parse_uint64_null_input)
{
    char sentinel = '!';
    char *end = &sentinel;
    uint64_t value = 42;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_parse_uint64(ft_nullptr, &end, &value));
    FT_ASSERT(end == &sentinel);
    FT_ASSERT_EQ(42, value);
    return (1);
}

// BR-11
FT_TEST(test_basic_br_11_parse_int64_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_parse_int64("12", ft_nullptr, ft_nullptr));
    return (1);
}

// BR-12c
FT_TEST(test_basic_br_12c_parse_int64_null_input)
{
    char sentinel = '!';
    char *end = &sentinel;
    int64_t value = 42;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_parse_int64(ft_nullptr, &end, &value));
    FT_ASSERT(end == &sentinel);
    FT_ASSERT_EQ(42, value);
    return (1);
}

// BTXT-12
FT_TEST(test_basic_btxt_12_strtol_invalid_octal_digit)
{
    const char input[] = "09";
    char *end = ft_nullptr;
    FT_ASSERT_EQ(0, ft_strtol(input, &end, 0));
    FT_ASSERT(end == input + 1);
    return (1);
}

// BTXT-13
FT_TEST(test_basic_btxt_13_strtoul_invalid_octal_digit)
{
    const char input[] = "09";
    char *end = ft_nullptr;
    FT_ASSERT_EQ(0, ft_strtoul(input, &end, 0));
    FT_ASSERT(end == input + 1);
    return (1);
}

// BTXT-14
FT_TEST(test_basic_btxt_14_strtol_bare_hex_prefix)
{
    const char input[] = "0x";
    char *end = ft_nullptr;
    FT_ASSERT_EQ(0, ft_strtol(input, &end, 16));
    FT_ASSERT(end == input);
    return (1);
}

// BTXT-15
FT_TEST(test_basic_btxt_15_strtoul_bare_hex_prefix)
{
    const char input[] = "0x";
    char *end = ft_nullptr;
    FT_ASSERT_EQ(0, ft_strtoul(input, &end, 16));
    FT_ASSERT(end == input);
    return (1);
}

// BNUM-01
FT_TEST(test_basic_bnum_01_uint64_no_digits)
{
    const char input[] = " \t+!";
    char *end = ft_nullptr;
    uint64_t value = 77U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_parse_uint64(input, &end, &value));
    FT_ASSERT(end == input);
    FT_ASSERT_EQ(77U, value);
    return (1);
}
