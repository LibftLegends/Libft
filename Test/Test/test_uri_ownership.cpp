#include "../test_internal.hpp"
#include "../../Modules/URI/uri.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "test_uri_allocations.hpp"

static const char *const g_uri_complete = "https://user@example.test:8443/a?x=1#end";

static ft_bool uri_all_null(const uri_components &parts)
{
    return (!parts.scheme && !parts.userinfo && !parts.host && !parts.port
        && !parts.path && !parts.query && !parts.fragment);
}

static ft_bool uri_text_is(const char *text, const char *expected)
{
    return (text != ft_nullptr && ft_strcmp(text, expected) == 0);
}

static ft_bool uri_complete_matches(const uri_components &parts)
{
    return (uri_text_is(parts.scheme, "https") && uri_text_is(parts.userinfo, "user")
        && uri_text_is(parts.host, "example.test") && uri_text_is(parts.port, "8443")
        && uri_text_is(parts.path, "/a") && uri_text_is(parts.query, "x=1")
        && uri_text_is(parts.fragment, "end"));
}

// URI-L01
FT_TEST(test_uri_reset_non_owned_fields)
{
    char bytes[] = "abcdefg";
    uri_components parts{bytes, bytes + 1, bytes + 2, bytes + 3,
        bytes + 4, bytes + 5, bytes + 6};
    uri_allocation_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.begin());
    uri_components_reset(&parts);
    FT_ASSERT(uri_all_null(parts));
    FT_ASSERT_EQ(0U, probe.frees);
    FT_ASSERT_EQ(0, ft_strcmp(bytes, "abcdefg"));
    return (1);
}

// URI-L02
FT_TEST(test_uri_destroy_complete_fields)
{
    uri_components parts{};
    uri_allocation_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uri_parse(g_uri_complete, ft_strlen_size_t(g_uri_complete), &parts));
    FT_ASSERT(uri_complete_matches(parts));
    FT_ASSERT_EQ(7U, probe.controller.allocation_slots);
    uri_components_destroy(&parts);
    FT_ASSERT(uri_all_null(parts));
    FT_ASSERT_EQ(7U, probe.frees);
    FT_ASSERT_EQ(0U, probe.controller.allocation_slots);
    return (1);
}

static int32_t uri_parse_denial(const char *input, ft_size_t call, ft_size_t bytes)
{
    uri_components parts{};
    uri_allocation_probe probe;
    const ft_size_t size = ft_strlen_size_t(input);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.begin(call));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, uri_parse(input, size, &parts));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, uri_get_error());
    FT_ASSERT(uri_all_null(parts));
    FT_ASSERT(probe.denied(call, bytes));
    FT_ASSERT_EQ(call - 1U, probe.frees);
    uri_components_destroy(&parts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uri_parse(input, size, &parts));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uri_get_error());
    if (input == g_uri_complete)
        FT_ASSERT(uri_complete_matches(parts));
    else if (call == 2U)
    {
        FT_ASSERT(uri_text_is(parts.scheme, "https") && uri_text_is(parts.host, "example.test")
            && uri_text_is(parts.path, "/path") && !parts.userinfo && !parts.port
            && !parts.query && !parts.fragment);
    }
    else
    {
        FT_ASSERT(uri_text_is(parts.scheme, "https") && uri_text_is(parts.userinfo, "user")
            && uri_text_is(parts.host, "[::1]") && uri_text_is(parts.port, "8443")
            && uri_text_is(parts.path, "/a") && !parts.query && !parts.fragment);
    }
    uri_components_destroy(&parts);
    FT_ASSERT_EQ(0U, probe.controller.allocation_slots);
    return (1);
}

// URI-L03
FT_TEST(test_uri_allocation_scheme)
{
    return (uri_parse_denial(g_uri_complete, 1U, 6U));
}

// URI-L04
FT_TEST(test_uri_allocation_user)
{
    return (uri_parse_denial(g_uri_complete, 2U, 5U));
}

// URI-L05
FT_TEST(test_uri_allocation_host)
{
    return (uri_parse_denial(g_uri_complete, 3U, 13U));
}

// URI-L06
FT_TEST(test_uri_allocation_port)
{
    return (uri_parse_denial(g_uri_complete, 4U, 5U));
}

// URI-L07
FT_TEST(test_uri_allocation_path)
{
    return (uri_parse_denial(g_uri_complete, 5U, 3U));
}

// URI-L08
FT_TEST(test_uri_allocation_query)
{
    return (uri_parse_denial(g_uri_complete, 6U, 4U));
}

// URI-L09
FT_TEST(test_uri_allocation_fragment)
{
    return (uri_parse_denial(g_uri_complete, 7U, 4U));
}

// URI-R04
FT_TEST(test_uri_allocation_bracket_host)
{
    return (uri_parse_denial("https://user@[::1]:8443/a", 3U, 6U));
}

// URI-R05
FT_TEST(test_uri_allocation_bracket_port)
{
    return (uri_parse_denial("https://user@[::1]:8443/a", 4U, 5U));
}

// UPN-L06
FT_TEST(test_uri_allocation_bare_host)
{
    return (uri_parse_denial("https://example.test/path", 2U, 13U));
}

static int32_t uri_malformed_authority(const char *input, ft_size_t allocated)
{
    uri_components parts{};
    uri_allocation_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.begin());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, uri_parse(input, ft_strlen_size_t(input), &parts));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, uri_get_error());
    FT_ASSERT(uri_all_null(parts));
    FT_ASSERT_EQ(allocated, probe.attempts);
    FT_ASSERT_EQ(allocated, probe.frees);
    FT_ASSERT_EQ(0U, probe.controller.allocation_slots);
    return (1);
}

// URI-O04
FT_TEST(test_uri_unmatched_bracket_releases_user)
{
    return (uri_malformed_authority("https://user@[::1/path", 2U));
}

// URI-R03
FT_TEST(test_uri_bracket_suffix_releases_host)
{
    return (uri_malformed_authority("https://user@[::1]x/path", 3U));
}

// UPN-L01
FT_TEST(test_uri_second_destroy_no_work)
{
    uri_components parts{};
    uri_allocation_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uri_parse(g_uri_complete, ft_strlen_size_t(g_uri_complete), &parts));
    uri_components_destroy(&parts);
    FT_ASSERT_EQ(0U, probe.controller.allocation_slots);
    const ft_size_t frees = probe.frees;
    const ft_size_t attempts = probe.attempts;
    uri_components_destroy(&parts);
    FT_ASSERT(uri_all_null(parts));
    FT_ASSERT_EQ(frees, probe.frees);
    FT_ASSERT_EQ(attempts, probe.attempts);
    FT_ASSERT_EQ(0U, probe.controller.allocation_slots);
    return (1);
}

// UPN-L02
FT_TEST(test_uri_reparse_after_destroy)
{
    uri_components parts{};
    uri_allocation_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uri_parse(g_uri_complete, ft_strlen_size_t(g_uri_complete), &parts));
    uri_components_destroy(&parts);
    FT_ASSERT_EQ(0U, probe.controller.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uri_parse("next?q", 6U, &parts));
    FT_ASSERT(!parts.scheme && !parts.userinfo && !parts.host && !parts.port && !parts.fragment);
    FT_ASSERT(uri_text_is(parts.path, "next") && uri_text_is(parts.query, "q"));
    FT_ASSERT_EQ(2U, probe.controller.allocation_slots);
    uri_components_destroy(&parts);
    FT_ASSERT_EQ(0U, probe.controller.allocation_slots);
    return (1);
}

// UPN-L03
FT_TEST(test_uri_destroy_relative_path_only)
{
    uri_components parts{};
    uri_allocation_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uri_parse("next", 4U, &parts));
    FT_ASSERT(uri_text_is(parts.path, "next"));
    FT_ASSERT_EQ(1U, probe.controller.allocation_slots);
    uri_components_destroy(&parts);
    FT_ASSERT(uri_all_null(parts));
    FT_ASSERT_EQ(1U, probe.frees);
    FT_ASSERT_EQ(0U, probe.controller.allocation_slots);
    return (1);
}

// UPN-L04
FT_TEST(test_uri_null_components_reset)
{
    uri_allocation_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.begin());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, uri_parse("x", 1U, ft_nullptr));
    uri_components_reset(ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, uri_get_error());
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.frees);
    return (1);
}

// UPN-L05
FT_TEST(test_uri_null_components_destroy)
{
    uri_allocation_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.begin());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, uri_parse("x", 1U, ft_nullptr));
    uri_components_destroy(ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, uri_get_error());
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.frees);
    return (1);
}
