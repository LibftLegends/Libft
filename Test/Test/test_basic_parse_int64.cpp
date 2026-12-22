#include "../test_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_basic_parse_int64)
{
    char *end_pointer;
    int64_t value;

    end_pointer = ft_nullptr;
    value = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        ft_parse_int64("-9223372036854775808!", &end_pointer, &value));
    FT_ASSERT_EQ(FT_LLONG_MIN, value);
    FT_ASSERT_EQ('!', *end_pointer);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        ft_parse_int64("9223372036854775808", ft_nullptr, &value));
    return (1);
}

FT_TEST(test_basic_parse_int64_accepts_positive_limit_and_plus_sign)
{
    int64_t value;
    char *end_pointer;

    value = 0;
    end_pointer = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        ft_parse_int64("+9223372036854775807!", &end_pointer, &value));
    FT_ASSERT_EQ(FT_LLONG_MAX, value);
    FT_ASSERT_EQ('!', *end_pointer);
    return (1);
}

FT_TEST(test_basic_parse_int64_preserves_output_on_failure)
{
    int64_t value;

    value = 123;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        ft_parse_int64("-9223372036854775809", ft_nullptr, &value));
    FT_ASSERT_EQ(123, value);
    value = 456;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        ft_parse_int64("no digits", ft_nullptr, &value));
    FT_ASSERT_EQ(456, value);
    return (1);
}
