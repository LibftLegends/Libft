#include "../test_internal.hpp"
#include "../../Modules/Math/math.hpp"
#include "test_math_lock_trace.hpp"
#include <cmath>

#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"

// POLY-G-01
FT_TEST(test_math_guard_math_polynomial_evaluate_coefficients_uninitialised)
{
    ft_vector<double> input;
    double result = 8.0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_polynomial_evaluate",
        "ft_vector::", [&]() { (void)math_polynomial_evaluate(input, 0.5, result); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-02
FT_TEST(test_math_guard_math_polynomial_evaluate_coefficients_destroyed)
{
    ft_vector<double> input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    double result = 8.0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_polynomial_evaluate",
        "ft_vector::", [&]() { (void)math_polynomial_evaluate(input, 0.5, result); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-03
FT_TEST(test_math_guard_math_polynomial_find_root_newton_coefficients_uninitialised)
{
    ft_vector<double> input;
    double result = 8.0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_polynomial_find_root_newton",
        "ft_vector::", [&]() { (void)math_polynomial_find_root_newton(input, 0.5, 0.00001, 16U, result); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-04
FT_TEST(test_math_guard_math_polynomial_find_root_newton_coefficients_destroyed)
{
    ft_vector<double> input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    double result = 8.0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_polynomial_find_root_newton",
        "ft_vector::", [&]() { (void)math_polynomial_find_root_newton(input, 0.5, 0.00001, 16U, result); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-05
FT_TEST(test_math_guard_math_polynomial_lagrange_interpolate_x_values_uninitialised)
{
    ft_vector<double> x;
    ft_vector<double> y;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.push_back(2.0));
    double result = 8.0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_polynomial_lagrange_interpolate",
        "ft_vector::", [&]() { (void)math_polynomial_lagrange_interpolate(x, y, 0.5, result); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-06
FT_TEST(test_math_guard_math_polynomial_lagrange_interpolate_x_values_destroyed)
{
    ft_vector<double> x;
    ft_vector<double> y;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.push_back(2.0));
    double result = 8.0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_polynomial_lagrange_interpolate",
        "ft_vector::", [&]() { (void)math_polynomial_lagrange_interpolate(x, y, 0.5, result); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-07
FT_TEST(test_math_guard_math_polynomial_lagrange_interpolate_y_values_uninitialised)
{
    ft_vector<double> x;
    ft_vector<double> y;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.push_back(2.0));
    double result = 8.0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_polynomial_lagrange_interpolate",
        "ft_vector::", [&]() { (void)math_polynomial_lagrange_interpolate(x, y, 0.5, result); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-08
FT_TEST(test_math_guard_math_polynomial_lagrange_interpolate_y_values_destroyed)
{
    ft_vector<double> x;
    ft_vector<double> y;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.push_back(2.0));
    double result = 8.0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_polynomial_lagrange_interpolate",
        "ft_vector::", [&]() { (void)math_polynomial_lagrange_interpolate(x, y, 0.5, result); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-09
FT_TEST(test_math_guard_math_bezier_evaluate_control_points_uninitialised)
{
    ft_vector<double> input;
    double result = 8.0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_bezier_evaluate",
        "ft_vector::", [&]() { (void)math_bezier_evaluate(input, 0.5, result); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-10
FT_TEST(test_math_guard_math_bezier_evaluate_control_points_destroyed)
{
    ft_vector<double> input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    double result = 8.0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_bezier_evaluate",
        "ft_vector::", [&]() { (void)math_bezier_evaluate(input, 0.5, result); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-11
FT_TEST(test_math_guard_math_bezier_evaluate_vector2_control_points_uninitialised)
{
    ft_vector<vector2> input;
    vector2 result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(8.0, 9.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_bezier_evaluate_vector2",
        "ft_vector::", [&]() { (void)math_bezier_evaluate_vector2(input, 0.5, result); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-12
FT_TEST(test_math_guard_math_bezier_evaluate_vector2_control_points_destroyed)
{
    ft_vector<vector2> input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    vector2 result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(8.0, 9.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_bezier_evaluate_vector2",
        "ft_vector::", [&]() { (void)math_bezier_evaluate_vector2(input, 0.5, result); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-13
FT_TEST(test_math_guard_ft_cubic_spline_build_knots_uninitialised)
{
    ft_vector<double> x;
    ft_vector<double> y;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.push_back(2.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_cubic_spline_build",
        "ft_vector::", [&]() { (void)ft_cubic_spline_build(x, y); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-14
FT_TEST(test_math_guard_ft_cubic_spline_build_knots_destroyed)
{
    ft_vector<double> x;
    ft_vector<double> y;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.push_back(2.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_cubic_spline_build",
        "ft_vector::", [&]() { (void)ft_cubic_spline_build(x, y); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-15
FT_TEST(test_math_guard_ft_cubic_spline_build_sample_values_uninitialised)
{
    ft_vector<double> x;
    ft_vector<double> y;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.push_back(2.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_cubic_spline_build",
        "ft_vector::", [&]() { (void)ft_cubic_spline_build(x, y); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-16
FT_TEST(test_math_guard_ft_cubic_spline_build_sample_values_destroyed)
{
    ft_vector<double> x;
    ft_vector<double> y;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, y.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, x.push_back(2.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_cubic_spline_build",
        "ft_vector::", [&]() { (void)ft_cubic_spline_build(x, y); },
        []() { return (FT_TRUE); }));
    return (1);
}

// POLY-G-17
FT_TEST(test_math_guard_ft_cubic_spline_evaluate_spline_uninitialised)
{
    ft_cubic_spline owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_cubic_spline_evaluate",
        [&]() { (void)ft_cubic_spline_evaluate(owner, 0.5); }));
    return (1);
}

// POLY-G-18
FT_TEST(test_math_guard_ft_cubic_spline_evaluate_spline_destroyed)
{
    ft_cubic_spline owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_cubic_spline_evaluate",
        [&]() { (void)ft_cubic_spline_evaluate(owner, 0.5); }));
    return (1);
}

// POLY-G-19
FT_TEST(test_math_guard_ft_cubic_spline_enable_thread_safety_spline_uninitialised)
{
    ft_cubic_spline owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_cubic_spline::enable_thread_safety",
        [&]() { (void)owner.enable_thread_safety(); }));
    return (1);
}

// POLY-G-20
FT_TEST(test_math_guard_ft_cubic_spline_enable_thread_safety_spline_destroyed)
{
    ft_cubic_spline owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_cubic_spline::enable_thread_safety",
        [&]() { (void)owner.enable_thread_safety(); }));
    return (1);
}

// POLY-G-21
FT_TEST(test_math_guard_ft_cubic_spline_disable_thread_safety_spline_uninitialised)
{
    ft_cubic_spline owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_cubic_spline::disable_thread_safety",
        [&]() { (void)owner.disable_thread_safety(); }));
    return (1);
}

// POLY-G-22
FT_TEST(test_math_guard_ft_cubic_spline_disable_thread_safety_spline_destroyed)
{
    ft_cubic_spline owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_cubic_spline::disable_thread_safety",
        [&]() { (void)owner.disable_thread_safety(); }));
    return (1);
}

// POLY-G-23
FT_TEST(test_math_guard_ft_cubic_spline_is_thread_safe_spline_uninitialised)
{
    ft_cubic_spline owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_cubic_spline::is_thread_safe",
        [&]() { (void)owner.is_thread_safe(); }));
    return (1);
}

// POLY-G-24
FT_TEST(test_math_guard_ft_cubic_spline_is_thread_safe_spline_destroyed)
{
    ft_cubic_spline owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_cubic_spline::is_thread_safe",
        [&]() { (void)owner.is_thread_safe(); }));
    return (1);
}
