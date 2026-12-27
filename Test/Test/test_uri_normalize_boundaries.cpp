#include "../test_internal.hpp"
#include "../../Modules/URI/uri.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

static int32_t uri_check_normalized(const char *input, ft_size_t length,
    const char *expected, int32_t status)
{
    char *result = uri_normalize(input, length);
    const int32_t error = uri_get_error();
    ft_bool matches = result == ft_nullptr;
    if (expected != ft_nullptr)
        matches = result != ft_nullptr && ft_strcmp(result, expected) == 0;
    cma_free(result);
    FT_ASSERT_EQ(status, error);
    FT_ASSERT(matches);
    return (1);
}

// UPN-15
FT_TEST(test_uri_normalize_case_boundaries)
{
    return (uri_check_normalized("HTTP://User@Example.TEST:80/Asset?Key=Value#Top", 47U,
        "http://User@example.test:80/Asset?Key=Value#Top", FT_ERR_SUCCESS));
}

// UPN-16
FT_TEST(test_uri_normalize_relative_host)
{
    return (uri_check_normalized("//Example.TEST/Asset", 20U,
        "//example.test/Asset", FT_ERR_SUCCESS));
}

// UPN-17
FT_TEST(test_uri_normalize_reserved_escape)
{
    return (uri_check_normalized("/a%3fb", 6U,
        "/a%3Fb", FT_ERR_SUCCESS));
}

// UPN-18
FT_TEST(test_uri_normalize_middle_dot)
{
    return (uri_check_normalized("a/./b", 5U,
        "a/b", FT_ERR_SUCCESS));
}

// UPN-19
FT_TEST(test_uri_normalize_leading_dot)
{
    return (uri_check_normalized("./asset", 7U,
        "asset", FT_ERR_SUCCESS));
}

// UPN-20
FT_TEST(test_uri_normalize_root_dot)
{
    return (uri_check_normalized("https://example.test/./", 23U,
        "https://example.test/", FT_ERR_SUCCESS));
}

// UPN-21
FT_TEST(test_uri_normalize_empty_segments)
{
    return (uri_check_normalized("https://example.test/a//b/", 26U,
        "https://example.test/a//b/", FT_ERR_SUCCESS));
}

// UPN-22
FT_TEST(test_uri_normalize_tail_escapes)
{
    return (uri_check_normalized("HTTP://Example.TEST/a?word=%7e#%6d", 34U,
        "http://example.test/a?word=%7e#%6d", FT_ERR_SUCCESS));
}

// URI-R06
FT_TEST(test_uri_normalize_null_nonempty)
{
    return (uri_check_normalized(ft_nullptr, 1U,
        ft_nullptr, FT_ERR_INVALID_ARGUMENT));
}

// URI-R07
FT_TEST(test_uri_normalize_empty_null)
{
    return (uri_check_normalized(ft_nullptr, 0U,
        "", FT_ERR_SUCCESS));
}

// URI-R08
FT_TEST(test_uri_normalize_empty_live)
{
    return (uri_check_normalized("unused", 0U,
        "", FT_ERR_SUCCESS));
}

// URI-R09
FT_TEST(test_uri_normalize_empty_query)
{
    return (uri_check_normalized("/path?", 6U,
        "/path?", FT_ERR_SUCCESS));
}

// URI-R10
FT_TEST(test_uri_normalize_empty_fragment)
{
    return (uri_check_normalized("/path#", 6U,
        "/path#", FT_ERR_SUCCESS));
}

// URI-R11
FT_TEST(test_uri_normalize_oversized)
{
    return (uri_check_normalized("x", FT_SYSTEM_SIZE_MAX,
        ft_nullptr, FT_ERR_OUT_OF_RANGE));
}

// URI-R20
FT_TEST(test_uri_normalize_unmatched_bracket)
{
    return (uri_check_normalized("https://[::1/a", 14U,
        ft_nullptr, FT_ERR_INVALID_ARGUMENT));
}
