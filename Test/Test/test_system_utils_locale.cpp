#include "../test_internal.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <locale>
#include <stdexcept>

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_su_locale_compare_default_ordering)
{
    int comparison_result;

    comparison_result = 0;
    FT_ASSERT_EQ(0, su_locale_compare("apple", "banana", ft_nullptr, &comparison_result));
    FT_ASSERT(comparison_result < 0);
    FT_ASSERT_EQ(0, su_locale_compare("banana", "banana", ft_nullptr, &comparison_result));
    FT_ASSERT_EQ(0, comparison_result);
    return (1);
}

FT_TEST(test_su_locale_compare_rejects_invalid_arguments)
{
    int comparison_result;

    comparison_result = 99;
    FT_ASSERT_EQ(-1, su_locale_compare(ft_nullptr, "banana", ft_nullptr, &comparison_result));
    FT_ASSERT_EQ(-1, su_locale_compare("apple", "banana", ft_nullptr, ft_nullptr));
    return (1);
}

FT_TEST(test_su_locale_compare_invalid_locale_sets_configuration_error)
{
    int comparison_result;

    comparison_result = 0;
    FT_ASSERT_EQ(-1, su_locale_compare("apple", "banana", "invalid_locale_name", &comparison_result));
    return (1);
}

FT_TEST(test_su_locale_casefold_lowercases_ascii_input)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(0, su_locale_casefold("MiXeD CaSe", ft_nullptr, output));
    FT_ASSERT(output == "mixed case");
    return (1);
}

FT_TEST(test_su_locale_casefold_rejects_null_input)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(-1, su_locale_casefold(ft_nullptr, ft_nullptr, output));
    return (1);
}

FT_TEST(test_su_locale_casefold_invalid_locale_sets_configuration_error)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(-1, su_locale_casefold("Example", "invalid_locale_name", output));
    return (1);
}

FT_TEST(test_su_locale_casefold_supports_aliased_output_and_large_text)
{
    ft_string output;
    ft_string expected;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("MiXeD"));
    FT_ASSERT_EQ(0, su_locale_casefold(output.c_str(), "C", output));
    FT_ASSERT(output == "mixed");

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.assign(257U, 'Z'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expected.initialize(257U, 'z'));
    FT_ASSERT_EQ(0, su_locale_casefold(output.c_str(), "C", output));
    FT_ASSERT(output == expected);
    return (1);
}

static ft_bool locale_test_name_supported(const char *name)
{
    try
    {
        const std::locale selected(name);
        return (FT_TRUE);
    }
    catch (const std::runtime_error &)
    {
        return (FT_FALSE);
    }
}

FT_TEST(test_su_locale_cached_facets_preserve_output_and_named_results)
{
    constexpr char SAMPLE_TEXT[] = "AbC\xC4\xD6";
    constexpr char OTHER[] = "aBc\xC4\xD6";
    constexpr char MISSING_NAME[] = "__libft_missing_locale__";
    const char *const names[] = {"C", "POSIX", "en_US.UTF-8", "en-US", "English_United States.1252"};
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());

    for (const char *name : names)
    {
        if (!locale_test_name_supported(name))
            continue ;
        const std::locale selected(name);
        char expected[sizeof(SAMPLE_TEXT)];
        ft_memcpy(expected, SAMPLE_TEXT, sizeof(SAMPLE_TEXT));
        std::use_facet<std::ctype<char> >(selected).tolower(expected, expected + sizeof(expected) - 1U);
        const int32_t reference = std::use_facet<std::collate<char> >(selected).compare(
            SAMPLE_TEXT, SAMPLE_TEXT + sizeof(SAMPLE_TEXT) - 1U, OTHER, OTHER + sizeof(OTHER) - 1U);
        int32_t comparison = 99;
        FT_ASSERT_EQ(0, su_locale_compare(SAMPLE_TEXT, OTHER, name, &comparison));
        FT_ASSERT_EQ(reference, comparison);
        FT_ASSERT_EQ(0, su_locale_casefold(SAMPLE_TEXT, name, output));
        FT_ASSERT(output == expected);

        comparison = 99;
        FT_ASSERT_EQ(-1, su_locale_compare(SAMPLE_TEXT, OTHER, MISSING_NAME, &comparison));
        FT_ASSERT_EQ(99, comparison);
        FT_ASSERT_EQ(-1, su_locale_casefold(SAMPLE_TEXT, MISSING_NAME, output));
        FT_ASSERT(output == expected);

        FT_ASSERT_EQ(0, su_locale_compare(SAMPLE_TEXT, OTHER, name, &comparison));
        FT_ASSERT_EQ(reference, comparison);
        FT_ASSERT_EQ(0, su_locale_casefold(SAMPLE_TEXT, name, output));
        FT_ASSERT(output == expected);
    }
    return (1);
}
