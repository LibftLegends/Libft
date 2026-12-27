#include "../test_internal.hpp"
#include "../../Modules/Regex/regex.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_regex_count_matches_counts_non_overlapping_matches)
{
    ft_size_t match_count;

    match_count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_count_matches("[a-z]+",
            "one 22 two three", &match_count));
    FT_ASSERT_EQ(static_cast<ft_size_t>(3U), match_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_count_matches("z", "abc",
            &match_count));
    FT_ASSERT_EQ(static_cast<ft_size_t>(0U), match_count);
    return (1);
}

FT_TEST(test_regex_count_matches_reports_invalid_arguments_and_patterns)
{
    ft_size_t match_count;

    match_count = 99U;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_count_matches(ft_nullptr,
            "text", &match_count));
    FT_ASSERT_EQ(static_cast<ft_size_t>(99U), match_count);
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_count_matches("a", ft_nullptr,
            &match_count));
    FT_ASSERT_EQ(99U, match_count);
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_count_matches("a", "text",
            ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, regex_count_matches("[", "text",
            &match_count));
    FT_ASSERT_EQ(99U, match_count);
    return (1);
}

FT_TEST(test_regex_count_matches_handles_empty_text_and_zero_length_matches)
{
    ft_size_t match_count;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_count_matches("a", "", &match_count));
    FT_ASSERT_EQ(static_cast<ft_size_t>(0U), match_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_count_matches("", "abc", &match_count));
    FT_ASSERT_EQ(static_cast<ft_size_t>(4U), match_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_count_matches("a*|b", "b", &match_count));
    FT_ASSERT_EQ(3U, match_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_count_matches("^|$", "abc", &match_count));
    FT_ASSERT_EQ(2U, match_count);
    return (1);
}

FT_TEST(test_regex_reuses_pattern_by_content_and_preserves_capture_semantics)
{
    char pattern[] = "(a)(b)?";
    regex_capture_group captures[3] = {};
    ft_size_t count = 0;
    ft_bool matched = FT_FALSE;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_validate_pattern(pattern));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count(pattern, &count));
    FT_ASSERT_EQ(3U, count);
    ft_size_t index = 0U;
    while (index < 3U)
    {
        captures[index] = {FT_TRUE, 71U + index, 89U + index};
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, regex_capture_groups(pattern, " xa ", captures, 1, &count));
    FT_ASSERT_EQ(3U, count);
    index = 0U;
    while (index < 3U)
    {
        FT_ASSERT(captures[index].matched);
        FT_ASSERT_EQ(71U + index, captures[index].start_index);
        FT_ASSERT_EQ(89U + index, captures[index].length);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_groups(pattern, " xa ", captures, 3, &count));
    FT_ASSERT_EQ(2U, captures[0].start_index);
    FT_ASSERT_EQ(1U, captures[0].length);
    FT_ASSERT_EQ(FT_TRUE, captures[1].matched);
    FT_ASSERT_EQ(FT_FALSE, captures[2].matched);
    FT_ASSERT_EQ(0U, captures[2].start_index);
    FT_ASSERT_EQ(0U, captures[2].length);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_replace_all(pattern, "[$1$2]", "a ab", &output));
    FT_ASSERT_EQ(0, ft_strcmp("[a] [ab]", output.c_str()));

    pattern[1] = 'c';
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_is_match(pattern, "ab", &matched));
    FT_ASSERT_EQ(FT_FALSE, matched);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_is_match(pattern, "cb", &matched));
    FT_ASSERT_EQ(FT_TRUE, matched);
    pattern[0] = '[';
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, regex_is_match(pattern, "cb", &matched));
    FT_ASSERT_EQ(FT_TRUE, matched);
    pattern[0] = '(';
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_search(pattern, "a cb a", &matched));
    FT_ASSERT_EQ(FT_TRUE, matched);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_is_match("c{2,3}", "ccc", &matched));
    FT_ASSERT_EQ(FT_TRUE, matched);
    return (1);
}
