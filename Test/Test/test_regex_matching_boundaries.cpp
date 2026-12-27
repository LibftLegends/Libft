#include "../test_internal.hpp"
#include "../../Modules/Regex/regex.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include <locale>

// REG-G01
FT_TEST(test_regex_positive_ahead_matches)
{
    ft_bool matched = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_search("a(?=b)", "ab", &matched));
    FT_ASSERT_EQ(FT_TRUE, matched);
    return (1);
}

// REG-G02
FT_TEST(test_regex_positive_ahead_rejects)
{
    ft_bool matched = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_search("a(?=b)", "ac", &matched));
    FT_ASSERT_EQ(FT_FALSE, matched);
    return (1);
}

// REG-G03
FT_TEST(test_regex_negative_ahead_matches)
{
    ft_bool matched = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_search("a(?!b)", "ac", &matched));
    FT_ASSERT_EQ(FT_TRUE, matched);
    return (1);
}

// REG-G04
FT_TEST(test_regex_negative_ahead_rejects)
{
    ft_bool matched = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_search("a(?!b)", "ab", &matched));
    FT_ASSERT_EQ(FT_FALSE, matched);
    return (1);
}

// REG-G07
FT_TEST(test_regex_anchor_start)
{
    ft_bool matched = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_search("^a", "ba", &matched));
    FT_ASSERT_EQ(FT_FALSE, matched);
    return (1);
}

// REG-G08
FT_TEST(test_regex_anchor_end)
{
    ft_bool matched = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_search("a$", "ab", &matched));
    FT_ASSERT_EQ(FT_FALSE, matched);
    return (1);
}

// REG-B02
FT_TEST(test_regex_empty_full_match)
{
    ft_bool matched = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_is_match("", "", &matched));
    FT_ASSERT_EQ(FT_TRUE, matched);
    return (1);
}

// REG-B03
FT_TEST(test_regex_partial_text)
{
    ft_bool matched = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_is_match("a", "ba", &matched));
    FT_ASSERT_EQ(FT_FALSE, matched);
    return (1);
}

// REG-B04
FT_TEST(test_regex_empty_search)
{
    ft_bool matched = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_search("", "", &matched));
    FT_ASSERT_EQ(FT_TRUE, matched);
    return (1);
}

// REG-B06
FT_TEST(test_regex_capture_empty_participant)
{
    regex_capture_group slots[3] = {};
    slots[2] = {FT_TRUE, 53U, 89U};
    ft_size_t count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_groups("(a*)", "b",
        slots, 3U, &count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT(slots[1].matched);
    FT_ASSERT_EQ(0U, slots[1].start_index);
    FT_ASSERT_EQ(0U, slots[1].length);
    FT_ASSERT(slots[2].matched);
    FT_ASSERT_EQ(53U, slots[2].start_index);
    FT_ASSERT_EQ(89U, slots[2].length);
    return (1);
}

// REG-B07
FT_TEST(test_regex_capture_byte_offset)
{
    regex_capture_group slots[3] = {};
    slots[2] = {FT_TRUE, 53U, 89U};
    ft_size_t count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_groups("(b)", "\xC3\xA9" "b",
        slots, 3U, &count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT(slots[1].matched);
    FT_ASSERT_EQ(2U, slots[1].start_index);
    FT_ASSERT_EQ(1U, slots[1].length);
    FT_ASSERT(slots[2].matched);
    FT_ASSERT_EQ(53U, slots[2].start_index);
    FT_ASSERT_EQ(89U, slots[2].length);
    return (1);
}

// REG-B09
FT_TEST(test_regex_capture_unused_slot)
{
    regex_capture_group slots[3] = {};
    slots[2] = {FT_TRUE, 53U, 89U};
    ft_size_t count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_groups("(a)", "a",
        slots, 3U, &count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT(slots[1].matched);
    FT_ASSERT_EQ(0U, slots[1].start_index);
    FT_ASSERT_EQ(1U, slots[1].length);
    FT_ASSERT(slots[2].matched);
    FT_ASSERT_EQ(53U, slots[2].start_index);
    FT_ASSERT_EQ(89U, slots[2].length);
    return (1);
}

// REG-C01
FT_TEST(test_regex_cache_equal_contents)
{
    FT_ASSERT(std::locale() == std::locale::classic());
    char first[257] = {};
    std::memset(first, 'a', 256U);
    ft_bool matched = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_is_match(first, first, &matched));
    FT_ASSERT(matched);
    char second[257] = {};
    std::memcpy(second, first, sizeof(first));
    matched = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_is_match(second, first, &matched));
    FT_ASSERT(matched);
    return (1);
}

// REG-C02
FT_TEST(test_regex_cache_longer_prefix)
{
    FT_ASSERT(std::locale() == std::locale::classic());
    char first[257] = {};
    std::memset(first, 'a', 256U);
    ft_bool matched = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_is_match(first, first, &matched));
    FT_ASSERT(matched);
    char longer[258] = {};
    std::memset(longer, 'a', 257U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_is_match(longer, first, &matched));
    FT_ASSERT(!matched);
    return (1);
}

// REG-C03
FT_TEST(test_regex_cache_second_slot)
{
    FT_ASSERT(std::locale() == std::locale::classic());
    ft_size_t count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count("(a)", &count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count("(b)(c)", &count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count("(a)", &count));
    FT_ASSERT_EQ(2U, count);
    return (1);
}

// REG-C04
FT_TEST(test_regex_cache_evicted)
{
    FT_ASSERT(std::locale() == std::locale::classic());
    ft_size_t count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count("(a)", &count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count("(b)(c)", &count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count("(d)(e)(f)", &count));
    FT_ASSERT_EQ(4U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count("(a)", &count));
    FT_ASSERT_EQ(2U, count);
    return (1);
}
