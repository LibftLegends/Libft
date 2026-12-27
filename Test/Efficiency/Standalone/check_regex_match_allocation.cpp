#include "../../../Modules/Regex/regex.hpp"
#include "../../../Modules/Regex/regex_test_hooks.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include "../../../Modules/CMA/cma_internal.hpp"
#include <cstdio>

static thread_local ft_bool g_match_armed = FT_FALSE;

static void limit_match(regex_test_stage stage)
{
    if (stage != regex_test_stage::match)
        return ;
    g_regex_before_operation = ft_nullptr;
    g_cma_malloc_failure_for_test = {};
    g_match_armed = cma_set_alloc_limit(1U) == FT_ERR_SUCCESS;
    return ;
}

int main()
{
    ft_bool matched = FT_FALSE;
    if (regex_validate_pattern("a+") != FT_ERR_SUCCESS)
        return (1);
    g_regex_before_operation = limit_match;
    const int32_t result = regex_is_match("a+", "aaa", &matched);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const int32_t reset = cma_set_alloc_limit(0U);
    g_regex_before_operation = ft_nullptr;
    std::printf("armed=%d status=%d denied=%zu cap=%zu\n",
        g_match_armed, result, failure.size, failure.allocation_limit);
    if (!g_match_armed || result != FT_ERR_NO_MEMORY || matched
        || reset != FT_ERR_SUCCESS || failure.error != FT_ERR_NO_MEMORY
        || failure.allocation_limit != 1U || failure.size <= 1U
        || !failure.phase || ft_strcmp(failure.phase, "allocation limit") != 0)
        return (1);
    if (regex_is_match("a+", "aaa", &matched) != FT_ERR_SUCCESS || !matched)
        return (1);
    return (0);
}
