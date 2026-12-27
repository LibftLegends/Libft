#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Math/math_interval.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cstring>

#include <limits>

// MATH-FFT-01
FT_TEST(test_math_fft_shape_empty)
{
    ft_vector<double> real;
    ft_vector<double> imag;
    ft_vector<double> out;
    ft_vector<double> phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.push_back(12.0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, math_fft(real, imag, out, phase));
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(1U, phase.size());
    FT_ASSERT_DOUBLE_EQ(11.0, out[0]);
    FT_ASSERT_DOUBLE_EQ(12.0, phase[0]);
    return (1);
}

// MATH-FFT-02
FT_TEST(test_math_fft_shape_three)
{
    ft_vector<double> real;
    ft_vector<double> imag;
    ft_vector<double> out;
    ft_vector<double> phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.push_back(12.0));
    real.resize(3U, 5.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.get_error());
    imag.resize(3U, -2.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, math_fft(real, imag, out, phase));
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(1U, phase.size());
    FT_ASSERT_DOUBLE_EQ(11.0, out[0]);
    FT_ASSERT_DOUBLE_EQ(12.0, phase[0]);
    return (1);
}

// MATH-FFT-03
FT_TEST(test_math_fft_shape_unequal)
{
    ft_vector<double> real;
    ft_vector<double> imag;
    ft_vector<double> out;
    ft_vector<double> phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.push_back(12.0));
    real.resize(2U, 5.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.get_error());
    imag.resize(1U, -2.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, math_fft(real, imag, out, phase));
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(1U, phase.size());
    FT_ASSERT_DOUBLE_EQ(11.0, out[0]);
    FT_ASSERT_DOUBLE_EQ(12.0, phase[0]);
    return (1);
}

// MATH-FFT-04
FT_TEST(test_math_ifft_shape_empty)
{
    ft_vector<double> real;
    ft_vector<double> imag;
    ft_vector<double> out;
    ft_vector<double> phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.push_back(12.0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, math_ifft(real, imag, out, phase));
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(1U, phase.size());
    FT_ASSERT_DOUBLE_EQ(11.0, out[0]);
    FT_ASSERT_DOUBLE_EQ(12.0, phase[0]);
    return (1);
}

// MATH-FFT-05
FT_TEST(test_math_ifft_shape_three)
{
    ft_vector<double> real;
    ft_vector<double> imag;
    ft_vector<double> out;
    ft_vector<double> phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.push_back(12.0));
    real.resize(3U, 5.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.get_error());
    imag.resize(3U, -2.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, math_ifft(real, imag, out, phase));
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(1U, phase.size());
    FT_ASSERT_DOUBLE_EQ(11.0, out[0]);
    FT_ASSERT_DOUBLE_EQ(12.0, phase[0]);
    return (1);
}

// MATH-FFT-06
FT_TEST(test_math_ifft_shape_unequal)
{
    ft_vector<double> real;
    ft_vector<double> imag;
    ft_vector<double> out;
    ft_vector<double> phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.push_back(12.0));
    real.resize(2U, 5.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.get_error());
    imag.resize(1U, -2.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, math_ifft(real, imag, out, phase));
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(1U, phase.size());
    FT_ASSERT_DOUBLE_EQ(11.0, out[0]);
    FT_ASSERT_DOUBLE_EQ(12.0, phase[0]);
    return (1);
}

// MATH-FFT-07
FT_TEST(test_math_fft_shape_singleton)
{
    ft_vector<double> real;
    ft_vector<double> imag;
    ft_vector<double> out;
    ft_vector<double> phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.push_back(12.0));
    real.resize(1U, 5.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.get_error());
    imag.resize(1U, -2.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_fft(real, imag, out, phase));
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(1U, phase.size());
    FT_ASSERT_DOUBLE_EQ(5.0, out[0]);
    FT_ASSERT_DOUBLE_EQ(-2.0, phase[0]);
    return (1);
}

// MATH-FFT-08
FT_TEST(test_math_ifft_shape_singleton)
{
    ft_vector<double> real;
    ft_vector<double> imag;
    ft_vector<double> out;
    ft_vector<double> phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.push_back(12.0));
    real.resize(1U, 5.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.get_error());
    imag.resize(1U, -2.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_ifft(real, imag, out, phase));
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(1U, phase.size());
    FT_ASSERT_DOUBLE_EQ(5.0, out[0]);
    FT_ASSERT_DOUBLE_EQ(-2.0, phase[0]);
    return (1);
}

// MATH-CONV-01
FT_TEST(test_math_convolution_empty_first)
{
    ft_vector<double> left;
    ft_vector<double> right;
    ft_vector<double> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.push_back(17.0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, math_convolution(left, right, result));
    FT_ASSERT_EQ(1U, result.size());
    FT_ASSERT_DOUBLE_EQ(17.0, result[0]);
    return (1);
}

// MATH-CONV-02
FT_TEST(test_math_convolution_empty_second)
{
    ft_vector<double> left;
    ft_vector<double> right;
    ft_vector<double> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.push_back(17.0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, math_convolution(left, right, result));
    FT_ASSERT_EQ(1U, result.size());
    FT_ASSERT_DOUBLE_EQ(17.0, result[0]);
    return (1);
}

// MATH-CONV-03
FT_TEST(test_math_convolution_replace_second)
{
    ft_vector<double> left;
    ft_vector<double> right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.push_back(-1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.push_back(4.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_convolution(left, right, right));
    FT_ASSERT_EQ(3U, right.size());
    FT_ASSERT_DOUBLE_EQ(6.0, right[0]);
    FT_ASSERT_DOUBLE_EQ(5.0, right[1]);
    FT_ASSERT_DOUBLE_EQ(-4.0, right[2]);
    FT_ASSERT_EQ(2U, left.size());
    FT_ASSERT_DOUBLE_EQ(2.0, left[0]);
    FT_ASSERT_DOUBLE_EQ(-1.0, left[1]);
    return (1);
}

// MATH-INT-01
FT_TEST(test_math_interval_denominator_lower_zero)
{
    const ft_interval top = ft_interval_create(2.0, 3.0);
    const ft_interval bottom = ft_interval_create(0.0, 1.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, top._error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bottom._error_code);
    const ft_interval quotient = ft_interval_divide(top, bottom);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, quotient._error_code);
    return (1);
}

// MATH-INT-02
FT_TEST(test_math_interval_denominator_upper_zero)
{
    const ft_interval top = ft_interval_create(2.0, 3.0);
    const ft_interval bottom = ft_interval_create(-1.0, 0.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, top._error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bottom._error_code);
    const ft_interval quotient = ft_interval_divide(top, bottom);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, quotient._error_code);
    return (1);
}

// MATH-INT-03
FT_TEST(test_math_interval_denominator_indeterminate)
{
    const double inf = std::numeric_limits<double>::infinity();
    const ft_interval top = ft_interval_create(inf, inf);
    const ft_interval bottom = ft_interval_create(inf, inf);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, top._error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bottom._error_code);
    const ft_interval quotient = ft_interval_divide(top, bottom);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, quotient._error_code);
    return (1);
}
