#include "../test_internal.hpp"
#include "../../Modules/Regex/regex.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include <locale>
#include "test_cma_failure_injection.hpp"

namespace
{
struct regex_memory_scope
{
    test_cma_failure_controller memory = {};

    ~regex_memory_scope()
    {
        if (memory.active)
            (void)test_cma_failure_controller_end(memory);
    }
};
}

// REG-R01
FT_TEST(test_regex_replace_growth_denied)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_validate_pattern("a"));
    regex_memory_scope scope;
    test_cma_failure_controller &memory = scope.memory;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(memory));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(memory));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(""));
    char *original = output._data;
    const ft_size_t capacity = output._capacity;
    FT_ASSERT(original && capacity < 2U);
    FT_ASSERT_EQ(1U, memory.allocation_slots);
    FT_ASSERT_EQ(original, memory.allocations[0].memory_pointer);
    const ft_size_t attempts = memory.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(memory,
        TEST_CMA_FAILURE_REALLOCATE));
    const int32_t result = regex_replace_all("a", "bb", "a", &output);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(attempts + 1U, memory.reallocation_attempts);
    FT_ASSERT(memory.denied_size >= 3U);
    FT_ASSERT(output.is_initialised() && output.empty());
    FT_ASSERT_EQ(original, output._data);
    FT_ASSERT_EQ(capacity, output._capacity);
    FT_ASSERT_EQ(0, output.c_str()[0]);
    FT_ASSERT_EQ(1U, memory.allocation_slots);
    FT_ASSERT_EQ(original, memory.allocations[0].memory_pointer);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_replace_all("a", "bb", "a", &output));
    FT_ASSERT_EQ(0, ft_strcmp(output.c_str(), "bb"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(0U, memory.allocation_slots);
    return (1);
}
