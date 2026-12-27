#include "../test_internal.hpp"
#include "test_parser_vector_probe.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/math.hpp"
#include "test_parser_argument_fixture.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cstring>


// MFST-17
FT_TEST(test_math_spectral_tiny_coefficient)
{
    ft_vector<double> left;
    ft_vector<double> right;
    ft_vector<double> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.push_back(0x1p-41));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_convolution(left, right, result));
    FT_ASSERT_EQ(1U, result.size());
    FT_ASSERT_EQ(0x1p-41, result[0]);
    return (1);
}

// MFST-36
FT_TEST(test_math_spectral_fft_real_uninitialised)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(4.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_fft",
        "ft_vector::lock", [&]() {
            (void)math_fft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-37
FT_TEST(test_math_spectral_fft_real_destroyed)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(4.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_fft",
        "ft_vector::lock", [&]() {
            (void)math_fft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-38
FT_TEST(test_math_spectral_fft_imaginary_uninitialised)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(4.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_fft",
        "ft_vector::lock", [&]() {
            (void)math_fft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-39
FT_TEST(test_math_spectral_fft_imaginary_destroyed)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(4.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_fft",
        "ft_vector::lock", [&]() {
            (void)math_fft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-40
FT_TEST(test_math_spectral_fft_output_real_uninitialised)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(4.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_fft",
        "ft_vector::lock", [&]() {
            (void)math_fft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-41
FT_TEST(test_math_spectral_fft_output_real_destroyed)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(4.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_fft",
        "ft_vector::lock", [&]() {
            (void)math_fft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-42
FT_TEST(test_math_spectral_fft_output_imaginary_uninitialised)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(3.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_fft",
        "ft_vector::lock", [&]() {
            (void)math_fft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-43
FT_TEST(test_math_spectral_fft_output_imaginary_destroyed)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_fft",
        "ft_vector::lock", [&]() {
            (void)math_fft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-44
FT_TEST(test_math_spectral_ifft_real_uninitialised)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(4.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_ifft",
        "ft_vector::lock", [&]() {
            (void)math_ifft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-45
FT_TEST(test_math_spectral_ifft_real_destroyed)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(4.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_ifft",
        "ft_vector::lock", [&]() {
            (void)math_ifft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-46
FT_TEST(test_math_spectral_ifft_imaginary_uninitialised)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(4.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_ifft",
        "ft_vector::lock", [&]() {
            (void)math_ifft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-47
FT_TEST(test_math_spectral_ifft_imaginary_destroyed)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(4.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_ifft",
        "ft_vector::lock", [&]() {
            (void)math_ifft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-48
FT_TEST(test_math_spectral_ifft_output_real_uninitialised)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(4.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_ifft",
        "ft_vector::lock", [&]() {
            (void)math_ifft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-49
FT_TEST(test_math_spectral_ifft_output_real_destroyed)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.push_back(4.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_ifft",
        "ft_vector::lock", [&]() {
            (void)math_ifft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-50
FT_TEST(test_math_spectral_ifft_output_imaginary_uninitialised)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(3.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_ifft",
        "ft_vector::lock", [&]() {
            (void)math_ifft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-51
FT_TEST(test_math_spectral_ifft_output_imaginary_destroyed)
{
    ft_vector<double> real;
    ft_vector<double> imaginary;
    ft_vector<double> output_real;
    ft_vector<double> output_imaginary;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imaginary.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_real.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_imaginary.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_ifft",
        "ft_vector::lock", [&]() {
            (void)math_ifft(real, imaginary, output_real, output_imaginary);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-52
FT_TEST(test_math_spectral_convolution_left_uninitialised)
{
    ft_vector<double> left;
    ft_vector<double> right;
    ft_vector<double> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.push_back(3.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_convolution",
        "ft_vector::lock", [&]() {
            (void)math_convolution(left, right, result);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-53
FT_TEST(test_math_spectral_convolution_left_destroyed)
{
    ft_vector<double> left;
    ft_vector<double> right;
    ft_vector<double> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.push_back(3.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_convolution",
        "ft_vector::lock", [&]() {
            (void)math_convolution(left, right, result);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-54
FT_TEST(test_math_spectral_convolution_right_uninitialised)
{
    ft_vector<double> left;
    ft_vector<double> right;
    ft_vector<double> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.push_back(3.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_convolution",
        "ft_vector::lock", [&]() {
            (void)math_convolution(left, right, result);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-55
FT_TEST(test_math_spectral_convolution_right_destroyed)
{
    ft_vector<double> left;
    ft_vector<double> right;
    ft_vector<double> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.push_back(3.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_convolution",
        "ft_vector::lock", [&]() {
            (void)math_convolution(left, right, result);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-56
FT_TEST(test_math_spectral_convolution_result_uninitialised)
{
    ft_vector<double> left;
    ft_vector<double> right;
    ft_vector<double> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.push_back(2.0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_convolution",
        "ft_vector::lock", [&]() {
            (void)math_convolution(left, right, result);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-57
FT_TEST(test_math_spectral_convolution_result_destroyed)
{
    ft_vector<double> left;
    ft_vector<double> right;
    ft_vector<double> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.push_back(1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.push_back(2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_convolution",
        "ft_vector::lock", [&]() {
            (void)math_convolution(left, right, result);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MFST-18
FT_TEST(test_math_spectral_fft_reserve_real)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> real;
    ft_vector<double> imag;
    ft_vector<double> out;
    ft_vector<double> phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.initialize());
    real.resize(64U, 0.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.get_error());
    imag.resize(64U, 0.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.get_error());
    real[0] = 1.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.push_back(12.0));
    const auto live = heap.control.allocation_slots;
    const auto before = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, math_fft(real, imag, out, phase));
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(512U, heap.control.denied_size);
    FT_ASSERT_EQ(512U, heap.control.request_bytes[before]);
    FT_ASSERT_EQ(live + 0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(1U, phase.size());
    FT_ASSERT_DOUBLE_EQ(11.0, out[0]);
    FT_ASSERT_DOUBLE_EQ(12.0, phase[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_fft(real, imag, out, phase));
    FT_ASSERT_EQ(64U, out.size());
    FT_ASSERT_EQ(64U, phase.size());
    ft_size_t index = 0;
    while (index < 64U)
    {
        FT_ASSERT_DOUBLE_EQ(1.0, out[index]);
        FT_ASSERT_DOUBLE_EQ(0.0, phase[index]);
        ++index;
    }
    return (1);
}

// MFST-19
FT_TEST(test_math_spectral_fft_reserve_imaginary)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> real;
    ft_vector<double> imag;
    ft_vector<double> out;
    ft_vector<double> phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.initialize());
    real.resize(64U, 0.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.get_error());
    imag.resize(64U, 0.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.get_error());
    real[0] = 1.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.push_back(12.0));
    const auto live = heap.control.allocation_slots;
    const auto before = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, math_fft(real, imag, out, phase));
    FT_ASSERT_EQ(before + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(512U, heap.control.denied_size);
    FT_ASSERT_EQ(512U, heap.control.request_bytes[before]);
    FT_ASSERT_EQ(live + 1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(1U, phase.size());
    FT_ASSERT_DOUBLE_EQ(11.0, out[0]);
    FT_ASSERT_DOUBLE_EQ(12.0, phase[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_fft(real, imag, out, phase));
    FT_ASSERT_EQ(64U, out.size());
    FT_ASSERT_EQ(64U, phase.size());
    ft_size_t index = 0;
    while (index < 64U)
    {
        FT_ASSERT_DOUBLE_EQ(1.0, out[index]);
        FT_ASSERT_DOUBLE_EQ(0.0, phase[index]);
        ++index;
    }
    return (1);
}

// MFST-20
FT_TEST(test_math_spectral_ifft_reserve_real)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> real;
    ft_vector<double> imag;
    ft_vector<double> out;
    ft_vector<double> phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.initialize());
    real.resize(64U, 0.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.get_error());
    imag.resize(64U, 0.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.get_error());
    real[0] = 1.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.push_back(12.0));
    const auto live = heap.control.allocation_slots;
    const auto before = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, math_ifft(real, imag, out, phase));
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(512U, heap.control.denied_size);
    FT_ASSERT_EQ(512U, heap.control.request_bytes[before]);
    FT_ASSERT_EQ(live + 0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(1U, phase.size());
    FT_ASSERT_DOUBLE_EQ(11.0, out[0]);
    FT_ASSERT_DOUBLE_EQ(12.0, phase[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_ifft(real, imag, out, phase));
    FT_ASSERT_EQ(64U, out.size());
    FT_ASSERT_EQ(64U, phase.size());
    ft_size_t index = 0;
    while (index < 64U)
    {
        FT_ASSERT_DOUBLE_EQ(0.015625, out[index]);
        FT_ASSERT_DOUBLE_EQ(0.0, phase[index]);
        ++index;
    }
    return (1);
}

// MFST-21
FT_TEST(test_math_spectral_ifft_reserve_imaginary)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> real;
    ft_vector<double> imag;
    ft_vector<double> out;
    ft_vector<double> phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.initialize());
    real.resize(64U, 0.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, real.get_error());
    imag.resize(64U, 0.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, imag.get_error());
    real[0] = 1.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, phase.push_back(12.0));
    const auto live = heap.control.allocation_slots;
    const auto before = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, math_ifft(real, imag, out, phase));
    FT_ASSERT_EQ(before + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(512U, heap.control.denied_size);
    FT_ASSERT_EQ(512U, heap.control.request_bytes[before]);
    FT_ASSERT_EQ(live + 1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(1U, phase.size());
    FT_ASSERT_DOUBLE_EQ(11.0, out[0]);
    FT_ASSERT_DOUBLE_EQ(12.0, phase[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_ifft(real, imag, out, phase));
    FT_ASSERT_EQ(64U, out.size());
    FT_ASSERT_EQ(64U, phase.size());
    ft_size_t index = 0;
    while (index < 64U)
    {
        FT_ASSERT_DOUBLE_EQ(0.015625, out[index]);
        FT_ASSERT_DOUBLE_EQ(0.0, phase[index]);
        ++index;
    }
    return (1);
}

// MFST-22
FT_TEST(test_math_spectral_convolution_grow_result)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> left;
    ft_vector<double> right;
    ft_vector<double> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    left.resize(32U, 1.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    right.resize(32U, 2.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.push_back(17.0));
    const auto live = heap.control.allocation_slots;
    const auto before = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, math_convolution(left, right, result));
    FT_ASSERT_EQ(before + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(504U, heap.control.denied_size);
    FT_ASSERT_EQ(2048U, heap.control.request_bytes[before]);
    FT_ASSERT_EQ(live + 0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, result.size());
    FT_ASSERT_DOUBLE_EQ(17.0, result[0]);
    FT_ASSERT_EQ(32U, left.size());
    FT_ASSERT_EQ(32U, right.size());
    ft_size_t index = 0;
    while (index < 32U)
    {
        FT_ASSERT_DOUBLE_EQ(1.0, left[index]);
        FT_ASSERT_DOUBLE_EQ(2.0, right[index]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_convolution(left, right, result));
    FT_ASSERT_EQ(63U, result.size());
    index = 0;
    while (index < 63U)
    {
        ft_size_t width = index + 1U;
        if (index >= 32U)
            width = 63U - index;
        FT_ASSERT_DOUBLE_EQ(2.0 * static_cast<double>(width), result[index]);
        ++index;
    }
    return (1);
}

// MFST-23
FT_TEST(test_math_spectral_convolution_grow_left)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> left;
    ft_vector<double> right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    left.resize(32U, 1.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    right.resize(32U, 2.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    const auto live = heap.control.allocation_slots;
    const auto before = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, math_convolution(left, right, left));
    FT_ASSERT_EQ(before + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(504U, heap.control.denied_size);
    FT_ASSERT_EQ(2048U, heap.control.request_bytes[before]);
    FT_ASSERT_EQ(live + 0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(32U, left.size());
    FT_ASSERT_EQ(32U, right.size());
    ft_size_t index = 0;
    while (index < 32U)
    {
        FT_ASSERT_DOUBLE_EQ(1.0, left[index]);
        FT_ASSERT_DOUBLE_EQ(2.0, right[index]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_convolution(left, right, left));
    FT_ASSERT_EQ(63U, left.size());
    index = 0;
    while (index < 63U)
    {
        ft_size_t width = index + 1U;
        if (index >= 32U)
            width = 63U - index;
        FT_ASSERT_DOUBLE_EQ(2.0 * static_cast<double>(width), left[index]);
        ++index;
    }
    return (1);
}

// MFST-24
FT_TEST(test_math_spectral_convolution_grow_right)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> left;
    ft_vector<double> right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    left.resize(32U, 1.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    right.resize(32U, 2.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    const auto live = heap.control.allocation_slots;
    const auto before = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, math_convolution(left, right, right));
    FT_ASSERT_EQ(before + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(504U, heap.control.denied_size);
    FT_ASSERT_EQ(2048U, heap.control.request_bytes[before]);
    FT_ASSERT_EQ(live + 0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(32U, left.size());
    FT_ASSERT_EQ(32U, right.size());
    ft_size_t index = 0;
    while (index < 32U)
    {
        FT_ASSERT_DOUBLE_EQ(1.0, left[index]);
        FT_ASSERT_DOUBLE_EQ(2.0, right[index]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_convolution(left, right, right));
    FT_ASSERT_EQ(63U, right.size());
    index = 0;
    while (index < 63U)
    {
        ft_size_t width = index + 1U;
        if (index >= 32U)
            width = 63U - index;
        FT_ASSERT_DOUBLE_EQ(2.0 * static_cast<double>(width), right[index]);
        ++index;
    }
    return (1);
}

namespace
{
struct spectral_trace
{
    static inline thread_local spectral_trace *active{};
    decltype(pt_recursive_mutex_attempt_for_test) attempt = pt_recursive_mutex_attempt_for_test;
    decltype(pt_recursive_mutex_transition_for_test) event = pt_recursive_mutex_transition_for_test;
    const pt_recursive_mutex *targets[4] = {};
    ft_size_t reject;
    ft_size_t used = 0;
    char log[24] = {};
    ft_bool stopped = FT_FALSE;

    void record(char value)
    {
        if (used < sizeof(log) - 1U)
            log[used++] = value;
    }

    spectral_trace(ft_vector<double> *vectors, ft_size_t count, ft_size_t selected)
        : reject(selected)
    {
        ft_size_t index = 0;
        while (index < count)
        {
            targets[index] = parser_vector_probe::mutex(vectors[index]);
            ++index;
        }
        active = this;
        pt_recursive_mutex_attempt_for_test = [](const pt_recursive_mutex *mutex) -> int32_t
        {
            ft_size_t slot = 0;
            while (slot < 4U)
            {
                if (active->targets[slot] == mutex)
                {
                    active->record("abcd"[slot]);
                    if (slot == active->reject)
                        return (FT_ERR_INTERNAL);
                }
                ++slot;
            }
            return (FT_ERR_SUCCESS);
        };
        pt_recursive_mutex_transition_for_test = [](const pt_recursive_mutex *mutex, bool locked)
        {
            ft_size_t slot = 0;
            while (slot < 4U)
            {
                if (active->targets[slot] == mutex)
                {
                    if (locked)
                        active->record("ABCD"[slot]);
                    else
                        active->record("1234"[slot]);
                }
                ++slot;
            }
        };
    }

    void stop()
    {
        if (stopped)
            return ;
        pt_recursive_mutex_attempt_for_test = attempt;
        pt_recursive_mutex_transition_for_test = event;
        active = ft_nullptr;
        stopped = FT_TRUE;
    }

    ~spectral_trace()
    {
        stop();
    }
};
}

// MFST-25
FT_TEST(test_math_spectral_fft_sorted_lock_1)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> v[4];
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].push_back(static_cast<double>(index + 1U)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].enable_thread_safety());
        FT_ASSERT(parser_vector_probe::mutex(v[index]));
        ++index;
    }
    const auto attempts = heap.control.allocation_attempts;
    spectral_trace trace(v, 4U, 0U);
    const int32_t status = math_fft(v[2], v[0], v[3], v[1]);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0, std::strcmp(trace.log, "a"));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_FALSE, v[index].has_active_lock());
        FT_ASSERT_EQ(1U, v[index].size());
        FT_ASSERT_DOUBLE_EQ(static_cast<double>(index + 1U), v[index][0]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_fft(v[2], v[0], v[3], v[1]));
    FT_ASSERT_DOUBLE_EQ(3.0, v[3][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, v[1][0]);
    return (1);
}

// MFST-26
FT_TEST(test_math_spectral_fft_sorted_lock_2)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> v[4];
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].push_back(static_cast<double>(index + 1U)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].enable_thread_safety());
        FT_ASSERT(parser_vector_probe::mutex(v[index]));
        ++index;
    }
    const auto attempts = heap.control.allocation_attempts;
    spectral_trace trace(v, 4U, 1U);
    const int32_t status = math_fft(v[2], v[0], v[3], v[1]);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0, std::strcmp(trace.log, "aAb1"));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_FALSE, v[index].has_active_lock());
        FT_ASSERT_EQ(1U, v[index].size());
        FT_ASSERT_DOUBLE_EQ(static_cast<double>(index + 1U), v[index][0]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_fft(v[2], v[0], v[3], v[1]));
    FT_ASSERT_DOUBLE_EQ(3.0, v[3][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, v[1][0]);
    return (1);
}

// MFST-27
FT_TEST(test_math_spectral_fft_sorted_lock_3)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> v[4];
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].push_back(static_cast<double>(index + 1U)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].enable_thread_safety());
        FT_ASSERT(parser_vector_probe::mutex(v[index]));
        ++index;
    }
    const auto attempts = heap.control.allocation_attempts;
    spectral_trace trace(v, 4U, 2U);
    const int32_t status = math_fft(v[2], v[0], v[3], v[1]);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0, std::strcmp(trace.log, "aAbBc21"));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_FALSE, v[index].has_active_lock());
        FT_ASSERT_EQ(1U, v[index].size());
        FT_ASSERT_DOUBLE_EQ(static_cast<double>(index + 1U), v[index][0]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_fft(v[2], v[0], v[3], v[1]));
    FT_ASSERT_DOUBLE_EQ(3.0, v[3][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, v[1][0]);
    return (1);
}

// MFST-28
FT_TEST(test_math_spectral_fft_sorted_lock_4)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> v[4];
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].push_back(static_cast<double>(index + 1U)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].enable_thread_safety());
        FT_ASSERT(parser_vector_probe::mutex(v[index]));
        ++index;
    }
    const auto attempts = heap.control.allocation_attempts;
    spectral_trace trace(v, 4U, 3U);
    const int32_t status = math_fft(v[2], v[0], v[3], v[1]);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0, std::strcmp(trace.log, "aAbBcCd321"));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_FALSE, v[index].has_active_lock());
        FT_ASSERT_EQ(1U, v[index].size());
        FT_ASSERT_DOUBLE_EQ(static_cast<double>(index + 1U), v[index][0]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_fft(v[2], v[0], v[3], v[1]));
    FT_ASSERT_DOUBLE_EQ(3.0, v[3][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, v[1][0]);
    return (1);
}

// MFST-29
FT_TEST(test_math_spectral_ifft_sorted_lock_1)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> v[4];
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].push_back(static_cast<double>(index + 1U)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].enable_thread_safety());
        FT_ASSERT(parser_vector_probe::mutex(v[index]));
        ++index;
    }
    const auto attempts = heap.control.allocation_attempts;
    spectral_trace trace(v, 4U, 0U);
    const int32_t status = math_ifft(v[2], v[0], v[3], v[1]);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0, std::strcmp(trace.log, "a"));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_FALSE, v[index].has_active_lock());
        FT_ASSERT_EQ(1U, v[index].size());
        FT_ASSERT_DOUBLE_EQ(static_cast<double>(index + 1U), v[index][0]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_ifft(v[2], v[0], v[3], v[1]));
    FT_ASSERT_DOUBLE_EQ(3.0, v[3][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, v[1][0]);
    return (1);
}

// MFST-30
FT_TEST(test_math_spectral_ifft_sorted_lock_2)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> v[4];
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].push_back(static_cast<double>(index + 1U)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].enable_thread_safety());
        FT_ASSERT(parser_vector_probe::mutex(v[index]));
        ++index;
    }
    const auto attempts = heap.control.allocation_attempts;
    spectral_trace trace(v, 4U, 1U);
    const int32_t status = math_ifft(v[2], v[0], v[3], v[1]);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0, std::strcmp(trace.log, "aAb1"));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_FALSE, v[index].has_active_lock());
        FT_ASSERT_EQ(1U, v[index].size());
        FT_ASSERT_DOUBLE_EQ(static_cast<double>(index + 1U), v[index][0]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_ifft(v[2], v[0], v[3], v[1]));
    FT_ASSERT_DOUBLE_EQ(3.0, v[3][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, v[1][0]);
    return (1);
}

// MFST-31
FT_TEST(test_math_spectral_ifft_sorted_lock_3)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> v[4];
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].push_back(static_cast<double>(index + 1U)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].enable_thread_safety());
        FT_ASSERT(parser_vector_probe::mutex(v[index]));
        ++index;
    }
    const auto attempts = heap.control.allocation_attempts;
    spectral_trace trace(v, 4U, 2U);
    const int32_t status = math_ifft(v[2], v[0], v[3], v[1]);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0, std::strcmp(trace.log, "aAbBc21"));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_FALSE, v[index].has_active_lock());
        FT_ASSERT_EQ(1U, v[index].size());
        FT_ASSERT_DOUBLE_EQ(static_cast<double>(index + 1U), v[index][0]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_ifft(v[2], v[0], v[3], v[1]));
    FT_ASSERT_DOUBLE_EQ(3.0, v[3][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, v[1][0]);
    return (1);
}

// MFST-32
FT_TEST(test_math_spectral_ifft_sorted_lock_4)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> v[4];
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].push_back(static_cast<double>(index + 1U)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].enable_thread_safety());
        FT_ASSERT(parser_vector_probe::mutex(v[index]));
        ++index;
    }
    const auto attempts = heap.control.allocation_attempts;
    spectral_trace trace(v, 4U, 3U);
    const int32_t status = math_ifft(v[2], v[0], v[3], v[1]);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0, std::strcmp(trace.log, "aAbBcCd321"));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_FALSE, v[index].has_active_lock());
        FT_ASSERT_EQ(1U, v[index].size());
        FT_ASSERT_DOUBLE_EQ(static_cast<double>(index + 1U), v[index][0]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_ifft(v[2], v[0], v[3], v[1]));
    FT_ASSERT_DOUBLE_EQ(3.0, v[3][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, v[1][0]);
    return (1);
}

// MFST-33
FT_TEST(test_math_spectral_convolution_sorted_lock_1)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> v[3];
    ft_size_t index = 0;
    while (index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].push_back(static_cast<double>(index + 1U)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].enable_thread_safety());
        FT_ASSERT(parser_vector_probe::mutex(v[index]));
        ++index;
    }
    const auto attempts = heap.control.allocation_attempts;
    spectral_trace trace(v, 3U, 0U);
    const int32_t status = math_convolution(v[2], v[0], v[1]);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0, std::strcmp(trace.log, "a"));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    index = 0;
    while (index < 3U)
    {
        FT_ASSERT_EQ(FT_FALSE, v[index].has_active_lock());
        FT_ASSERT_EQ(1U, v[index].size());
        FT_ASSERT_DOUBLE_EQ(static_cast<double>(index + 1U), v[index][0]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_convolution(v[2], v[0], v[1]));
    FT_ASSERT_DOUBLE_EQ(3.0, v[1][0]);
    return (1);
}

// MFST-34
FT_TEST(test_math_spectral_convolution_sorted_lock_2)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> v[3];
    ft_size_t index = 0;
    while (index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].push_back(static_cast<double>(index + 1U)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].enable_thread_safety());
        FT_ASSERT(parser_vector_probe::mutex(v[index]));
        ++index;
    }
    const auto attempts = heap.control.allocation_attempts;
    spectral_trace trace(v, 3U, 1U);
    const int32_t status = math_convolution(v[2], v[0], v[1]);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0, std::strcmp(trace.log, "aAb1"));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    index = 0;
    while (index < 3U)
    {
        FT_ASSERT_EQ(FT_FALSE, v[index].has_active_lock());
        FT_ASSERT_EQ(1U, v[index].size());
        FT_ASSERT_DOUBLE_EQ(static_cast<double>(index + 1U), v[index][0]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_convolution(v[2], v[0], v[1]));
    FT_ASSERT_DOUBLE_EQ(3.0, v[1][0]);
    return (1);
}

// MFST-35
FT_TEST(test_math_spectral_convolution_sorted_lock_3)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<double> v[3];
    ft_size_t index = 0;
    while (index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].push_back(static_cast<double>(index + 1U)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, v[index].enable_thread_safety());
        FT_ASSERT(parser_vector_probe::mutex(v[index]));
        ++index;
    }
    const auto attempts = heap.control.allocation_attempts;
    spectral_trace trace(v, 3U, 2U);
    const int32_t status = math_convolution(v[2], v[0], v[1]);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0, std::strcmp(trace.log, "aAbBc21"));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    index = 0;
    while (index < 3U)
    {
        FT_ASSERT_EQ(FT_FALSE, v[index].has_active_lock());
        FT_ASSERT_EQ(1U, v[index].size());
        FT_ASSERT_DOUBLE_EQ(static_cast<double>(index + 1U), v[index][0]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_convolution(v[2], v[0], v[1]));
    FT_ASSERT_DOUBLE_EQ(3.0, v[1][0]);
    return (1);
}
