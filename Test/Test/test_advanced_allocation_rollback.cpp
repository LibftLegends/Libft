#include "../test_internal.hpp"
#include "../../Modules/Advanced/advanced.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Template/vector.hpp"
#include "test_cma_failure_injection.hpp"

// Capture live slots before ending the controller, which frees any leftovers.
template <typename Operation>
static int32_t check_allocation_failure(Operation operation,
    ft_size_t expected_size, ft_size_t allocations = 1,
    ft_size_t reallocations = 0,
    test_cma_failure_operation kind = TEST_CMA_FAILURE_ALLOCATE)
{
    test_cma_failure_controller controller;
    ft_size_t failure_call = allocations;

    if (kind == TEST_CMA_FAILURE_REALLOCATE)
        failure_call = reallocations;
    if (failure_call == 0)
        failure_call = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, kind, failure_call));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    g_cma_malloc_failure_for_test = {};
    const ft_bool rejected = operation() == ft_nullptr;
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const ft_size_t live_slots = controller.allocation_slots;
    const int32_t end_status = test_cma_failure_controller_end(controller);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, end_status);
    FT_ASSERT(rejected);
    FT_ASSERT_EQ(allocations, controller.allocation_attempts);
    FT_ASSERT_EQ(reallocations, controller.reallocation_attempts);
    FT_ASSERT_EQ(0U, live_slots);
    // A null-buffer realloc uses the allocation hook but bypasses cma_malloc.
    if (expected_size != 0)
    {
        FT_ASSERT_EQ(expected_size, failure.size);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
        FT_ASSERT_STR_EQ("allocation backend", failure.phase);
    }
    return (1);
}

FT_TEST(test_advanced_atoi_rejects_underflow_before_allocation)
{
    return (check_allocation_failure([]()
    {
        return (adv_atoi("-2147483649"));
    }, 0, 0));
}

FT_TEST(test_advanced_atoi_rejects_overflow_before_allocation)
{
    return (check_allocation_failure([]()
    {
        return (adv_atoi("2147483648"));
    }, 0, 0));
}

FT_TEST(test_advanced_str_to_title_case_denied_request)
{
    return (check_allocation_failure([]()
    {
        return (adv_str_to_title_case("mix"));
    }, 4U));
}

FT_TEST(test_advanced_str_to_snake_case_denied_request)
{
    return (check_allocation_failure([]()
    {
        return (adv_str_to_snake_case("allocation failure"));
    }, 19U));
}

FT_TEST(test_advanced_str_to_camel_case_denied_request)
{
    return (check_allocation_failure([]()
    {
        return (adv_str_to_camel_case("a b"));
    }, 4U));
}

FT_TEST(test_advanced_str_normalize_whitespace_denied_request)
{
    return (check_allocation_failure([]()
    {
        return (adv_str_normalize_whitespace(" a "));
    }, 4U));
}

FT_TEST(test_advanced_strtrim_denied_request)
{
    return (check_allocation_failure([]()
    {
        return (adv_strtrim("..abc..", "."));
    }, 4U));
}

FT_TEST(test_advanced_substr_denied_request)
{
    return (check_allocation_failure([]()
    {
        return (adv_substr("abcde", 1, 2));
    }, 3U));
}

FT_TEST(test_advanced_atoi_denied_request)
{
    return (check_allocation_failure([]()
    {
        return (adv_atoi("99"));
    }, sizeof(int32_t)));
}

FT_TEST(test_advanced_span_dup_rejects_size_overflow)
{
    return (check_allocation_failure([]()
    {
        return (ft_span_dup("a", FT_SYSTEM_SIZE_MAX));
    }, 0, 0));
}

FT_TEST(test_advanced_memdup_denied_zero_length)
{
    return (check_allocation_failure([]()
    {
        return (adv_memdup("a", 0));
    }, 1));
}

FT_TEST(test_advanced_strjoin_multiple_denied_length_cache)
{
    return (check_allocation_failure([]()
    {
        return (adv_strjoin_multiple(17, "a", "b", "c", "d", "e",
            "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q"));
    }, 17 * sizeof(ft_size_t)));
}

FT_TEST(test_advanced_split_rolls_back_first_token)
{
    return (check_allocation_failure([]()
    {
        return (adv_split("a,second", ','));
    }, 7, 3));
}

FT_TEST(test_advanced_format_denied_owner)
{
    return (check_allocation_failure([]()
    {
        return (adv_format_string("%s", ""));
    }, sizeof(ft_string), 2));
}

FT_TEST(test_advanced_format_denied_data)
{
    return (check_allocation_failure([]()
    {
        return (adv_format_string("%0*d", static_cast<int32_t>(sizeof(ft_string)), 1));
    }, 0, 3));
}

FT_TEST(test_advanced_span_to_string_denied_growth)
{
    const char input[sizeof(ft_string)] = {};

    return (check_allocation_failure([&]()
    {
        return (adv_span_to_string(input, sizeof(input)));
    }, 0, 2));
}

static int32_t check_join_failure(const char *separator, ft_size_t second_length,
    ft_size_t reallocations)
{
    ft_vector<ft_string> strings;
    ft_string first;
    ft_string second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, strings.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize("a"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(second_length, 'b'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, strings.push_back(first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, strings.push_back(second));
    auto join = [&]()
    {
        return (adv_strjoin_vector(strings, separator));
    };
    if (reallocations == 0)
        return (check_allocation_failure(join, sizeof(ft_string)));
    return (check_allocation_failure(join, 0, 2, reallocations,
        TEST_CMA_FAILURE_REALLOCATE));
}

FT_TEST(test_advanced_strjoin_vector_denied_owner)
{
    return (check_join_failure(",", 1, 0));
}

FT_TEST(test_advanced_strjoin_vector_denied_separator)
{
    char separator[sizeof(ft_string) + 1] = {};

    ft_memset(separator, '-', sizeof(ft_string));
    return (check_join_failure(separator, 1, 1));
}

FT_TEST(test_advanced_strjoin_vector_denied_element)
{
    return (check_join_failure(",", sizeof(ft_string), 2));
}

static uint32_t g_advanced_map_calls;

static char count_map_call(uint32_t, char character)
{
    ++g_advanced_map_calls;
    return (character);
}

FT_TEST(test_advanced_strmapi_denied_before_callback)
{
    g_advanced_map_calls = 0;
    FT_ASSERT(check_allocation_failure([]()
    {
        return (ft_strmapi("abc", count_map_call));
    }, 4));
    FT_ASSERT_EQ(0U, g_advanced_map_calls);
    return (1);
}

FT_TEST(test_advanced_memdup_normalizes_zero_length)
{
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    void *result = adv_memdup("a", 0);
    const ft_bool owned = result != ft_nullptr && controller.allocation_slots == 1
        && controller.allocations[0].memory_pointer == result;
    ft_size_t size = 0;
    if (owned)
        size = controller.allocations[0].size;
    cma_free(result);
    const ft_size_t remaining = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT(owned);
    FT_ASSERT_EQ(1U, size);
    FT_ASSERT_EQ(0U, remaining);
    return (1);
}

FT_TEST(test_advanced_strndup_stops_at_terminator)
{
    const char input[] = {'a', 'b', '\0', 'x', 'y'};
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    char *result = adv_strndup(input, sizeof(input));
    const ft_bool matched = result != ft_nullptr && controller.allocation_slots == 1
        && controller.allocations[0].size == 3 && ft_memcmp(result, "ab", 3) == 0;
    cma_free(result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT(matched);
    return (1);
}

FT_TEST(test_advanced_to_string_data_denied)
{
    return (check_allocation_failure([]()
    {
        return (adv_to_string(12345));
    }, 0, 2));
}

FT_TEST(test_advanced_to_string_owner_denied)
{
    return (check_allocation_failure([]()
    {
        return (adv_to_string(12345));
    }, sizeof(ft_string)));
}

FT_TEST(test_advanced_itoa_zero_denied)
{
    return (check_allocation_failure([]()
    {
        return (adv_itoa(0));
    }, 2));
}

FT_TEST(test_advanced_itoa_digits_denied)
{
    return (check_allocation_failure([]()
    {
        return (adv_itoa(123));
    }, 4));
}

FT_TEST(test_advanced_itoa_base_hex_denied)
{
    return (check_allocation_failure([]()
    {
        return (adv_itoa_base(255, 16));
    }, 3));
}

FT_TEST(test_advanced_casefold_owner_denied)
{
    return (check_allocation_failure([]()
    {
        return (adv_locale_casefold("MiXeD", "C"));
    }, sizeof(ft_string)));
}

static int32_t check_casefold_failure(ft_size_t length, ft_size_t failure_call)
{
    char input[130] = {};
    ft_string *warmup = adv_locale_casefold("MiXeD", "C");

    FT_ASSERT(warmup != ft_nullptr);
    delete warmup;
    ft_memset(input, 'A', length);
    return (check_allocation_failure([&]()
    {
        return (adv_locale_casefold(input, "C"));
    }, 0, failure_call));
}

FT_TEST(test_advanced_casefold_short_output_denied)
{
    return (check_casefold_failure(5, 2));
}

FT_TEST(test_advanced_casefold_long_output_denied)
{
    // Some standard libraries allocate the temporary std::string outside CMA.
    // Only a failed operator new leaves a malloc marker. Output growth uses realloc.
    FT_ASSERT(check_casefold_failure(129, 2));
    if (g_cma_malloc_failure_for_test.phase != ft_nullptr)
    {
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, g_cma_malloc_failure_for_test.error);
        FT_ASSERT(g_cma_malloc_failure_for_test.size >= 130);
        FT_ASSERT(check_casefold_failure(129, 3));
    }
    FT_ASSERT(g_cma_malloc_failure_for_test.phase == ft_nullptr);
    return (1);
}

FT_TEST(test_advanced_utf16_batch_append_denied)
{
    char16_t input[256];
    ft_size_t index = 0;

    while (index < 256)
        input[index++] = 'A';
    return (check_allocation_failure([&]()
    {
        return (adv_utf16_to_utf8(input, 256));
    }, 0, 2));
}

FT_TEST(test_advanced_utf16_final_append_denied)
{
    char16_t input[128];
    ft_size_t index = 0;

    while (index < 128)
        input[index++] = 'A';
    return (check_allocation_failure([&]()
    {
        return (adv_utf16_to_utf8(input, 128));
    }, 0, 2));
}

FT_TEST(test_advanced_utf32_batch_append_denied)
{
    char32_t input[256];
    ft_size_t index = 0;

    while (index < 256)
        input[index++] = 'A';
    return (check_allocation_failure([&]()
    {
        return (adv_utf32_to_utf8(input, 256));
    }, 0, 2));
}

FT_TEST(test_advanced_utf32_final_append_denied)
{
    char32_t input[128];
    ft_size_t index = 0;

    while (index < 128)
        input[index++] = 'A';
    return (check_allocation_failure([&]()
    {
        return (adv_utf32_to_utf8(input, 128));
    }, 0, 2));
}
