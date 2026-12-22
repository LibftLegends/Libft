#include "../test_internal.hpp"
#include "../../Modules/Advanced/advanced.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Template/vector.hpp"
#include "../../Modules/Basic/limits.hpp"

FT_TEST(test_advanced_atoi_negative)
{
    int32_t *value = adv_atoi("-42");

    FT_ASSERT(value != ft_nullptr);
    const int32_t parsed = *value;
    cma_free(value);
    FT_ASSERT_EQ(-42, parsed);
    return (1);
}

FT_TEST(test_advanced_atoi_zero)
{
    int32_t *value = adv_atoi("0");

    FT_ASSERT(value != ft_nullptr);
    const int32_t parsed = *value;
    cma_free(value);
    FT_ASSERT_EQ(0, parsed);
    return (1);
}

FT_TEST(test_advanced_atoi_minimum)
{
    int32_t *value = adv_atoi("-2147483648");

    FT_ASSERT(value != ft_nullptr);
    const int32_t parsed = *value;
    cma_free(value);
    FT_ASSERT_EQ(FT_INT32_MIN, parsed);
    return (1);
}

FT_TEST(test_advanced_atoi_maximum)
{
    int32_t *value = adv_atoi("2147483647");

    FT_ASSERT(value != ft_nullptr);
    const int32_t parsed = *value;
    cma_free(value);
    FT_ASSERT_EQ(FT_INT32_MAX, parsed);
    return (1);
}

FT_TEST(test_advanced_str_to_title_case_empty_result)
{
    char *result = adv_str_to_title_case("");

    FT_ASSERT(result != ft_nullptr);
    const char first_byte = result[0];
    cma_free(result);
    FT_ASSERT_EQ('\0', first_byte);
    return (1);
}

FT_TEST(test_advanced_str_to_snake_case_empty_result)
{
    char *result = adv_str_to_snake_case("");

    FT_ASSERT(result != ft_nullptr);
    const char first_byte = result[0];
    cma_free(result);
    FT_ASSERT_EQ('\0', first_byte);
    return (1);
}

FT_TEST(test_advanced_str_to_camel_case_empty_result)
{
    char *result = adv_str_to_camel_case("");

    FT_ASSERT(result != ft_nullptr);
    const char first_byte = result[0];
    cma_free(result);
    FT_ASSERT_EQ('\0', first_byte);
    return (1);
}

FT_TEST(test_advanced_str_normalize_whitespace_empty_result)
{
    char *result = adv_str_normalize_whitespace("");

    FT_ASSERT(result != ft_nullptr);
    const char first_byte = result[0];
    cma_free(result);
    FT_ASSERT_EQ('\0', first_byte);
    return (1);
}

FT_TEST(test_advanced_substr_at_terminator_empty_result)
{
    char *result = adv_substr("abc", 3, 2);

    FT_ASSERT(result != ft_nullptr);
    const char first_byte = result[0];
    cma_free(result);
    FT_ASSERT_EQ('\0', first_byte);
    return (1);
}

FT_TEST(test_advanced_casefold_past_stack_buffer)
{
    char input[130];
    ft_size_t index = 0;

    while (index < 129)
    {
        input[index] = "AbC"[index % 3];
        ++index;
    }
    input[index] = '\0';
    ft_string *result = adv_locale_casefold(input, "C");
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(129U, result->size());
    index = 0;
    while (index < 129)
    {
        FT_ASSERT_EQ("abc"[index % 3], result->c_str()[index]);
        ++index;
    }
    delete result;
    return (1);
}

FT_TEST(test_advanced_utf16_isolated_low_surrogate)
{
    const char16_t input[] = {0xDC00, 0};

    FT_ASSERT(adv_utf16_to_utf8(input, 1) == ft_nullptr);
    return (1);
}

FT_TEST(test_advanced_utf16_pair_outside_count)
{
    const char16_t input[] = {0xD800, 0xDC00, 0};

    FT_ASSERT(adv_utf16_to_utf8(input, 1) == ft_nullptr);
    return (1);
}

FT_TEST(test_advanced_utf32_counted_embedded_null)
{
    const char32_t input[] = {'A', 0, 'B'};
    ft_string *result = adv_utf32_to_utf8(input, 3);

    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(3U, result->size());
    FT_ASSERT_EQ('A', result->c_str()[0]);
    FT_ASSERT_EQ('\0', result->c_str()[1]);
    FT_ASSERT_EQ('B', result->c_str()[2]);
    delete result;
    return (1);
}

FT_TEST(test_advanced_span_dup_embedded_null)
{
    const char input[] = {'A', 0, 'B'};
    char *result = ft_span_dup(input, sizeof(input));

    FT_ASSERT(result != ft_nullptr);
    const int32_t comparison = ft_memcmp(result, "A\0B", 4);
    cma_free(result);
    FT_ASSERT_EQ(0, comparison);
    return (1);
}

FT_TEST(test_advanced_strndup_exact_bound)
{
    char *result = adv_strndup("abc", 3);

    FT_ASSERT(result != ft_nullptr);
    const int32_t comparison = ft_memcmp(result, "abc", 4);
    cma_free(result);
    FT_ASSERT_EQ(0, comparison);
    return (1);
}

FT_TEST(test_advanced_hash_string31_stops_at_embedded_null)
{
    ft_string input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.append("A\0B", 3));
    FT_ASSERT_EQ(3U, input.size());
    FT_ASSERT_EQ(ft_hash_string31("A"), ft_hash_string31(input));
    return (1);
}

FT_TEST(test_advanced_strjoin_null_second)
{
    char *result = adv_strjoin("foo", ft_nullptr);

    FT_ASSERT(result != ft_nullptr);
    const int32_t comparison = ft_strcmp(result, "foo");
    cma_free(result);
    FT_ASSERT_EQ(0, comparison);
    return (1);
}

FT_TEST(test_advanced_split_empty_input)
{
    char **result = adv_split("", ',');

    FT_ASSERT(result != ft_nullptr);
    const ft_bool empty = result[0] == ft_nullptr;
    cma_free(result);
    FT_ASSERT(empty);
    return (1);
}

FT_TEST(test_advanced_strjoin_vector_null_separator)
{
    ft_vector<ft_string> strings;
    ft_string first;
    ft_string second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, strings.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize("alpha"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize("beta"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, strings.push_back(first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, strings.push_back(second));
    ft_string *result = adv_strjoin_vector(strings, ft_nullptr);
    FT_ASSERT(result != ft_nullptr);
    const int32_t comparison = ft_strcmp(result->c_str(), "alphabeta");
    delete result;
    FT_ASSERT_EQ(0, comparison);
    return (1);
}

FT_TEST(test_advanced_itoa_maximum)
{
    char *result = adv_itoa(FT_INT32_MAX);

    FT_ASSERT(result != ft_nullptr);
    const int32_t comparison = ft_strcmp(result, "2147483647");
    cma_free(result);
    FT_ASSERT_EQ(0, comparison);
    return (1);
}

FT_TEST(test_advanced_itoa_base_zero)
{
    char *result = adv_itoa_base(0, 16);

    FT_ASSERT(result != ft_nullptr);
    const int32_t comparison = ft_strcmp(result, "0");
    cma_free(result);
    FT_ASSERT_EQ(0, comparison);
    return (1);
}

FT_TEST(test_advanced_itoa_base_minimum_hex)
{
    char *result = adv_itoa_base(FT_INT32_MIN, 16);

    FT_ASSERT(result != ft_nullptr);
    const int32_t comparison = ft_strcmp(result, "80000000");
    cma_free(result);
    FT_ASSERT_EQ(0, comparison);
    return (1);
}

FT_TEST(test_advanced_itoa_base_maximum_decimal)
{
    char *result = adv_itoa_base(FT_INT32_MAX, 10);

    FT_ASSERT(result != ft_nullptr);
    const int32_t comparison = ft_strcmp(result, "2147483647");
    cma_free(result);
    FT_ASSERT_EQ(0, comparison);
    return (1);
}
