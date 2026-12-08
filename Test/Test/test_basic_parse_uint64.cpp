#include "../test_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_basic_parse_uint64_accepts_exact_limit_and_reports_suffix)
{
    uint64_t value = 0U;
    char *end_pointer = ft_nullptr;

    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        ft_parse_uint64("  +18446744073709551615!", &end_pointer, &value));
    FT_ASSERT_EQ(UINT64_MAX, value);
    FT_ASSERT(end_pointer != ft_nullptr);
    FT_ASSERT_EQ('!', *end_pointer);
    return (1);
}

FT_TEST(test_basic_parse_uint64_distinguishes_invalid_input_from_overflow)
{
    const char negative_input[] = "-1";
    const char overflow_input[] = "18446744073709551616";
    uint64_t value = 71U;
    char *end_pointer = ft_nullptr;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        ft_parse_uint64(negative_input, &end_pointer, &value));
    FT_ASSERT(end_pointer == negative_input);
    FT_ASSERT_EQ(static_cast<uint64_t>(71U), value);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        ft_parse_uint64(overflow_input, &end_pointer, &value));
    FT_ASSERT(end_pointer == overflow_input + 19);
    FT_ASSERT_EQ(static_cast<uint64_t>(71U), value);
    return (1);
}
