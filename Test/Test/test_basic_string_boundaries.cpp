#include "../test_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include <thread>

// BSB-01
FT_TEST(test_basic_bsb_01_strnstr_at_63)
{
    char input[67];
    std::memset(input, 'x', 63);
    std::memcpy(input + 63, "abc", 4);
    FT_ASSERT(ft_strnstr(input, "abc", 66) == input + 63);
    return (1);
}

// BSB-02
FT_TEST(test_basic_bsb_02_strnstr_at_64)
{
    char input[68];
    std::memset(input, 'x', 64);
    std::memcpy(input + 64, "abc", 4);
    FT_ASSERT(ft_strnstr(input, "abc", 67) == input + 64);
    return (1);
}

// BSB-03
FT_TEST(test_basic_bsb_03_strnstr_interior_nul)
{
    const char input[] = "ab\0xyz";
    FT_ASSERT(ft_strnstr(input, "xyz", 6) == ft_nullptr);
    return (1);
}

// BSB-04
FT_TEST(test_basic_bsb_04_strlcat_exact_fit)
{
    char output[] = "a\0xx!";
    FT_ASSERT_EQ(3U, ft_strlcat(output, "bc", 4));
    FT_ASSERT_EQ(0, std::memcmp(output, "abc\0!", sizeof(output)));
    return (1);
}

// BSB-05
FT_TEST(test_basic_bsb_05_strncpy_s_maximum)
{
    char output[4] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_strncpy_s(output, 4, "abc", FT_SYSTEM_SIZE_MAX));
    FT_ASSERT_EQ(0, std::memcmp(output, "abc", 4));
    return (1);
}

// BSB-06
FT_TEST(test_basic_bsb_06_strncpy_padding)
{
    char output[] = "xxx!";
    FT_ASSERT(ft_strncpy(output, "", 3) == output);
    FT_ASSERT_EQ(0, std::memcmp(output, "\0\0\0!", sizeof(output)));
    return (1);
}

// BSB-07
FT_TEST(test_basic_bsb_07_strcmp_interior_nul)
{
    const char left[] = "a\0x";
    const char right[] = "a\0y";
    FT_ASSERT_EQ(0, ft_strcmp(left, right));
    return (1);
}

// BSB-08
FT_TEST(test_basic_bsb_08_strchr_interior_nul)
{
    FT_ASSERT(ft_strchr("a\0x", 'x') == ft_nullptr);
    return (1);
}

// BSB-09
FT_TEST(test_basic_bsb_09_strrchr_interior_nul)
{
    char input[] = "ax\0x";
    FT_ASSERT(ft_strrchr(input, 'x') == input + 1);
    return (1);
}

// BSB-10
FT_TEST(test_basic_bsb_10_locale_environment)
{
    FT_ASSERT_EQ(0, ft_locale_compare("abc", "abc", ""));
    return (1);
}

// BSB-11
FT_TEST(test_basic_bsb_11_locale_empty_left)
{
    FT_ASSERT(ft_locale_compare("", "a", "C") < 0);
    return (1);
}

// BSB-12
FT_TEST(test_basic_bsb_12_strtok_fresh_thread)
{
    char sentinel = 0;
    char *token = &sentinel;
    std::thread worker([&token]()
    {
        token = ft_strtok(ft_nullptr, ",");
        return ;
    });
    worker.join();
    FT_ASSERT(token == ft_nullptr);
    return (1);
}

// BSB-13
FT_TEST(test_basic_bsb_13_strtok_reset)
{
    char original[] = "old,tail";
    char replacement[] = "new,last";
    FT_ASSERT(ft_strtok(original, ",") == original);
    FT_ASSERT(ft_strtok(replacement, ft_nullptr) == ft_nullptr);
    FT_ASSERT(ft_strtok(ft_nullptr, ",") == replacement);
    FT_ASSERT_EQ(0, std::memcmp(replacement, "new", 4));
    FT_ASSERT(ft_strtok(ft_nullptr, ",") == replacement + 4);
    return (1);
}

// BSB-14
FT_TEST(test_basic_bsb_14_to_upper_limit)
{
    char input[] = "z{";
    ft_to_upper(input);
    FT_ASSERT_EQ(0, std::memcmp(input, "Z{", sizeof(input)));
    return (1);
}

// BSB-15
FT_TEST(test_basic_bsb_15_to_lower_limit)
{
    char input[] = "Z[";
    ft_to_lower(input);
    FT_ASSERT_EQ(0, std::memcmp(input, "z[", sizeof(input)));
    return (1);
}

// BSB-16
FT_TEST(test_basic_bsb_16_isdigit_boundary)
{
    FT_ASSERT(ft_isdigit(':') == 0);
    return (1);
}

// BSB-17
FT_TEST(test_basic_bsb_17_isalpha_boundary)
{
    FT_ASSERT(ft_isalpha('A') != 0);
    return (1);
}

// BSB-18
FT_TEST(test_basic_bsb_18_isalpha_boundary)
{
    FT_ASSERT(ft_isalpha('z') != 0);
    return (1);
}

// BSB-19
FT_TEST(test_basic_bsb_19_isxdigit_boundary)
{
    FT_ASSERT(ft_isxdigit('G') == 0);
    return (1);
}

// BSB-20
FT_TEST(test_basic_bsb_20_iscntrl_boundary)
{
    FT_ASSERT(ft_iscntrl(126) == 0);
    return (1);
}

// BSB-21
FT_TEST(test_basic_bsb_21_isspace_boundary)
{
    FT_ASSERT(ft_isspace(0x120) == 0);
    return (1);
}

// BSB-22
FT_TEST(test_basic_bsb_22_isalnum_boundary)
{
    FT_ASSERT(ft_isalnum(0x135) == 0);
    return (1);
}

// BSB-23
FT_TEST(test_basic_bsb_23_strnlen_unterminated)
{
    const char input[] = {'a', 'b'};
    FT_ASSERT_EQ(sizeof(input), ft_strnlen(input, sizeof(input)));
    return (1);
}

// BSB-24
FT_TEST(test_basic_bsb_24_strncmp_unterminated)
{
    const char left[] = {'a', 'b'};
    const char right[] = {'a', 'b'};
    FT_ASSERT_EQ(0, ft_strncmp(left, right, sizeof(left)));
    return (1);
}

// BSB-25
FT_TEST(test_basic_bsb_25_strncasecmp_unterminated)
{
    const char left[] = {'a', 'b'};
    const char right[] = {'A', 'B'};
    FT_ASSERT_EQ(0, ft_strncasecmp(left, right, sizeof(left)));
    return (1);
}

// BR-01
FT_TEST(test_basic_br_01_strcasecmp_null_operand)
{
    FT_ASSERT_EQ(-1, ft_strcasecmp("a", ft_nullptr));
    return (1);
}

// BR-02
FT_TEST(test_basic_br_02_strncasecmp_null_operand)
{
    FT_ASSERT_EQ(0, ft_strncasecmp(ft_nullptr, ft_nullptr, 0));
    return (1);
}

// BR-03
FT_TEST(test_basic_br_03_strncasecmp_null_operand)
{
    FT_ASSERT_EQ(-1, ft_strncasecmp(ft_nullptr, "a", 1));
    return (1);
}

// BR-04
FT_TEST(test_basic_br_04_str_starts_with_null_operand)
{
    FT_ASSERT_EQ(0, ft_str_starts_with("a", ft_nullptr));
    return (1);
}

// BR-05
FT_TEST(test_basic_br_05_str_ends_with_null_operand)
{
    FT_ASSERT_EQ(0, ft_str_ends_with(ft_nullptr, "a"));
    return (1);
}

// BR-06
FT_TEST(test_basic_br_06_str_contains_null_operand)
{
    FT_ASSERT_EQ(0, ft_str_contains("a", ft_nullptr));
    return (1);
}

// BSC-01
FT_TEST(test_basic_bsc_01_strncpy_s_null_destination)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_strncpy_s(ft_nullptr, 4, "a", 1));
    return (1);
}

// BSC-02
FT_TEST(test_basic_bsc_02_strncat_s_null_destination)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_strncat_s(ft_nullptr, 4, "a", 1));
    return (1);
}

// BTXT-01
FT_TEST(test_basic_btxt_01_strcasecmp_unsigned_bytes)
{
    FT_ASSERT(ft_strcasecmp("a\x80", "A\x7f") > 0);
    return (1);
}

// BTXT-02
FT_TEST(test_basic_btxt_02_strncasecmp_unsigned_bytes)
{
    FT_ASSERT(ft_strncasecmp("a\x80", "A\x7f", 2) > 0);
    return (1);
}

// BTE-01
FT_TEST(test_basic_bte_01_trim_left_empty)
{
    char input[] = "\0!";
    FT_ASSERT(ft_strtrim_left_in_place(input) == input);
    FT_ASSERT_EQ(0, std::memcmp(input, "", sizeof("")));
    FT_ASSERT_EQ('!', input[sizeof(input) - 2]);
    return (1);
}

// BTE-02
FT_TEST(test_basic_bte_02_trim_right_empty)
{
    char input[] = "\0!";
    FT_ASSERT(ft_strtrim_right_in_place(input) == input);
    FT_ASSERT_EQ(0, std::memcmp(input, "", sizeof("")));
    FT_ASSERT_EQ('!', input[sizeof(input) - 2]);
    return (1);
}

// BTE-03
FT_TEST(test_basic_bte_03_trim_empty)
{
    char input[] = "\0!";
    FT_ASSERT(ft_strtrim_in_place(input) == input);
    FT_ASSERT_EQ(0, std::memcmp(input, "", sizeof("")));
    FT_ASSERT_EQ('!', input[sizeof(input) - 2]);
    return (1);
}

// BTE-04
FT_TEST(test_basic_bte_04_trim_left_whitespace)
{
    char input[] = " \t\r\n\v\f\0!";
    FT_ASSERT(ft_strtrim_left_in_place(input) == input);
    FT_ASSERT_EQ(0, std::memcmp(input, "", sizeof("")));
    FT_ASSERT_EQ('!', input[sizeof(input) - 2]);
    return (1);
}

// BTE-05
FT_TEST(test_basic_bte_05_trim_right_whitespace)
{
    char input[] = " \t\r\n\v\f\0!";
    FT_ASSERT(ft_strtrim_right_in_place(input) == input);
    FT_ASSERT_EQ(0, std::memcmp(input, "", sizeof("")));
    FT_ASSERT_EQ('!', input[sizeof(input) - 2]);
    return (1);
}

// BTE-06
FT_TEST(test_basic_bte_06_trim_whitespace)
{
    char input[] = " \t\r\n\v\f\0!";
    FT_ASSERT(ft_strtrim_in_place(input) == input);
    FT_ASSERT_EQ(0, std::memcmp(input, "", sizeof("")));
    FT_ASSERT_EQ('!', input[sizeof(input) - 2]);
    return (1);
}

// BTE-07
FT_TEST(test_basic_bte_07_trim_left_direction)
{
    char input[] = "hello  \0!";
    FT_ASSERT(ft_strtrim_left_in_place(input) == input);
    FT_ASSERT_EQ(0, std::memcmp(input, "hello  ", sizeof("hello  ")));
    FT_ASSERT_EQ('!', input[sizeof(input) - 2]);
    return (1);
}

// BTE-08
FT_TEST(test_basic_bte_08_trim_right_direction)
{
    char input[] = "  hello\0!";
    FT_ASSERT(ft_strtrim_right_in_place(input) == input);
    FT_ASSERT_EQ(0, std::memcmp(input, "  hello", sizeof("  hello")));
    FT_ASSERT_EQ('!', input[sizeof(input) - 2]);
    return (1);
}

// BTE-09
FT_TEST(test_basic_bte_09_trim_direction)
{
    char input[] = "one two\0!";
    FT_ASSERT(ft_strtrim_in_place(input) == input);
    FT_ASSERT_EQ(0, std::memcmp(input, "one two", sizeof("one two")));
    FT_ASSERT_EQ('!', input[sizeof(input) - 2]);
    return (1);
}

// BTE-10
FT_TEST(test_basic_bte_10_trim_left_utf8)
{
    char input[] = " \xc3\xa9 \0!";
    FT_ASSERT(ft_strtrim_left_in_place(input) == input);
    FT_ASSERT_EQ(0, std::memcmp(input, "\xc3\xa9 ", sizeof("\xc3\xa9 ")));
    FT_ASSERT_EQ('!', input[sizeof(input) - 2]);
    return (1);
}

// BTE-11
FT_TEST(test_basic_bte_11_trim_right_utf8)
{
    char input[] = " \xc3\xa9 \0!";
    FT_ASSERT(ft_strtrim_right_in_place(input) == input);
    FT_ASSERT_EQ(0, std::memcmp(input, " \xc3\xa9", sizeof(" \xc3\xa9")));
    FT_ASSERT_EQ('!', input[sizeof(input) - 2]);
    return (1);
}

// BTE-12
FT_TEST(test_basic_bte_12_trim_utf8)
{
    char input[] = " \xc3\xa9 \0!";
    FT_ASSERT(ft_strtrim_in_place(input) == input);
    FT_ASSERT_EQ(0, std::memcmp(input, "\xc3\xa9", sizeof("\xc3\xa9")));
    FT_ASSERT_EQ('!', input[sizeof(input) - 2]);
    return (1);
}

// BTE-13
FT_TEST(test_basic_bte_13_unsigned_first)
{
    FT_ASSERT(ft_strcasecmp("\xc3", "\x7f") > 0);
    return (1);
}

// BTE-14
FT_TEST(test_basic_bte_14_left_shorter)
{
    FT_ASSERT(ft_strcasecmp("a", "AB") < 0);
    return (1);
}

// BTE-15
FT_TEST(test_basic_bte_15_right_shorter)
{
    FT_ASSERT(ft_strcasecmp("aB", "A") > 0);
    return (1);
}

// BTE-16
FT_TEST(test_basic_bte_16_unsigned_bounded)
{
    FT_ASSERT(ft_strncasecmp("\xc3", "\x7f", 1) > 0);
    return (1);
}

// BTE-17
FT_TEST(test_basic_bte_17_bounded_nul)
{
    FT_ASSERT(ft_strncasecmp("A\0x", "a\0y", 3) == 0);
    return (1);
}

// BTE-18
FT_TEST(test_basic_bte_18_bounded_shorter)
{
    FT_ASSERT(ft_strncasecmp("a", "AB", 2) < 0);
    return (1);
}

// BTE-19
FT_TEST(test_basic_bte_19_long_prefix)
{
    FT_ASSERT(ft_str_starts_with("ab", "abc") == FT_FALSE);
    return (1);
}

// BTE-20
FT_TEST(test_basic_bte_20_long_suffix)
{
    FT_ASSERT(ft_str_ends_with("ab", "zab") == FT_FALSE);
    return (1);
}

// BTE-21
FT_TEST(test_basic_bte_21_exact_suffix)
{
    FT_ASSERT(ft_str_ends_with("ab", "ab") == FT_TRUE);
    return (1);
}

// BTE-22
FT_TEST(test_basic_bte_22_strtok_empty_reset)
{
    char input[] = "alpha,beta";
    char empty[] = "";
    FT_ASSERT(ft_strtok(input, ",") == input);
    FT_ASSERT(ft_strtok(empty, ",") == ft_nullptr);
    FT_ASSERT(ft_strtok(ft_nullptr, ",") == ft_nullptr);
    return (1);
}

// BTE-23
FT_TEST(test_basic_bte_23_strtok_skip_empty)
{
    char input[] = "alpha,,beta";
    FT_ASSERT(ft_strtok(input, ",") == input);
    char *second = ft_strtok(ft_nullptr, ",");
    FT_ASSERT(second == input + 7);
    FT_ASSERT_EQ(0, std::memcmp(second, "beta", 5));
    FT_ASSERT(ft_strtok(ft_nullptr, ",") == ft_nullptr);
    return (1);
}

// BTE-24
FT_TEST(test_basic_bte_24_strtok_preserve_cursor)
{
    char input[] = "alpha beta";
    FT_ASSERT(ft_strtok(input, " ") == input);
    FT_ASSERT(ft_strtok(ft_nullptr, ft_nullptr) == ft_nullptr);
    char *second = ft_strtok(ft_nullptr, " ");
    FT_ASSERT(second == input + 6);
    FT_ASSERT_EQ(0, std::memcmp(second, "beta", 5));
    FT_ASSERT(ft_strtok(ft_nullptr, " ") == ft_nullptr);
    return (1);
}
