#include "../test_internal.hpp"
#include "../../Modules/URI/uri.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "test_uri_allocations.hpp"

static int32_t uri_normalize_failure(ft_size_t call, ft_size_t size)
{
    uri_allocation_probe probe;
    const char input[] = "http://example.test/a";

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.begin(call));
    FT_ASSERT_EQ(ft_nullptr, uri_normalize(input, sizeof(input) - 1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, uri_get_error());
    FT_ASSERT(probe.denied(call, size));
    FT_ASSERT_EQ(5U, probe.sizes[0]);
    FT_ASSERT_EQ(13U, probe.sizes[1]);
    FT_ASSERT_EQ(3U, probe.sizes[2]);
    char *result = uri_normalize(input, sizeof(input) - 1U);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uri_get_error());
    FT_ASSERT_EQ(0, ft_strcmp(result, input));
    cma_free(result);
    FT_ASSERT_EQ(0U, probe.controller.allocation_slots);
    return (1);
}

// URI-R21
FT_TEST(test_uri_normalize_parse_failure)
{
    return (uri_normalize_failure(3U, 3U));
}

// URI-O05
FT_TEST(test_uri_normalize_assembly_failure)
{
    FT_ASSERT(uri_normalize_failure(4U, 22U));
    uri_allocation_probe probe;
    const char input[] = "http://example.test/a";

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.begin());
    cma_set_alloc_limit(21U);
    char *result = uri_normalize(input, sizeof(input) - 1U);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(ft_nullptr, result);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, uri_get_error());
    FT_ASSERT_EQ(3U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.controller.allocation_slots);
    FT_ASSERT_EQ(22U, failure.size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT(failure.phase != ft_nullptr);
    FT_ASSERT_EQ(0, ft_strcmp(failure.phase, "allocation limit"));
    return (1);
}

// URI-O09
FT_TEST(test_uri_encode_allocation_retry)
{
    const uint8_t space = ' ';
    uri_allocation_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.begin(1U));
    FT_ASSERT_EQ(ft_nullptr, uri_percent_encode_component(&space, 1U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, uri_get_error());
    FT_ASSERT(probe.denied(1U, 4U));
    char *output = uri_percent_encode_component(&space, 1U, FT_FALSE);
    FT_ASSERT(output != ft_nullptr);
    FT_ASSERT_EQ(0, ft_strcmp(output, "%20"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uri_get_error());
    cma_free(output);
    FT_ASSERT_EQ(0U, probe.controller.allocation_slots);
    return (1);
}

// URI-O17
FT_TEST(test_uri_decode_allocation_retry)
{
    ft_size_t length = 99U;
    uri_allocation_probe probe;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.begin(1U));
    FT_ASSERT_EQ(ft_nullptr, uri_percent_decode_component("%20", 3U, &length));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, uri_get_error());
    FT_ASSERT_EQ(0U, length);
    FT_ASSERT(probe.denied(1U, 4U));
    uint8_t *output = uri_percent_decode_component("%20", 3U, &length);
    FT_ASSERT(output != ft_nullptr);
    FT_ASSERT_EQ(1U, length);
    FT_ASSERT_EQ(' ', output[0]);
    FT_ASSERT_EQ(0U, output[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uri_get_error());
    cma_free(output);
    FT_ASSERT_EQ(0U, probe.controller.allocation_slots);
    return (1);
}
