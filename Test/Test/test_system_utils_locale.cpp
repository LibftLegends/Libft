#include "../test_internal.hpp"
#include "../../Modules/System_utils/system_utils_locale_test_hooks.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <locale>
#include <cstring>
#include <thread>
#include <stdexcept>

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "test_cma_failure_injection.hpp"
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

FT_TEST(test_su_locale_casefold_reallocate_failure_preserves_output_and_retries)
{
    const char INPUT_TEXT[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char EXPECTED_TEXT[] =
        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz";
    const char PRIOR_TEXT[] = "prior";
    test_cma_failure_controller controller = {};
    ft_string output;
    ft_size_t allocation_index;
    ft_size_t reallocations_before_failure;
    ft_size_t failed_reallocation_attempts;
    int32_t controller_initialize_status;
    int32_t controller_begin_status;
    int32_t output_initialize_status;
    int32_t fail_next_status;
    int32_t failure_casefold_status;
    int32_t retry_casefold_status;
    int32_t output_destroy_status;
    int32_t controller_end_status;
    ft_bool output_allocation_is_controller_owned;
    ft_bool output_growth_required;
    ft_bool prior_value_was_present;
    ft_bool output_unchanged_after_failure;
    ft_bool retry_value_matches_expected;

    allocation_index = 0U;
    reallocations_before_failure = 0U;
    failed_reallocation_attempts = 0U;
    controller_initialize_status =
        test_cma_failure_controller_initialize(controller);
    controller_begin_status = FT_ERR_INVALID_STATE;
    output_initialize_status = FT_ERR_INVALID_STATE;
    fail_next_status = FT_ERR_INVALID_STATE;
    failure_casefold_status = FT_ERR_INVALID_STATE;
    retry_casefold_status = FT_ERR_INVALID_STATE;
    output_destroy_status = FT_ERR_INVALID_STATE;
    output_allocation_is_controller_owned = FT_FALSE;
    output_growth_required = FT_FALSE;
    prior_value_was_present = FT_FALSE;
    output_unchanged_after_failure = FT_FALSE;
    retry_value_matches_expected = FT_FALSE;
    if (controller_initialize_status == FT_ERR_SUCCESS)
        controller_begin_status = test_cma_failure_controller_begin(controller);
    if (controller_begin_status == FT_ERR_SUCCESS)
    {
        output_initialize_status = output.initialize(PRIOR_TEXT);
        if (output_initialize_status == FT_ERR_SUCCESS)
        {
            prior_value_was_present = (output == PRIOR_TEXT);
            while (allocation_index < controller.allocation_slots)
            {
                if (controller.allocations[allocation_index].memory_pointer
                    == output._data)
                    output_allocation_is_controller_owned = FT_TRUE;
                allocation_index += 1U;
            }
            if (output._capacity < sizeof(INPUT_TEXT) - 1U)
                output_growth_required = FT_TRUE;
            if (prior_value_was_present == FT_TRUE
                && output_allocation_is_controller_owned == FT_TRUE
                && output_growth_required == FT_TRUE)
            {
                fail_next_status = test_cma_failure_controller_fail_next(
                    controller, TEST_CMA_FAILURE_REALLOCATE);
                reallocations_before_failure =
                    test_cma_failure_controller_attempt_count(controller,
                        TEST_CMA_FAILURE_REALLOCATE);
                failure_casefold_status = su_locale_casefold(INPUT_TEXT, "C",
                    output);
                failed_reallocation_attempts =
                    test_cma_failure_controller_attempt_count(controller,
                        TEST_CMA_FAILURE_REALLOCATE)
                    - reallocations_before_failure;
                output_unchanged_after_failure = (output == PRIOR_TEXT);
                retry_casefold_status = su_locale_casefold(INPUT_TEXT, "C",
                    output);
                retry_value_matches_expected = (output == EXPECTED_TEXT);
            }
        }
    }
    output_destroy_status = output.destroy();
    controller_end_status = test_cma_failure_controller_end(controller);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_begin_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_initialize_status);
    FT_ASSERT_EQ(FT_TRUE, prior_value_was_present);
    FT_ASSERT_EQ(FT_TRUE, output_allocation_is_controller_owned);
    FT_ASSERT_EQ(FT_TRUE, output_growth_required);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fail_next_status);
    FT_ASSERT_EQ(-1, failure_casefold_status);
    FT_ASSERT_EQ(1U, failed_reallocation_attempts);
    FT_ASSERT_EQ(FT_TRUE, output_unchanged_after_failure);
    FT_ASSERT_EQ(0, retry_casefold_status);
    FT_ASSERT_EQ(FT_TRUE, retry_value_matches_expected);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_destroy_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controller_end_status);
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

static thread_local uint32_t named_builds = 0U;

static std::locale observed_locale(const char *name)
{
    if (std::strcmp(name, "fixture_named") == 0)
    {
        ++named_builds;
        return (std::locale::classic());
    }
    return (std::locale(name));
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
    ft_bool cached = FT_FALSE;
    std::thread worker([&]()
    {
        ft_string folded;
        if (folded.initialize() != FT_ERR_SUCCESS)
            return ;
        su_locale_factory_for_test = observed_locale;
        int32_t result = 99;
        cached = su_locale_compare("a", "b", "fixture_named", &result) == 0
            && result < 0 && su_locale_casefold("AbC", "fixture_named", folded) == 0
            && folded == "abc" && named_builds == 1U;
        su_locale_factory_for_test = ft_nullptr;
    });
    worker.join();
    FT_ASSERT(cached);
    return (1);
}
