#include "../test_internal.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_cma_failure_injection.hpp"
#include <cstring>

static int32_t check_long_fold(test_cma_failure_operation operation)
{
    test_cma_failure_controller memory{};
    char input[130] = {};
    char expected[130] = {};
    std::memset(input, 'A', 129U);
    std::memset(expected, 'a', 129U);
    ft_string warm;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, warm.initialize());
    FT_ASSERT_EQ(0, su_locale_casefold("ABC", "C", warm));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(memory));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(memory));
    ft_bool preserved = FT_FALSE;
    ft_bool recovered = FT_FALSE;
    ft_size_t attempts = 0U;
    ft_size_t growth = 0U;
    ft_size_t denied = 0U;
    {
        ft_string output;
        if (output.initialize("old") == FT_ERR_SUCCESS
            && test_cma_failure_controller_fail_next(memory, operation) == FT_ERR_SUCCESS)
        {
            const ft_size_t live = memory.allocation_slots;
            const ft_size_t allocations = memory.allocation_attempts;
            const ft_size_t reallocations = memory.reallocation_attempts;
            const int32_t status = su_locale_casefold(input, "C", output);
            attempts = memory.allocation_attempts - allocations;
            growth = memory.reallocation_attempts - reallocations;
            denied = memory.denied_size;
            preserved = status == -1 && live == 1U && memory.allocation_slots == live
                && output.size() == 3U && std::memcmp(output.c_str(), "old", 4U) == 0;
            recovered = su_locale_casefold(input, "C", output) == 0 && output.size() == 129U
                && std::memcmp(output.c_str(), expected, sizeof(expected)) == 0;
        }
    }
    const ft_size_t remaining = memory.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(memory));
    FT_ASSERT(preserved && recovered);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_EQ(1U, attempts);
    if (operation == TEST_CMA_FAILURE_ALLOCATE)
    {
        FT_ASSERT_EQ(130U, denied);
        FT_ASSERT_EQ(0U, growth);
    }
    else
    {
        FT_ASSERT_EQ(259U, denied);
        FT_ASSERT_EQ(1U, growth);
    }
    return (1);
}

// SHL-14
FT_TEST(test_system_utils_locale_stack_capacity)
{
    char input[129] = {};
    char expected[129] = {};
    std::memset(input, 'A', 128U);
    std::memset(expected, 'a', 128U);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(160U, 'x'));
    FT_ASSERT_EQ(0, su_locale_casefold("warm", "C", output));
    cma_set_alloc_limit(1U);
    const int32_t result = su_locale_casefold(input, "C", output);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(128U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), expected, sizeof(expected)));
    return (1);
}

// SHL-15
FT_TEST(test_system_utils_locale_above_stack)
{
    char input[130] = {};
    char expected[130] = {};
    std::memset(input, 'B', 129U);
    std::memset(expected, 'b', 129U);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(0, su_locale_casefold(input, "C", output));
    FT_ASSERT_EQ(129U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), expected, sizeof(expected)));
    return (1);
}

// SHL-16
FT_TEST(test_system_utils_locale_temporary_failure)
{
    return (check_long_fold(TEST_CMA_FAILURE_ALLOCATE));
}

// SHL-17
FT_TEST(test_system_utils_locale_output_failure)
{
    return (check_long_fold(TEST_CMA_FAILURE_REALLOCATE));
}
