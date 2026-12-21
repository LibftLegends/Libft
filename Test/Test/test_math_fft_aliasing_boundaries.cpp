#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Math/math.hpp"

FT_TEST(test_math_fft_aliasing_mfst_01_math_fft_r_i_r_i_)
{
    ft_vector<double> input_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(2.0));
    ft_vector<double> input_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(4.0));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_fft(input_real, input_imaginary, input_real, input_imaginary));
    FT_ASSERT_EQ(2U, input_real.size());
    FT_ASSERT_DOUBLE_EQ(3.0, input_real[0]);
    FT_ASSERT_DOUBLE_EQ(-1.0, input_real[1]);
    FT_ASSERT_EQ(2U, input_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(7.0, input_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(-1.0, input_imaginary[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_02_math_ifft_r_i_i_r_)
{
    ft_vector<double> input_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(2.0));
    ft_vector<double> input_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(4.0));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_ifft(input_real, input_imaginary, input_imaginary, input_real));
    FT_ASSERT_EQ(2U, input_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(1.5, input_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(-0.5, input_imaginary[1]);
    FT_ASSERT_EQ(2U, input_real.size());
    FT_ASSERT_DOUBLE_EQ(3.5, input_real[0]);
    FT_ASSERT_DOUBLE_EQ(-0.5, input_real[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_03_math_fft_r_i_r_p_)
{
    ft_vector<double> input_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(2.0));
    ft_vector<double> input_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(4.0));
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(9.0));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_fft(input_real, input_imaginary, input_real, output_imaginary));
    FT_ASSERT_EQ(2U, input_real.size());
    FT_ASSERT_DOUBLE_EQ(3.0, input_real[0]);
    FT_ASSERT_DOUBLE_EQ(-1.0, input_real[1]);
    FT_ASSERT_EQ(2U, output_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(7.0, output_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(-1.0, output_imaginary[1]);
    FT_ASSERT_EQ(2U, input_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(3.0, input_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(4.0, input_imaginary[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_04_math_fft_r_i_o_i_)
{
    ft_vector<double> input_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(2.0));
    ft_vector<double> input_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(4.0));
    ft_vector<double> output_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(9.0));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_fft(input_real, input_imaginary, output_real, input_imaginary));
    FT_ASSERT_EQ(2U, output_real.size());
    FT_ASSERT_DOUBLE_EQ(3.0, output_real[0]);
    FT_ASSERT_DOUBLE_EQ(-1.0, output_real[1]);
    FT_ASSERT_EQ(2U, input_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(7.0, input_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(-1.0, input_imaginary[1]);
    FT_ASSERT_EQ(2U, input_real.size());
    FT_ASSERT_DOUBLE_EQ(1.0, input_real[0]);
    FT_ASSERT_DOUBLE_EQ(2.0, input_real[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_05_math_fft_r_i_i_p_)
{
    ft_vector<double> input_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(2.0));
    ft_vector<double> input_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(4.0));
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(9.0));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_fft(input_real, input_imaginary, input_imaginary, output_imaginary));
    FT_ASSERT_EQ(2U, input_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(3.0, input_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(-1.0, input_imaginary[1]);
    FT_ASSERT_EQ(2U, output_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(7.0, output_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(-1.0, output_imaginary[1]);
    FT_ASSERT_EQ(2U, input_real.size());
    FT_ASSERT_DOUBLE_EQ(1.0, input_real[0]);
    FT_ASSERT_DOUBLE_EQ(2.0, input_real[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_06_math_fft_r_i_o_r_)
{
    ft_vector<double> input_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(2.0));
    ft_vector<double> input_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(4.0));
    ft_vector<double> output_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(9.0));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_fft(input_real, input_imaginary, output_real, input_real));
    FT_ASSERT_EQ(2U, output_real.size());
    FT_ASSERT_DOUBLE_EQ(3.0, output_real[0]);
    FT_ASSERT_DOUBLE_EQ(-1.0, output_real[1]);
    FT_ASSERT_EQ(2U, input_real.size());
    FT_ASSERT_DOUBLE_EQ(7.0, input_real[0]);
    FT_ASSERT_DOUBLE_EQ(-1.0, input_real[1]);
    FT_ASSERT_EQ(2U, input_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(3.0, input_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(4.0, input_imaginary[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_07_math_ifft_r_i_r_p_)
{
    ft_vector<double> input_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(2.0));
    ft_vector<double> input_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(4.0));
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(9.0));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_ifft(input_real, input_imaginary, input_real, output_imaginary));
    FT_ASSERT_EQ(2U, input_real.size());
    FT_ASSERT_DOUBLE_EQ(1.5, input_real[0]);
    FT_ASSERT_DOUBLE_EQ(-0.5, input_real[1]);
    FT_ASSERT_EQ(2U, output_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(3.5, output_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(-0.5, output_imaginary[1]);
    FT_ASSERT_EQ(2U, input_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(3.0, input_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(4.0, input_imaginary[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_08_math_ifft_r_i_o_i_)
{
    ft_vector<double> input_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(2.0));
    ft_vector<double> input_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(4.0));
    ft_vector<double> output_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(9.0));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_ifft(input_real, input_imaginary, output_real, input_imaginary));
    FT_ASSERT_EQ(2U, output_real.size());
    FT_ASSERT_DOUBLE_EQ(1.5, output_real[0]);
    FT_ASSERT_DOUBLE_EQ(-0.5, output_real[1]);
    FT_ASSERT_EQ(2U, input_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(3.5, input_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(-0.5, input_imaginary[1]);
    FT_ASSERT_EQ(2U, input_real.size());
    FT_ASSERT_DOUBLE_EQ(1.0, input_real[0]);
    FT_ASSERT_DOUBLE_EQ(2.0, input_real[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_09_math_ifft_r_i_i_p_)
{
    ft_vector<double> input_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(2.0));
    ft_vector<double> input_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(4.0));
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(9.0));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_ifft(input_real, input_imaginary, input_imaginary, output_imaginary));
    FT_ASSERT_EQ(2U, input_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(1.5, input_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(-0.5, input_imaginary[1]);
    FT_ASSERT_EQ(2U, output_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(3.5, output_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(-0.5, output_imaginary[1]);
    FT_ASSERT_EQ(2U, input_real.size());
    FT_ASSERT_DOUBLE_EQ(1.0, input_real[0]);
    FT_ASSERT_DOUBLE_EQ(2.0, input_real[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_10_math_ifft_r_i_o_r_)
{
    ft_vector<double> input_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(2.0));
    ft_vector<double> input_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(4.0));
    ft_vector<double> output_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(9.0));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_ifft(input_real, input_imaginary, output_real, input_real));
    FT_ASSERT_EQ(2U, output_real.size());
    FT_ASSERT_DOUBLE_EQ(1.5, output_real[0]);
    FT_ASSERT_DOUBLE_EQ(-0.5, output_real[1]);
    FT_ASSERT_EQ(2U, input_real.size());
    FT_ASSERT_DOUBLE_EQ(3.5, input_real[0]);
    FT_ASSERT_DOUBLE_EQ(-0.5, input_real[1]);
    FT_ASSERT_EQ(2U, input_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(3.0, input_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(4.0, input_imaginary[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_11_math_fft_r_r_o_p_)
{
    ft_vector<double> input_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(2.0));
    ft_vector<double> output_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(9.0));
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(9.0));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_fft(input_real, input_real, output_real, output_imaginary));
    FT_ASSERT_EQ(2U, output_real.size());
    FT_ASSERT_DOUBLE_EQ(3.0, output_real[0]);
    FT_ASSERT_DOUBLE_EQ(-1.0, output_real[1]);
    FT_ASSERT_EQ(2U, output_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(3.0, output_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(-1.0, output_imaginary[1]);
    FT_ASSERT_EQ(2U, input_real.size());
    FT_ASSERT_DOUBLE_EQ(1.0, input_real[0]);
    FT_ASSERT_DOUBLE_EQ(2.0, input_real[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_12_math_ifft_r_r_o_p_)
{
    ft_vector<double> input_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(2.0));
    ft_vector<double> output_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(9.0));
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(9.0));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_ifft(input_real, input_real, output_real, output_imaginary));
    FT_ASSERT_EQ(2U, output_real.size());
    FT_ASSERT_DOUBLE_EQ(1.5, output_real[0]);
    FT_ASSERT_DOUBLE_EQ(-0.5, output_real[1]);
    FT_ASSERT_EQ(2U, output_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(1.5, output_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(-0.5, output_imaginary[1]);
    FT_ASSERT_EQ(2U, input_real.size());
    FT_ASSERT_DOUBLE_EQ(1.0, input_real[0]);
    FT_ASSERT_DOUBLE_EQ(2.0, input_real[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_13_math_ifft_r_i_o_o_)
{
    ft_vector<double> input_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_real.push_back(2.0));
    ft_vector<double> input_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_imaginary.push_back(4.0));
    ft_vector<double> output_real;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(9.0));

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, math_ifft(input_real, input_imaginary, output_real, output_real));
    FT_ASSERT_EQ(1U, output_real.size());
    FT_ASSERT_DOUBLE_EQ(9.0, output_real[0]);
    FT_ASSERT_EQ(2U, input_real.size());
    FT_ASSERT_DOUBLE_EQ(1.0, input_real[0]);
    FT_ASSERT_DOUBLE_EQ(2.0, input_real[1]);
    FT_ASSERT_EQ(2U, input_imaginary.size());
    FT_ASSERT_DOUBLE_EQ(3.0, input_imaginary[0]);
    FT_ASSERT_DOUBLE_EQ(4.0, input_imaginary[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_14_convolution)
{
    ft_vector<double> first;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.push_back(3.0));
    ft_vector<double> second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.push_back(-2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.push_back(4.0));
    ft_vector<double> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.push_back(9.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_convolution(first, second, result));
    FT_ASSERT_EQ(4U, result.size());
    FT_ASSERT_DOUBLE_EQ(-2.0, result[0]);
    FT_ASSERT_DOUBLE_EQ(0.0, result[1]);
    FT_ASSERT_DOUBLE_EQ(2.0, result[2]);
    FT_ASSERT_DOUBLE_EQ(12.0, result[3]);
    FT_ASSERT_EQ(3U, first.size());
    FT_ASSERT_DOUBLE_EQ(1.0, first[0]);
    FT_ASSERT_DOUBLE_EQ(2.0, first[1]);
    FT_ASSERT_DOUBLE_EQ(3.0, first[2]);
    FT_ASSERT_EQ(2U, second.size());
    FT_ASSERT_DOUBLE_EQ(-2.0, second[0]);
    FT_ASSERT_DOUBLE_EQ(4.0, second[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_15_convolution)
{
    ft_vector<double> first;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.push_back(2.0));
    ft_vector<double> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.push_back(9.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_convolution(first, first, result));
    FT_ASSERT_EQ(3U, result.size());
    FT_ASSERT_DOUBLE_EQ(1.0, result[0]);
    FT_ASSERT_DOUBLE_EQ(4.0, result[1]);
    FT_ASSERT_DOUBLE_EQ(4.0, result[2]);
    FT_ASSERT_EQ(2U, first.size());
    FT_ASSERT_DOUBLE_EQ(1.0, first[0]);
    FT_ASSERT_DOUBLE_EQ(2.0, first[1]);
    return (1);
}

FT_TEST(test_math_fft_aliasing_mfst_16_convolution)
{
    ft_vector<double> first;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_convolution(first, first, first));
    FT_ASSERT_EQ(3U, first.size());
    FT_ASSERT_DOUBLE_EQ(1.0, first[0]);
    FT_ASSERT_DOUBLE_EQ(4.0, first[1]);
    FT_ASSERT_DOUBLE_EQ(4.0, first[2]);
    return (1);
}
