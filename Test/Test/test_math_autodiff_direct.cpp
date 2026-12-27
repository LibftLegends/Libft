#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/ft_dual_number.hpp"
#include <cmath>
#include <memory>

static ft_dual_number *single_square(const ft_dual_number &input, void *)
{
    return (input * input);
}

// MATH-AD-01
FT_TEST(test_math_autodiff_direct_constant)
{
    ft_dual_number *raw = ft_dual_number::constant(2.5);
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_DOUBLE_EQ(2.5, result->value());
    FT_ASSERT_DOUBLE_EQ(0.0, result->derivative());
    return (1);
}

// MATH-AD-02
FT_TEST(test_math_autodiff_direct_variable)
{
    ft_dual_number *raw = ft_dual_number::variable(2.5);
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_DOUBLE_EQ(2.5, result->value());
    FT_ASSERT_DOUBLE_EQ(1.0, result->derivative());
    return (1);
}

// MATH-AD-03
FT_TEST(test_math_autodiff_direct_sum)
{
    ft_dual_number left;
    ft_dual_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize(2, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize(5, 7));
    ft_dual_number *raw = left + right;
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_DOUBLE_EQ(7.0, result->value());
    FT_ASSERT_DOUBLE_EQ(10.0, result->derivative());
    return (1);
}

// MATH-AD-04
FT_TEST(test_math_autodiff_direct_difference)
{
    ft_dual_number left;
    ft_dual_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize(5, 7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize(2, 3));
    ft_dual_number *raw = left - right;
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_DOUBLE_EQ(3.0, result->value());
    FT_ASSERT_DOUBLE_EQ(4.0, result->derivative());
    return (1);
}

// MATH-AD-05
FT_TEST(test_math_autodiff_direct_product)
{
    ft_dual_number left;
    ft_dual_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize(2, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize(5, 7));
    ft_dual_number *raw = left * right;
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_DOUBLE_EQ(10.0, result->value());
    FT_ASSERT_DOUBLE_EQ(29.0, result->derivative());
    return (1);
}

// MATH-AD-06
FT_TEST(test_math_autodiff_direct_quotient)
{
    ft_dual_number left;
    ft_dual_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize(6, 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize(2, 1));
    ft_dual_number *raw = left / right;
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_DOUBLE_EQ(3.0, result->value());
    FT_ASSERT_DOUBLE_EQ(0.5, result->derivative());
    return (1);
}

// MATH-AD-07
FT_TEST(test_math_autodiff_direct_epsilon)
{
    ft_dual_number left;
    ft_dual_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize(6, 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize(1e-12, 0));
    const ft_dual_number_proxy ratio = left / right;
    FT_ASSERT_EQ(FT_ERR_DIVIDE_BY_ZERO, ratio.get_error());
    return (1);
}

// MATH-AD-08
FT_TEST(test_math_autodiff_direct_sin)
{
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(0.5, 2.0));
    ft_dual_number *raw = input.apply_sin();
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_DOUBLE_EQ(std::sin(0.5), result->value());
    FT_ASSERT_DOUBLE_EQ(2.0 * std::cos(0.5), result->derivative());
    return (1);
}

// MATH-AD-09
FT_TEST(test_math_autodiff_direct_cos)
{
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(0.5, 2.0));
    ft_dual_number *raw = input.apply_cos();
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_DOUBLE_EQ(std::cos(0.5), result->value());
    FT_ASSERT_DOUBLE_EQ(-2.0 * std::sin(0.5), result->derivative());
    return (1);
}

// MATH-AD-10
FT_TEST(test_math_autodiff_direct_exp)
{
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(1.0, 2.0));
    ft_dual_number *raw = input.apply_exp();
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_DOUBLE_EQ(std::exp(1.0), result->value());
    FT_ASSERT_DOUBLE_EQ(2.0 * std::exp(1.0), result->derivative());
    return (1);
}

// MATH-AD-11
FT_TEST(test_math_autodiff_direct_log)
{
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(2.0, 3.0));
    ft_dual_number *raw = input.apply_log();
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_DOUBLE_EQ(std::log(2.0), result->value());
    FT_ASSERT_DOUBLE_EQ(1.5, result->derivative());
    return (1);
}

// MATH-AD-12
FT_TEST(test_math_autodiff_direct_square)
{
    double value = 21.0;
    double slope = -9.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_univariate(
        single_square, 3.0, &value, &slope, ft_nullptr));
    FT_ASSERT_DOUBLE_EQ(9.0, value);
    FT_ASSERT_DOUBLE_EQ(6.0, slope);
    return (1);
}

// MATH-AD-13
FT_TEST(test_math_autodiff_direct_null_callback)
{
    double value = 21.0;
    double slope = -9.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, math_autodiff_univariate(
        ft_nullptr, 3.0, &value, &slope, ft_nullptr));
    FT_ASSERT_DOUBLE_EQ(21.0, value);
    FT_ASSERT_DOUBLE_EQ(-9.0, slope);
    return (1);
}

// MATH-AD-14
FT_TEST(test_math_autodiff_direct_null_value)
{
    double value = 21.0;
    double slope = -9.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, math_autodiff_univariate(
        single_square, 3.0, ft_nullptr, &slope, ft_nullptr));
    FT_ASSERT_DOUBLE_EQ(21.0, value);
    FT_ASSERT_DOUBLE_EQ(-9.0, slope);
    return (1);
}

// MATH-AD-15
FT_TEST(test_math_autodiff_direct_null_derivative)
{
    double value = 21.0;
    double slope = -9.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, math_autodiff_univariate(
        single_square, 3.0, &value, ft_nullptr, ft_nullptr));
    FT_ASSERT_DOUBLE_EQ(21.0, value);
    FT_ASSERT_DOUBLE_EQ(-9.0, slope);
    return (1);
}

// MATH-AD-16
FT_TEST(test_math_autodiff_direct_gradient_null_callback)
{
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(11.0));
    double value = 21.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, math_autodiff_gradient(ft_nullptr,
        point, gradient, &value, ft_nullptr));
    FT_ASSERT_DOUBLE_EQ(21.0, value);
    FT_ASSERT_EQ(1U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(11.0, gradient[0]);
    return (1);
}
