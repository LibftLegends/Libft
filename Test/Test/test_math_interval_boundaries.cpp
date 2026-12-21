#include "../test_internal.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/math_interval.hpp"

FT_TEST(test_math_interval_singleton)
{
    const ft_interval result = ft_interval_create(2.5, 2.5);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, result._error_code);
    FT_ASSERT_DOUBLE_EQ(2.5, result.lower);
    FT_ASSERT_DOUBLE_EQ(2.5, result.upper);
    return (1);
}

FT_TEST(test_math_interval_measurement)
{
    const ft_interval result = ft_interval_from_measurement(3.0, 0.25);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, result._error_code);
    FT_ASSERT_DOUBLE_EQ(2.75, result.lower);
    FT_ASSERT_DOUBLE_EQ(3.25, result.upper);
    return (1);
}

FT_TEST(test_math_interval_subtract)
{
    const ft_interval result = ft_interval_subtract(
        ft_interval_create(2, 5), ft_interval_create(1, 3));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, result._error_code);
    FT_ASSERT_DOUBLE_EQ(-1, result.lower);
    FT_ASSERT_DOUBLE_EQ(4, result.upper);
    return (1);
}

FT_TEST(test_math_interval_negative_sensitivity)
{
    const ft_interval input = ft_interval_create(2, 4);
    const double sensitivity = -2;
    const ft_interval result = ft_interval_propagate_linear(&input, &sensitivity, 1);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, result._error_code);
    FT_ASSERT_DOUBLE_EQ(-8, result.lower);
    FT_ASSERT_DOUBLE_EQ(-4, result.upper);
    return (1);
}

FT_TEST(test_math_interval_zero_widen)
{
    const ft_interval result = ft_interval_widen(ft_interval_create(2, 4), 0);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, result._error_code);
    FT_ASSERT_DOUBLE_EQ(2, result.lower);
    FT_ASSERT_DOUBLE_EQ(4, result.upper);
    return (1);
}

FT_TEST(test_math_interval_contains_lower_endpoint)
{
    const ft_interval input = ft_interval_create(2, 4);

    FT_ASSERT_EQ(1, ft_interval_contains(input, 2));
    return (1);
}

FT_TEST(test_math_interval_contains_upper_endpoint)
{
    const ft_interval input = ft_interval_create(2, 4);

    FT_ASSERT_EQ(1, ft_interval_contains(input, 4));
    return (1);
}

FT_TEST(test_math_interval_success_message)
{
    const ft_interval input = ft_interval_create(2, 4);

    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_SUCCESS), ft_interval_get_error_str(&input));
    return (1);
}

FT_TEST(test_math_interval_success_status)
{
    const ft_interval input = ft_interval_create(2, 4);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_interval_get_error(&input));
    return (1);
}

FT_TEST(test_math_interval_reversed_message)
{
    const ft_interval input = ft_interval_create(3, -1);

    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_INVALID_ARGUMENT), ft_interval_get_error_str(&input));
    return (1);
}

FT_TEST(test_math_interval_reversed_status)
{
    const ft_interval input = ft_interval_create(3, -1);

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_interval_get_error(&input));
    return (1);
}
