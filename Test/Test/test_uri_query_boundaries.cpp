#include "../test_internal.hpp"
#include "../../Modules/URI/uri.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include <thread>

static int32_t uri_expect_query(const char *query, ft_size_t size, const char *key,
    ft_size_t key_size, const char *expected, int32_t status)
{
    char *value = uri_query_get_value(query, size, key, key_size);
    const int32_t error = uri_get_error();
    ft_bool matches = value == ft_nullptr;
    if (expected != ft_nullptr)
        matches = value != ft_nullptr && ft_strcmp(value, expected) == 0;
    cma_free(value);
    FT_ASSERT_EQ(status, error);
    FT_ASSERT(matches);
    return (1);
}

// URI-O18
FT_TEST(test_uri_get_null_query)
{
    return (uri_expect_query(ft_nullptr, 1U, "flag", 4U,
        ft_nullptr, FT_ERR_INVALID_ARGUMENT));
}

// URI-O19
FT_TEST(test_uri_get_null_key)
{
    return (uri_expect_query("a=b", 3U, ft_nullptr, 1U,
        ft_nullptr, FT_ERR_INVALID_ARGUMENT));
}

// URI-O20
FT_TEST(test_uri_get_oversize_query)
{
    return (uri_expect_query("x", FT_SYSTEM_SIZE_MAX, "x", 1U,
        ft_nullptr, FT_ERR_OUT_OF_RANGE));
}

// URI-O21
FT_TEST(test_uri_get_oversize_key)
{
    return (uri_expect_query("x", 1U, "x", FT_SYSTEM_SIZE_MAX,
        ft_nullptr, FT_ERR_OUT_OF_RANGE));
}

// URI-O22
FT_TEST(test_uri_get_malformed_match)
{
    return (uri_expect_query("a=1&b=%FG", 9U, "b", 1U,
        ft_nullptr, FT_ERR_INVALID_ARGUMENT));
}

// URI-R16
FT_TEST(test_uri_get_explicit_empty_value)
{
    return (uri_expect_query("key=", 4U, "key", 3U,
        "", FT_ERR_SUCCESS));
}

// URI-R17
FT_TEST(test_uri_get_empty_live_query)
{
    return (uri_expect_query("", 0U, "x", 1U,
        ft_nullptr, FT_ERR_NOT_FOUND));
}

// UQF-01
FT_TEST(test_uri_get_escaped_key)
{
    return (uri_expect_query("first%20name=Ada", 16U, "first name", 10U,
        "Ada", FT_ERR_SUCCESS));
}

// UQF-02
FT_TEST(test_uri_get_literal_plus)
{
    return (uri_expect_query("name=Ada+Lovelace", 17U, "name", 4U,
        "Ada+Lovelace", FT_ERR_SUCCESS));
}

// UQF-03
FT_TEST(test_uri_get_additional_equals)
{
    return (uri_expect_query("range=start=end", 15U, "range", 5U,
        "start=end", FT_ERR_SUCCESS));
}

// UQF-04
FT_TEST(test_uri_get_empty_null_query)
{
    return (uri_expect_query(ft_nullptr, 0U, "x", 1U,
        ft_nullptr, FT_ERR_NOT_FOUND));
}

// UQF-07
FT_TEST(test_uri_get_case_sensitive)
{
    return (uri_expect_query("Mode=fast", 9U, "mode", 4U,
        ft_nullptr, FT_ERR_NOT_FOUND));
}

// URI-R12
FT_TEST(test_uri_has_null_empty)
{
    FT_ASSERT_EQ(FT_FALSE, uri_query_has_key(ft_nullptr, 0U, "flag", 4U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, uri_get_error());
    return (1);
}

// URI-R13
FT_TEST(test_uri_has_oversized_query)
{
    FT_ASSERT_EQ(FT_FALSE, uri_query_has_key("x", FT_SYSTEM_SIZE_MAX, "x", 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, uri_get_error());
    return (1);
}

// URI-R14
FT_TEST(test_uri_has_oversized_key)
{
    FT_ASSERT_EQ(FT_FALSE, uri_query_has_key("x", 1U, "x", FT_SYSTEM_SIZE_MAX));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, uri_get_error());
    return (1);
}

// UQF-05
FT_TEST(test_uri_has_skip_empty_pair)
{
    FT_ASSERT_EQ(FT_TRUE, uri_query_has_key("flag&&tail=value", 16U, "tail", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uri_get_error());
    return (1);
}

// UQF-06
FT_TEST(test_uri_has_second_escape_invalid)
{
    FT_ASSERT_EQ(FT_FALSE, uri_query_has_key("key=%41%ZZ", 10U, "key", 3U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, uri_get_error());
    return (1);
}

// URI-O23
FT_TEST(test_uri_error_description)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, uri_parse("a", 1U, ft_nullptr));
    const char *description = uri_get_error_str();
    FT_ASSERT(description != ft_nullptr);
    FT_ASSERT_EQ(0, ft_strcmp(description, ft_strerror(FT_ERR_INVALID_ARGUMENT)));
    return (1);
}

// UDI-01
FT_TEST(test_uri_worker_error_is_thread_local)
{
    int32_t result = FT_ERR_SUCCESS;
    int32_t error = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_TRUE, uri_query_has_key("a=b", 3U, "a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uri_get_error());
    std::thread worker([&result, &error]()
    {
        result = uri_parse("x", 1U, ft_nullptr);
        error = uri_get_error();
        return ;
    });
    worker.join();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uri_get_error());
    return (1);
}
