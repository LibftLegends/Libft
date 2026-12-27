#include "../test_internal.hpp"
#include "../../Modules/URI/uri.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

static ft_bool uri_field_matches(const char *actual, const char *expected)
{
    if (expected == ft_nullptr)
        return (actual == ft_nullptr);
    return (actual != ft_nullptr && ft_strcmp(actual, expected) == 0);
}

static int32_t uri_expect_fields(const char *input, ft_size_t size, const char *scheme,
    const char *user, const char *host, const char *port, const char *path,
    const char *query, const char *fragment)
{
    uri_components parts{};
    const int32_t result = uri_parse(input, size, &parts);
    const int32_t error = uri_get_error();
    const ft_bool matches = uri_field_matches(parts.scheme, scheme)
        && uri_field_matches(parts.userinfo, user) && uri_field_matches(parts.host, host)
        && uri_field_matches(parts.port, port) && uri_field_matches(parts.path, path)
        && uri_field_matches(parts.query, query) && uri_field_matches(parts.fragment, fragment);

    uri_components_destroy(&parts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error);
    FT_ASSERT(matches);
    return (1);
}

// UPN-01
FT_TEST(test_uri_parse_bare_scheme)
{
    return (uri_expect_fields("urn:", 4U,
        "urn", ft_nullptr, ft_nullptr, ft_nullptr,
        "", ft_nullptr, ft_nullptr));
}

// UPN-02
FT_TEST(test_uri_parse_bare_authority)
{
    return (uri_expect_fields("https://example.test", 20U,
        "https", ft_nullptr, "example.test", ft_nullptr,
        "", ft_nullptr, ft_nullptr));
}

// UPN-03
FT_TEST(test_uri_parse_scheme_punctuation)
{
    return (uri_expect_fields("A+1.-:asset", 11U,
        "A+1.-", ft_nullptr, ft_nullptr, ft_nullptr,
        "asset", ft_nullptr, ft_nullptr));
}

// UPN-04
FT_TEST(test_uri_parse_colon_absolute_path)
{
    return (uri_expect_fields("/folder:name", 12U,
        ft_nullptr, ft_nullptr, ft_nullptr, ft_nullptr,
        "/folder:name", ft_nullptr, ft_nullptr));
}

// UPN-05
FT_TEST(test_uri_parse_colon_relative_path)
{
    return (uri_expect_fields("folder/item:name", 16U,
        ft_nullptr, ft_nullptr, ft_nullptr, ft_nullptr,
        "folder/item:name", ft_nullptr, ft_nullptr));
}

// UPN-06
FT_TEST(test_uri_parse_bounded_prefix)
{
    return (uri_expect_fields("abc?later", 3U,
        ft_nullptr, ft_nullptr, ft_nullptr, ft_nullptr,
        "abc", ft_nullptr, ft_nullptr));
}

// UPN-07
FT_TEST(test_uri_parse_scheme_relative)
{
    return (uri_expect_fields("//example.test/path", 19U,
        ft_nullptr, ft_nullptr, "example.test", ft_nullptr,
        "/path", ft_nullptr, ft_nullptr));
}

// UPN-08
FT_TEST(test_uri_parse_query_only)
{
    return (uri_expect_fields("?mode=fast", 10U,
        ft_nullptr, ft_nullptr, ft_nullptr, ft_nullptr,
        "", "mode=fast", ft_nullptr));
}

// UPN-09
FT_TEST(test_uri_parse_fragment_only)
{
    return (uri_expect_fields("#notes", 6U,
        ft_nullptr, ft_nullptr, ft_nullptr, ft_nullptr,
        "", ft_nullptr, "notes"));
}

// UPN-10
FT_TEST(test_uri_parse_empty_null_span)
{
    return (uri_expect_fields(ft_nullptr, 0U,
        ft_nullptr, ft_nullptr, ft_nullptr, ft_nullptr,
        "", ft_nullptr, ft_nullptr));
}

// UPN-11
FT_TEST(test_uri_parse_empty_live_span)
{
    return (uri_expect_fields("ignored", 0U,
        ft_nullptr, ft_nullptr, ft_nullptr, ft_nullptr,
        "", ft_nullptr, ft_nullptr));
}

// UPN-12
FT_TEST(test_uri_parse_user_without_port)
{
    return (uri_expect_fields("https://user:pass@example.test/path", 35U,
        "https", "user:pass", "example.test", ft_nullptr,
        "/path", ft_nullptr, ft_nullptr));
}

// UPN-13
FT_TEST(test_uri_parse_empty_query)
{
    return (uri_expect_fields("/path?", 6U,
        ft_nullptr, ft_nullptr, ft_nullptr, ft_nullptr,
        "/path", "", ft_nullptr));
}

// UPN-14
FT_TEST(test_uri_parse_empty_fragment)
{
    return (uri_expect_fields("/path#", 6U,
        ft_nullptr, ft_nullptr, ft_nullptr, ft_nullptr,
        "/path", ft_nullptr, ""));
}

// URI-R01
FT_TEST(test_uri_parse_bracketed_host)
{
    return (uri_expect_fields("http://[::1]/", 13U,
        "http", ft_nullptr, "[::1]", ft_nullptr,
        "/", ft_nullptr, ft_nullptr));
}

// URI-R02
FT_TEST(test_uri_parse_bracketed_port)
{
    return (uri_expect_fields("https://user@[::1]:8443/a", 25U,
        "https", "user", "[::1]", "8443",
        "/a", ft_nullptr, ft_nullptr));
}

// URI-O01
FT_TEST(test_uri_parse_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, uri_parse("x", 1U, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, uri_get_error());
    return (1);
}

// URI-O02
FT_TEST(test_uri_parse_null_nonempty)
{
    uri_components parts{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, uri_parse(ft_nullptr, 1U, &parts));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, uri_get_error());
    return (1);
}

// URI-O03
FT_TEST(test_uri_parse_oversized_span)
{
    uri_components parts{};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, uri_parse("x", FT_SYSTEM_SIZE_MAX, &parts));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, uri_get_error());
    return (1);
}
