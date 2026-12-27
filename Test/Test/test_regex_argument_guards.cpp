#include "../test_internal.hpp"
#include "../../Modules/Regex/regex.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include <locale>

// REG-O01
FT_TEST(test_regex_validate_invalid)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, regex_validate_pattern("["));
    return (1);
}

// REG-O26
FT_TEST(test_regex_validate_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_validate_pattern(ft_nullptr));
    return (1);
}

// REG-G05
FT_TEST(test_regex_validate_lookbehind)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, regex_validate_pattern("(?<=a)b"));
    return (1);
}

// REG-G06
FT_TEST(test_regex_validate_negative_lookbehind)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, regex_validate_pattern("(?<!a)b"));
    return (1);
}

// REG-B01
FT_TEST(test_regex_validate_empty)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_validate_pattern(""));
    return (1);
}

// REG-O02
FT_TEST(test_regex_match_null_text)
{
    ft_bool matched = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_is_match("a", ft_nullptr, &matched));
    FT_ASSERT_EQ(FT_TRUE, matched);
    return (1);
}

// REG-O25
FT_TEST(test_regex_match_null_pattern)
{
    ft_bool matched = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_is_match(ft_nullptr, "a", &matched));
    FT_ASSERT_EQ(FT_TRUE, matched);
    return (1);
}

// REG-O04
FT_TEST(test_regex_search_null_pattern)
{
    ft_bool matched = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_search(ft_nullptr, "a", &matched));
    FT_ASSERT_EQ(FT_TRUE, matched);
    return (1);
}

// REG-O05
FT_TEST(test_regex_search_null_text)
{
    ft_bool matched = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_search("a", ft_nullptr, &matched));
    FT_ASSERT_EQ(FT_TRUE, matched);
    return (1);
}

// REG-O03
FT_TEST(test_regex_match_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_is_match("a", "a", ft_nullptr));
    return (1);
}

// REG-O06
FT_TEST(test_regex_search_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_search("a", "a", ft_nullptr));
    return (1);
}

// REG-O07
FT_TEST(test_regex_search_malformed)
{
    ft_bool matched = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, regex_search("[", "a", &matched));
    FT_ASSERT_EQ(FT_TRUE, matched);
    return (1);
}

// REG-O28
FT_TEST(test_regex_search_no_match)
{
    ft_bool matched = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_search("x", "abc", &matched));
    FT_ASSERT_EQ(FT_FALSE, matched);
    return (1);
}

// REG-O16
FT_TEST(test_regex_count_null)
{
    ft_size_t count = 97U;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_capture_count(ft_nullptr, &count));
    FT_ASSERT_EQ(97U, count);
    return (1);
}

// REG-O18
FT_TEST(test_regex_count_malformed)
{
    ft_size_t count = 97U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, regex_capture_count("[", &count));
    FT_ASSERT_EQ(97U, count);
    return (1);
}

// REG-B05
FT_TEST(test_regex_count_noncapturing)
{
    ft_size_t count = 97U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count("(?:a)", &count));
    FT_ASSERT_EQ(1U, count);
    return (1);
}

// REG-O17
FT_TEST(test_regex_capture_count_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_capture_count("a", ft_nullptr));
    return (1);
}

// REG-O19
FT_TEST(test_regex_capture_null_pattern)
{
    regex_capture_group slot = {FT_TRUE, 71U, 89U};
    ft_size_t count = 97U;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_capture_groups(ft_nullptr, "a",
        &slot, 1U, &count));
    FT_ASSERT_EQ(97U, count);
    FT_ASSERT(slot.matched);
    FT_ASSERT_EQ(71U, slot.start_index);
    FT_ASSERT_EQ(89U, slot.length);
    return (1);
}

// REG-O20
FT_TEST(test_regex_capture_null_text)
{
    regex_capture_group slot = {FT_TRUE, 71U, 89U};
    ft_size_t count = 97U;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_capture_groups("a", ft_nullptr,
        &slot, 1U, &count));
    FT_ASSERT_EQ(97U, count);
    FT_ASSERT(slot.matched);
    FT_ASSERT_EQ(71U, slot.start_index);
    FT_ASSERT_EQ(89U, slot.length);
    return (1);
}

// REG-O21
FT_TEST(test_regex_capture_null_storage)
{
    ft_size_t count = 97U;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_capture_groups("a", "a",
        ft_nullptr, 1U, &count));
    FT_ASSERT_EQ(97U, count);
    return (1);
}

// REG-O22
FT_TEST(test_regex_capture_null_count)
{
    regex_capture_group slot = {FT_TRUE, 71U, 89U};
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_capture_groups("a", "a",
        &slot, 1U, ft_nullptr));
    FT_ASSERT(slot.matched);
    FT_ASSERT_EQ(71U, slot.start_index);
    FT_ASSERT_EQ(89U, slot.length);
    return (1);
}

// REG-O23
FT_TEST(test_regex_capture_invalid_pattern)
{
    regex_capture_group slot = {FT_TRUE, 71U, 89U};
    ft_size_t count = 97U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, regex_capture_groups("[", "a",
        &slot, 1U, &count));
    FT_ASSERT_EQ(97U, count);
    FT_ASSERT(slot.matched);
    FT_ASSERT_EQ(71U, slot.start_index);
    FT_ASSERT_EQ(89U, slot.length);
    return (1);
}

// REG-O24
FT_TEST(test_regex_capture_not_found)
{
    regex_capture_group slot = {FT_TRUE, 71U, 89U};
    ft_size_t count = 97U;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, regex_capture_groups("b", "a",
        &slot, 1U, &count));
    FT_ASSERT_EQ(0U, count);
    FT_ASSERT(slot.matched);
    FT_ASSERT_EQ(71U, slot.start_index);
    FT_ASSERT_EQ(89U, slot.length);
    return (1);
}

// REG-B08
FT_TEST(test_regex_capture_zero_capacity)
{
    regex_capture_group slot = {FT_TRUE, 71U, 89U};
    ft_size_t count = 97U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, regex_capture_groups("(a)", "a",
        &slot, 0U, &count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT(slot.matched);
    FT_ASSERT_EQ(71U, slot.start_index);
    FT_ASSERT_EQ(89U, slot.length);
    return (1);
}

// REG-O13
FT_TEST(test_regex_replace_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_replace_all("a", "x", "a", ft_nullptr));
    return (1);
}

// REG-O11
FT_TEST(test_regex_replace_null_replacement)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_replace_all("a", ft_nullptr, "a", &output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT_EQ(4U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), "seed", sizeof("seed")));
    return (1);
}

// REG-O12
FT_TEST(test_regex_replace_null_text)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_replace_all("a", "x", ft_nullptr, &output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT_EQ(4U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), "seed", sizeof("seed")));
    return (1);
}

// REG-O15
FT_TEST(test_regex_replace_invalid_pattern)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, regex_replace_all("[", "x", "a", &output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT_EQ(4U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), "seed", sizeof("seed")));
    return (1);
}

// REG-O27
FT_TEST(test_regex_replace_null_pattern)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, regex_replace_all(ft_nullptr, "x", "a", &output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT_EQ(4U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), "seed", sizeof("seed")));
    return (1);
}

// REG-B10
FT_TEST(test_regex_replace_no_match)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_replace_all("z", "Y", "abc", &output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT_EQ(3U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), "abc", sizeof("abc")));
    return (1);
}

// REG-B11
FT_TEST(test_regex_replace_erase_all)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_replace_all("a", "", "aa", &output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT_EQ(0U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), "", sizeof("")));
    return (1);
}

// REG-B12
FT_TEST(test_regex_replace_literal_dollar)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_replace_all("a", "$$", "aba", &output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT_EQ(3U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), "$b$", sizeof("$b$")));
    return (1);
}

// REG-A01
FT_TEST(test_regex_replace_aliased_text)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("a-a"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_replace_all("a", "x", output.c_str(), &output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT_EQ(3U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), "x-x", sizeof("x-x")));
    return (1);
}

// REG-A02
FT_TEST(test_regex_replace_aliased_replacement)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("bb"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_replace_all("a", output.c_str(), "a-a", &output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT_EQ(5U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), "bb-bb", sizeof("bb-bb")));
    return (1);
}

// REG-A03
FT_TEST(test_regex_replace_aliased_pattern)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("a"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_replace_all(output.c_str(), "x", "a", &output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), "x", sizeof("x")));
    return (1);
}
