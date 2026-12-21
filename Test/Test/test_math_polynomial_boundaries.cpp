#include "../test_internal.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cmath>
#include "../../Modules/Math/ft_cubic_spline.hpp"
#include "../../Modules/Template/vector.hpp"
#include <limits>

FT_TEST(test_math_polynomial_empty_coefficients)
{
    double result = 77.0;
    ft_vector<double> coefficients;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, coefficients.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        math_polynomial_evaluate(coefficients, 2.0, result));
    FT_ASSERT_DOUBLE_EQ(0, result);
    return (1);
}

static int32_t check_newton_failure(double tolerance, ft_size_t iterations,
    int32_t expected_error, double expected_root)
{
    double root = 77.0;
    ft_vector<double> coefficients;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, coefficients.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, coefficients.push_back(-2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, coefficients.push_back(0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, coefficients.push_back(1));
    FT_ASSERT_EQ(expected_error, math_polynomial_find_root_newton(
        coefficients, 1.0, tolerance, iterations, root));
    FT_ASSERT_DOUBLE_EQ(expected_root, root);
    return (1);
}

FT_TEST(test_math_polynomial_newton_zero_iterations)
{
    return (check_newton_failure(1e-9, 0,
        FT_ERR_INVALID_ARGUMENT, 0.0));
}

FT_TEST(test_math_polynomial_newton_iteration_limit)
{
    return (check_newton_failure(1e-9, 1,
        FT_ERR_INVALID_OPERATION, 1.5));
}

FT_TEST(test_math_polynomial_newton_zero_tolerance)
{
    return (check_newton_failure(0.0, 8,
        FT_ERR_INVALID_ARGUMENT, 0.0));
}

FT_TEST(test_math_polynomial_newton_nan_tolerance)
{
    return (check_newton_failure(std::numeric_limits<double>::quiet_NaN(), 8,
        FT_ERR_INVALID_ARGUMENT, 0.0));
}

FT_TEST(test_math_polynomial_negative_discriminant)
{
    double first = 5;
    double second = 7;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        math_polynomial_solve_quadratic(1, 0, 1, first, second));
    FT_ASSERT_DOUBLE_EQ(0, first);
    FT_ASSERT_DOUBLE_EQ(0, second);
    return (1);
}

FT_TEST(test_math_polynomial_lagrange_unequal_lengths)
{
    double result = 77.0;
    ft_vector<double> knots;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, knots.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, knots.push_back(0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, knots.push_back(1));
    ft_vector<double> samples;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, samples.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, samples.push_back(2));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        math_polynomial_lagrange_interpolate(knots, samples, 0.5, result));
    FT_ASSERT_DOUBLE_EQ(0, result);
    return (1);
}

FT_TEST(test_math_polynomial_bezier_negative_parameter)
{
    double result = 77.0;
    ft_vector<double> controls;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, controls.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controls.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controls.push_back(3));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        math_bezier_evaluate(controls, -0.25, result));
    FT_ASSERT_DOUBLE_EQ(0, result);
    return (1);
}

FT_TEST(test_math_polynomial_vector_bezier_preserves_result)
{
    ft_vector<vector2> controls;
    const vector2 first(1, 2);
    const vector2 second(3, 4);
    vector2 result(11, 13);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, controls.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controls.push_back(first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, controls.push_back(second));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        math_bezier_evaluate_vector2(controls, -0.25, result));
    FT_ASSERT_DOUBLE_EQ(11, result.get_x());
    FT_ASSERT_DOUBLE_EQ(13, result.get_y());
    return (1);
}

FT_TEST(test_math_polynomial_spline_two_knots)
{
    ft_vector<double> knots;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, knots.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, knots.push_back(0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, knots.push_back(2));
    ft_vector<double> samples;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, samples.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, samples.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, samples.push_back(5));
    ft_cubic_spline *spline = ft_cubic_spline_build(knots, samples);
    FT_ASSERT(spline != ft_nullptr);
    const double result = ft_cubic_spline_evaluate(*spline, 0.5);
    delete spline;
    FT_ASSERT_DOUBLE_EQ(2, result);
    return (1);
}

FT_TEST(test_math_polynomial_spline_three_knots)
{
    ft_vector<double> knots;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, knots.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, knots.push_back(0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, knots.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, knots.push_back(2));
    ft_vector<double> samples;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, samples.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, samples.push_back(0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, samples.push_back(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, samples.push_back(0));
    ft_cubic_spline *spline = ft_cubic_spline_build(knots, samples);
    FT_ASSERT(spline != ft_nullptr);
    const double result = ft_cubic_spline_evaluate(*spline, 0.5);
    delete spline;
    FT_ASSERT_DOUBLE_EQ(0.6875, result);
    return (1);
}

static double linear_sample(double value, void *)
{
    return (value);
}

static double invalid_midpoint(double value, void *)
{
    if (std::fabs(value - 0.5) < 1e-12)
        return (std::numeric_limits<double>::quiet_NaN());
    return (value);
}

static double counting_quartic(double value, void *context)
{
    ft_size_t *calls = static_cast<ft_size_t *>(context);

    ++(*calls);
    return (1e6 * value * value * value * value);
}

FT_TEST(test_math_polynomial_zero_subdivisions)
{
    double result = 77.0;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        math_integrate_trapezoidal(linear_sample, ft_nullptr, 0, 1, 0, result));
    FT_ASSERT_DOUBLE_EQ(0, result);
    return (1);
}

FT_TEST(test_math_polynomial_reversed_bounds)
{
    double result = 77.0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        math_integrate_trapezoidal(linear_sample, ft_nullptr, 1, 0, 2, result));
    FT_ASSERT_DOUBLE_EQ(-0.5, result);
    return (1);
}

FT_TEST(test_math_polynomial_trapezoidal_nan_midpoint)
{
    double result = 77.0;

    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION,
        math_integrate_trapezoidal(invalid_midpoint, ft_nullptr, 0, 1, 2, result));
    FT_ASSERT_DOUBLE_EQ(0, result);
    return (1);
}

FT_TEST(test_math_polynomial_simpson_nan_midpoint)
{
    double result = 77.0;

    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION,
        math_integrate_simpson(invalid_midpoint, ft_nullptr, 0, 1, 1e-9, result));
    FT_ASSERT_DOUBLE_EQ(0, result);
    return (1);
}

FT_TEST(test_math_polynomial_simpson_refinement_limit)
{
    ft_size_t calls = 0;
    double result = 77;
    const double expected = 200000.0 + 2e6 / (15.0 * std::pow(1024.0, 4));

    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION,
        math_integrate_simpson(counting_quartic, &calls, 0, 1, 1e-9, result));
    FT_ASSERT_EQ(1025U, calls);
    FT_ASSERT(std::fabs(result - expected) < 1e-8);
    return (1);
}
