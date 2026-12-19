#include "../test_internal.hpp"
#include "../../Modules/Advanced/advanced.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_advanced_utf8_ascii_case_helpers)
{
    FT_ASSERT_EQ('a', ft_utf8_case_ascii_lower('A'));
    FT_ASSERT_EQ('Z', ft_utf8_case_ascii_upper('z'));
    FT_ASSERT_EQ('!', ft_utf8_case_ascii_lower('!'));
    FT_ASSERT_EQ('!', ft_utf8_case_ascii_upper('!'));
    FT_ASSERT_EQ(0x00C9U, ft_utf8_case_ascii_lower(0x00C9));
    FT_ASSERT_EQ(0x00E9U, ft_utf8_case_ascii_upper(0x00E9));
    return (1);
}

FT_TEST(test_advanced_utf8_combining_range_0300)
{
    FT_ASSERT_EQ(0, ft_utf8_is_combining_code_point(0x0300 - 1));
    FT_ASSERT_EQ(1, ft_utf8_is_combining_code_point(0x0300));
    FT_ASSERT_EQ(1, ft_utf8_is_combining_code_point(0x036F));
    FT_ASSERT_EQ(0, ft_utf8_is_combining_code_point(0x036F + 1));
    return (1);
}

FT_TEST(test_advanced_utf8_combining_range_1ab0)
{
    FT_ASSERT_EQ(0, ft_utf8_is_combining_code_point(0x1AB0 - 1));
    FT_ASSERT_EQ(1, ft_utf8_is_combining_code_point(0x1AB0));
    FT_ASSERT_EQ(1, ft_utf8_is_combining_code_point(0x1AFF));
    FT_ASSERT_EQ(0, ft_utf8_is_combining_code_point(0x1AFF + 1));
    return (1);
}

FT_TEST(test_advanced_utf8_combining_range_1dc0)
{
    FT_ASSERT_EQ(0, ft_utf8_is_combining_code_point(0x1DC0 - 1));
    FT_ASSERT_EQ(1, ft_utf8_is_combining_code_point(0x1DC0));
    FT_ASSERT_EQ(1, ft_utf8_is_combining_code_point(0x1DFF));
    FT_ASSERT_EQ(0, ft_utf8_is_combining_code_point(0x1DFF + 1));
    return (1);
}

FT_TEST(test_advanced_utf8_combining_range_20d0)
{
    FT_ASSERT_EQ(0, ft_utf8_is_combining_code_point(0x20D0 - 1));
    FT_ASSERT_EQ(1, ft_utf8_is_combining_code_point(0x20D0));
    FT_ASSERT_EQ(1, ft_utf8_is_combining_code_point(0x20FF));
    FT_ASSERT_EQ(0, ft_utf8_is_combining_code_point(0x20FF + 1));
    return (1);
}

FT_TEST(test_advanced_utf8_combining_range_fe20)
{
    FT_ASSERT_EQ(0, ft_utf8_is_combining_code_point(0xFE20 - 1));
    FT_ASSERT_EQ(1, ft_utf8_is_combining_code_point(0xFE20));
    FT_ASSERT_EQ(1, ft_utf8_is_combining_code_point(0xFE2F));
    FT_ASSERT_EQ(0, ft_utf8_is_combining_code_point(0xFE2F + 1));
    return (1);
}

FT_TEST(test_advanced_utf8_transform_stray_byte)
{
    char output[4] = "xyz";

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_utf8_transform("\x80", 1,
        output, sizeof(output), ft_utf8_case_ascii_lower));
    return (1);
}

FT_TEST(test_advanced_utf8_transform_truncated_sequence)
{
    char output[4] = "xyz";

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ft_utf8_transform("\xC3", 1,
        output, sizeof(output), ft_utf8_case_ascii_lower));
    return (1);
}

FT_TEST(test_advanced_utf8_transform_null_input)
{
    char output[4] = "xyz";

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_utf8_transform(ft_nullptr, 0,
        output, sizeof(output), ft_utf8_case_ascii_lower));
    FT_ASSERT_STR_EQ("xyz", output);
    return (1);
}

FT_TEST(test_advanced_utf8_transform_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_utf8_transform("A", 0,
        ft_nullptr, 0, ft_utf8_case_ascii_lower));
    return (1);
}

FT_TEST(test_advanced_utf8_transform_null_hook)
{
    char output[4] = "xyz";

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_utf8_transform("A", 0,
        output, sizeof(output), ft_nullptr));
    FT_ASSERT_STR_EQ("xyz", output);
    return (1);
}

FT_TEST(test_advanced_utf8_transform_alloc_stray_byte)
{
    char *output = ft_nullptr;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        ft_utf8_transform_alloc("\x80", &output, ft_utf8_case_ascii_lower));
    return (1);
}

FT_TEST(test_advanced_utf8_transform_alloc_null_input)
{
    char sentinel = '!';
    char *output = &sentinel;

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        ft_utf8_transform_alloc(ft_nullptr, &output, ft_utf8_case_ascii_lower));
    FT_ASSERT(output == &sentinel);
    return (1);
}

FT_TEST(test_advanced_utf8_transform_alloc_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        ft_utf8_transform_alloc("A", ft_nullptr, ft_utf8_case_ascii_lower));
    return (1);
}

FT_TEST(test_advanced_utf8_transform_alloc_null_hook)
{
    char sentinel = '!';
    char *output = &sentinel;

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        ft_utf8_transform_alloc("A", &output, ft_nullptr));
    FT_ASSERT(output == &sentinel);
    return (1);
}

FT_TEST(test_advanced_utf8_transform_alloc_denied_request)
{
    char sentinel = '!';
    char *output = &sentinel;

    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(1);
    const int32_t status = ft_utf8_transform_alloc("a", &output,
        ft_utf8_case_ascii_lower);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(5U, failure.size);
    FT_ASSERT_EQ(1U, failure.allocation_limit);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT(output == &sentinel);
    return (1);
}

FT_TEST(test_advanced_utf8_next_grapheme_at_end)
{
    ft_size_t index = 1;
    ft_size_t length = 99;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        ft_utf8_next_grapheme("a", 1, &index, &length));
    FT_ASSERT_EQ(1U, index);
    FT_ASSERT_EQ(99U, length);
    return (1);
}

FT_TEST(test_advanced_utf8_next_grapheme_past_end)
{
    ft_size_t index = 2;
    ft_size_t length = 99;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        ft_utf8_next_grapheme("a", 1, &index, &length));
    FT_ASSERT_EQ(2U, index);
    FT_ASSERT_EQ(99U, length);
    return (1);
}

FT_TEST(test_advanced_utf8_next_grapheme_null_input)
{
    ft_size_t index = 1;
    ft_size_t length = 99;

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        ft_utf8_next_grapheme(ft_nullptr, 0, &index, &length));
    FT_ASSERT_EQ(1U, index);
    FT_ASSERT_EQ(99U, length);
    return (1);
}

FT_TEST(test_advanced_utf8_next_grapheme_null_index)
{
    ft_size_t length = 99;

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        ft_utf8_next_grapheme("a", 1, ft_nullptr, &length));
    FT_ASSERT_EQ(99U, length);
    return (1);
}

FT_TEST(test_advanced_utf8_next_grapheme_null_output)
{
    ft_size_t index = 0;

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        ft_utf8_next_grapheme("a", 1, &index, ft_nullptr));
    FT_ASSERT_EQ(0U, index);
    return (1);
}

FT_TEST(test_advanced_utf8_next_grapheme_stray_byte)
{
    ft_size_t index = 0;
    ft_size_t length = 99;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        ft_utf8_next_grapheme("\x80", 1, &index, &length));
    FT_ASSERT_EQ(0U, index);
    FT_ASSERT_EQ(99U, length);
    return (1);
}

FT_TEST(test_advanced_utf8_duplicate_grapheme_denied_request)
{
    char sentinel = '!';
    char *output = &sentinel;
    ft_size_t index = 0;

    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(1);
    const int32_t status = ft_utf8_duplicate_grapheme("a", 1, &index, &output);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(2U, failure.size);
    FT_ASSERT_EQ(1U, failure.allocation_limit);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT(output == ft_nullptr);
    FT_ASSERT_EQ(1U, index);
    return (1);
}

FT_TEST(test_advanced_utf8_duplicate_grapheme_at_end)
{
    ft_size_t index = 1;
    char sentinel = '!';
    char *output = &sentinel;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        ft_utf8_duplicate_grapheme("a", 1, &index, &output));
    FT_ASSERT_EQ(1U, index);
    FT_ASSERT(output == ft_nullptr);
    return (1);
}

FT_TEST(test_advanced_utf8_duplicate_grapheme_past_end)
{
    ft_size_t index = 2;
    char sentinel = '!';
    char *output = &sentinel;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        ft_utf8_duplicate_grapheme("a", 1, &index, &output));
    FT_ASSERT_EQ(2U, index);
    FT_ASSERT(output == ft_nullptr);
    return (1);
}

FT_TEST(test_advanced_utf8_duplicate_grapheme_null_input)
{
    ft_size_t index = 1;
    char sentinel = '!';
    char *output = &sentinel;

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        ft_utf8_duplicate_grapheme(ft_nullptr, 0, &index, &output));
    FT_ASSERT_EQ(1U, index);
    FT_ASSERT(output == &sentinel);
    return (1);
}

FT_TEST(test_advanced_utf8_duplicate_grapheme_null_index)
{
    char sentinel = '!';
    char *output = &sentinel;

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        ft_utf8_duplicate_grapheme("a", 1, ft_nullptr, &output));
    FT_ASSERT(output == &sentinel);
    return (1);
}

FT_TEST(test_advanced_utf8_duplicate_grapheme_null_output)
{
    ft_size_t index = 0;

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        ft_utf8_duplicate_grapheme("a", 1, &index, ft_nullptr));
    FT_ASSERT_EQ(0U, index);
    return (1);
}
