#include "test_filesystem_requests.hpp"

// FPG-M01
FT_TEST(test_filesystem_deny_first_storage)
{
    path_requests trace;
    FT_ASSERT(trace.begin(2U));
    ft_string *result = filesystem_normalize_path("abcdef");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 9U}, 1U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FPG-M02
FT_TEST(test_filesystem_deny_segment_growth)
{
    path_requests trace;
    FT_ASSERT(trace.begin(3U));
    ft_string *result = filesystem_normalize_path("abcdef/ghijk");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 9U, 17U}, 2U, FT_TRUE));
    FT_ASSERT(rejected);
    return (1);
}

// FPG-M03
FT_TEST(test_filesystem_deny_join_right_owner)
{
    path_requests trace;
    FT_ASSERT(trace.begin(3U));
    ft_string *result = filesystem_join_path("abcdef", "ghijk");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 9U, sizeof(ft_string)}, 2U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FPG-M04
FT_TEST(test_filesystem_deny_join_right_growth)
{
    path_requests trace;
    FT_ASSERT(trace.begin(5U));
    ft_string *result = filesystem_join_path("abcdefghij", "klmnopqrst");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 17U, sizeof(ft_string), 17U, 33U}, 4U, FT_TRUE));
    FT_ASSERT(rejected);
    return (1);
}

// FPG-M06
FT_TEST(test_filesystem_deny_dirname_owner)
{
    path_requests trace;
    FT_ASSERT(trace.begin(1U));
    ft_string *result = filesystem_dirname("abc/d");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string)}, 0U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FPG-M05
FT_TEST(test_filesystem_deny_basename_span)
{
    path_requests trace;
    FT_ASSERT(trace.begin(4U));
    ft_string *result = filesystem_basename("abcdefgxyz/a.txt");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 17U, 33U, 6U}, 2U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FPG-M14
FT_TEST(test_filesystem_deny_basename_owner)
{
    path_requests trace;
    FT_ASSERT(trace.begin(5U));
    ft_string *result = filesystem_basename("abcdefgxyz/a.txt");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 17U, 33U, 6U, sizeof(ft_string)}, 1U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FPG-M07
FT_TEST(test_filesystem_deny_extension_span)
{
    path_requests trace;
    FT_ASSERT(trace.begin(4U));
    ft_string *result = filesystem_extension("abcdefgxyz/a.txt");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 17U, 33U, 5U}, 2U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FPG-M15
FT_TEST(test_filesystem_deny_extension_owner)
{
    path_requests trace;
    FT_ASSERT(trace.begin(5U));
    ft_string *result = filesystem_extension("abcdefgxyz/a.txt");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 17U, 33U, 5U, sizeof(ft_string)}, 1U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FPG-M08
FT_TEST(test_filesystem_deny_stem_span)
{
    path_requests trace;
    FT_ASSERT(trace.begin(4U));
    ft_string *result = filesystem_stem("abcdefgxyz/a.txt");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 17U, 33U, 6U}, 2U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FPG-M16
FT_TEST(test_filesystem_deny_stem_owner)
{
    path_requests trace;
    FT_ASSERT(trace.begin(5U));
    ft_string *result = filesystem_stem("abcdefgxyz/a.txt");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 17U, 33U, 6U, sizeof(ft_string)}, 1U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FSN-01
FT_TEST(test_filesystem_safe_join_null_root)
{
    path_requests trace;
    FT_ASSERT(trace.begin(0U));
    ft_string *result = filesystem_safe_join_path(ft_nullptr, "leaf");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({}, 0U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FSN-02
FT_TEST(test_filesystem_safe_join_null_relative)
{
    path_requests trace;
    FT_ASSERT(trace.begin(0U));
    ft_string *result = filesystem_safe_join_path("root", ft_nullptr);
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({}, 0U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FSN-03
FT_TEST(test_filesystem_safe_join_empty_relative)
{
    path_requests trace;
    FT_ASSERT(trace.begin(0U));
    ft_string *result = filesystem_safe_join_path("root", "");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({}, 0U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FSN-04
FT_TEST(test_filesystem_safe_join_relative_owner)
{
    path_requests trace;
    FT_ASSERT(trace.begin(1U));
    ft_string *result = filesystem_safe_join_path("abcdefghij", "klmnopqrst");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string)}, 0U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FSN-05
FT_TEST(test_filesystem_safe_join_relative_storage)
{
    path_requests trace;
    FT_ASSERT(trace.begin(2U));
    ft_string *result = filesystem_safe_join_path("abcdefghij", "klmnopqrst");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 17U}, 1U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FSN-06
FT_TEST(test_filesystem_safe_join_root_owner)
{
    path_requests trace;
    FT_ASSERT(trace.begin(3U));
    ft_string *result = filesystem_safe_join_path("abcdefghij", "klmnopqrst");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 17U, sizeof(ft_string)}, 2U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FSN-07
FT_TEST(test_filesystem_safe_join_root_storage)
{
    path_requests trace;
    FT_ASSERT(trace.begin(4U));
    ft_string *result = filesystem_safe_join_path("abcdefghij", "klmnopqrst");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 17U, sizeof(ft_string), 17U}, 3U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FSN-08
FT_TEST(test_filesystem_safe_join_separator_growth)
{
    path_requests trace;
    FT_ASSERT(trace.begin(5U));
    ft_string *result = filesystem_safe_join_path("abcdefghijklmno", "abcdef");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 9U, sizeof(ft_string), 17U, 33U}, 4U, FT_TRUE));
    FT_ASSERT(rejected);
    return (1);
}

// FSN-09
FT_TEST(test_filesystem_safe_join_containment_owner)
{
    path_requests trace;
    FT_ASSERT(trace.begin(5U));
    ft_string *result = filesystem_safe_join_path("abcdefghij", ".");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 3U, sizeof(ft_string), 17U, sizeof(ft_string)}, 2U, FT_FALSE));
    FT_ASSERT(rejected);
    return (1);
}

// FPH-27
FT_TEST(test_filesystem_safe_join_final_growth)
{
    char root[] = "abcdefghij";
    char leaf[] = "klmnopqrst";
    path_requests trace;
    FT_ASSERT(trace.begin(5U));
    ft_string *result = filesystem_safe_join_path(root, leaf);
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({sizeof(ft_string), 17U, sizeof(ft_string), 17U, 33U}, 4U, FT_TRUE));
    FT_ASSERT(rejected);
    FT_ASSERT_EQ(0, ft_strcmp(root, "abcdefghij"));
    FT_ASSERT_EQ(0, ft_strcmp(leaf, "klmnopqrst"));
    return (1);
}

// FSN-10
FT_TEST(test_filesystem_empty_relative)
{
    path_requests trace;
    FT_ASSERT(trace.begin(0U));
    const auto result = filesystem_is_safe_relative_path("");
    FT_ASSERT(trace.verify({}, 0U));
    FT_ASSERT_EQ(FT_FALSE, result);
    return (1);
}

// FSN-11
FT_TEST(test_filesystem_interior_periods)
{
    path_requests trace;
    FT_ASSERT(trace.begin(0U));
    const auto result = filesystem_is_safe_relative_path("a..bcd");
    FT_ASSERT(trace.verify({sizeof(ft_string), 9U}, 0U));
    FT_ASSERT_EQ(FT_TRUE, result);
    return (1);
}

// FSN-12
FT_TEST(test_filesystem_relative_fast_path)
{
    path_requests trace;
    FT_ASSERT(trace.begin(0U));
    const auto result = filesystem_is_safe_relative_path("dir/file.txt");
    FT_ASSERT(trace.verify({}, 0U));
    FT_ASSERT_EQ(FT_TRUE, result);
    return (1);
}

// FSN-13
FT_TEST(test_filesystem_relative_owner_denied)
{
    path_requests trace;
    FT_ASSERT(trace.begin(1U));
    const auto result = filesystem_is_safe_relative_path("a..bcd");
    FT_ASSERT(trace.verify({sizeof(ft_string)}, 0U));
    FT_ASSERT_EQ(FT_FALSE, result);
    FT_ASSERT(filesystem_is_safe_relative_path("a..bcd"));
    return (1);
}

// FSN-14
FT_TEST(test_filesystem_inside_root_first_denied)
{
    path_requests trace;
    FT_ASSERT(trace.begin(1U));
    const auto result = filesystem_is_inside_root("./abcdef", "abcdef/child");
    FT_ASSERT(trace.verify({sizeof(ft_string)}, 0U));
    FT_ASSERT_EQ(FT_FALSE, result);
    FT_ASSERT(filesystem_is_inside_root("./abcdef", "abcdef/child"));
    return (1);
}

// FSN-15
FT_TEST(test_filesystem_inside_candidate_denied)
{
    path_requests trace;
    FT_ASSERT(trace.begin(3U));
    const auto result = filesystem_is_inside_root("./abcdef", "abcdef/child");
    FT_ASSERT(trace.verify({sizeof(ft_string), 9U, sizeof(ft_string)}, 2U));
    FT_ASSERT_EQ(FT_FALSE, result);
    FT_ASSERT(filesystem_is_inside_root("./abcdef", "abcdef/child"));
    return (1);
}

// FSN-16
FT_TEST(test_filesystem_validate_null_root)
{
    path_requests trace;
    FT_ASSERT(trace.begin(0U));
    const auto result = filesystem_validate_inside_root(ft_nullptr, "a");
    FT_ASSERT(trace.verify({}, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    return (1);
}

// FSN-17
FT_TEST(test_filesystem_validate_null_candidate)
{
    path_requests trace;
    FT_ASSERT(trace.begin(0U));
    const auto result = filesystem_validate_inside_root("a", ft_nullptr);
    FT_ASSERT(trace.verify({}, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    return (1);
}

// FSN-18
FT_TEST(test_filesystem_inside_equal_fast_path)
{
    path_requests trace;
    FT_ASSERT(trace.begin(0U));
    const auto result = filesystem_is_inside_root("base/path", "base/path");
    FT_ASSERT(trace.verify({}, 0U));
    FT_ASSERT_EQ(FT_TRUE, result);
    return (1);
}

// FPG-M09
FT_TEST(test_filesystem_glob_null_path)
{
    FT_ASSERT_EQ(FT_FALSE, filesystem_match_glob("*", ft_nullptr));
    return (1);
}

// FPG-M10
FT_TEST(test_filesystem_glob_empty_pair)
{
    FT_ASSERT_EQ(FT_TRUE, filesystem_match_glob("", ""));
    return (1);
}

// FPG-M11
FT_TEST(test_filesystem_glob_question_slash)
{
    FT_ASSERT_EQ(FT_FALSE, filesystem_match_glob("a?b", "a/b"));
    return (1);
}

// FPG-M12
FT_TEST(test_filesystem_glob_trailing_slash)
{
    FT_ASSERT_EQ(FT_TRUE, filesystem_match_glob("name", "name/"));
    return (1);
}

// FPG-M17
FT_TEST(test_filesystem_glob_empty_pattern)
{
    FT_ASSERT_EQ(FT_FALSE, filesystem_match_glob("", "name"));
    return (1);
}

// FPG-M18
FT_TEST(test_filesystem_glob_question_backslash)
{
    FT_ASSERT_EQ(FT_FALSE, filesystem_match_glob("a?b", "a\\b"));
    return (1);
}

// FPG-M19
FT_TEST(test_filesystem_glob_trailing_backslash)
{
    FT_ASSERT_EQ(FT_TRUE, filesystem_match_glob("name", "name\\"));
    return (1);
}

// FPG-M13
FT_TEST(test_filesystem_glob_rows_512)
{
    char path[513] = {};
    std::memset(path, 'a', 511U);
    path[511] = 'Z';
    path_requests trace;
    FT_ASSERT(trace.begin(1U));
    const ft_bool result = filesystem_match_glob("*a*Z", path);
    FT_ASSERT(trace.verify({1026U}, 0U));
    FT_ASSERT_EQ(FT_FALSE, result);
    FT_ASSERT(filesystem_match_glob("*a*Z", path));
    return (1);
}

// FPG-M20
FT_TEST(test_filesystem_glob_rows_511)
{
    char path[512] = {};
    std::memset(path, 'a', 510U);
    path[510] = 'Z';
    path_requests trace;
    FT_ASSERT(trace.begin(0U));
    const ft_bool result = filesystem_match_glob("*a*Z", path);
    FT_ASSERT(trace.verify({}, 0U));
    FT_ASSERT_EQ(FT_TRUE, result);
    FT_ASSERT(filesystem_match_glob("*a*Z", path));
    return (1);
}

// FSAPI-M09
FT_TEST(test_filesystem_absolute_null)
{
    FT_ASSERT(!filesystem_is_absolute(ft_nullptr));
    return (1);
}
