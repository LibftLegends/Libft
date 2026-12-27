#include "../test_internal.hpp"
#include "../../Modules/RNG/rng.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cmath>
#include <limits>

// RDF-01
FT_TEST(test_rng_gamma_pdf_zero_shape)
{
    const double value = rng_gamma_pdf(0, 1, 1);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-02
FT_TEST(test_rng_gamma_pdf_zero_scale)
{
    const double value = rng_gamma_pdf(2, 0, 1);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-03
FT_TEST(test_rng_gamma_pdf_negative)
{
    const double value = rng_gamma_pdf(2, 1, -1);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-04
FT_TEST(test_rng_gamma_pdf_unit_endpoint)
{
    const double value = rng_gamma_pdf(1, 2, 0);
    FT_ASSERT_EQ(0.5, value);
    return (1);
}

// RDF-05
FT_TEST(test_rng_gamma_pdf_zero_endpoint)
{
    const double value = rng_gamma_pdf(2, 1, 0);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-06
FT_TEST(test_rng_gamma_pdf_near_zero)
{
    const double value = rng_gamma_pdf(0.5, 1, 1e-14);
    const double reference = std::exp(-1e-14) / std::sqrt(std::acos(-1.0) * 1e-14);
    FT_ASSERT(std::isfinite(value) && value > 0.0);
    FT_ASSERT(std::fabs(value - reference) <= 1e-10 * reference);
    return (1);
}

// RDF-07
FT_TEST(test_rng_gamma_pdf_infinity)
{
    const double value = rng_gamma_pdf(2, 1, std::numeric_limits<double>::infinity());
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-08
FT_TEST(test_rng_gamma_cdf_zero_shape)
{
    const double value = rng_gamma_cdf(0, 1, 1);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-09
FT_TEST(test_rng_gamma_cdf_zero_scale)
{
    const double value = rng_gamma_cdf(2, 0, 1);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-10
FT_TEST(test_rng_gamma_cdf_lower)
{
    const double value = rng_gamma_cdf(2, 1, 0);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-11
FT_TEST(test_rng_gamma_cdf_negative)
{
    const double value = rng_gamma_cdf(2, 1, -1);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-12
FT_TEST(test_rng_gamma_cdf_exponential)
{
    const double value = rng_gamma_cdf(1, 2, 1);
    const double reference = -std::expm1(-0.5);
    FT_ASSERT(std::isfinite(value) && value > 0.0);
    FT_ASSERT(std::fabs(value - reference) <= 1e-8);
    return (1);
}

// RDF-13
FT_TEST(test_rng_gamma_cdf_infinity)
{
    const double value = rng_gamma_cdf(2, 1, std::numeric_limits<double>::infinity());
    FT_ASSERT_EQ(1.0, value);
    return (1);
}

// RDF-14
FT_TEST(test_rng_gamma_cdf_far_tail)
{
    const double value = rng_gamma_cdf(2, 1, 1e6);
    const double reference = 1.0 - 1000001.0 * std::exp(-1e6);
    FT_ASSERT(std::isfinite(value) && value > 0.0);
    FT_ASSERT(std::fabs(value - reference) <= 1e-12);
    return (1);
}

// RDF-15
FT_TEST(test_rng_gamma_cdf_near_zero)
{
    const double value = rng_gamma_cdf(0.5, 1, 1e-14);
    const double reference = std::erf(std::sqrt(1e-14));
    FT_ASSERT(std::isfinite(value) && value > 0.0);
    FT_ASSERT(std::fabs(value - reference) <= 0.02 * reference);
    return (1);
}

// RDF-16
FT_TEST(test_rng_beta_pdf_zero_alpha)
{
    const double value = rng_beta_pdf(0, 1, 0.5);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-17
FT_TEST(test_rng_beta_pdf_zero_beta)
{
    const double value = rng_beta_pdf(1, 0, 0.5);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-18
FT_TEST(test_rng_beta_pdf_below)
{
    const double value = rng_beta_pdf(0.5, 2, -0.5);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-19
FT_TEST(test_rng_beta_pdf_above)
{
    const double value = rng_beta_pdf(2, 0.5, 1.5);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-20
FT_TEST(test_rng_beta_pdf_lower_finite)
{
    const double value = rng_beta_pdf(1, 3, 0);
    FT_ASSERT_EQ(3.0, value);
    return (1);
}

// RDF-21
FT_TEST(test_rng_beta_pdf_upper_finite)
{
    const double value = rng_beta_pdf(3, 1, 1);
    FT_ASSERT_EQ(3.0, value);
    return (1);
}

// RDF-22
FT_TEST(test_rng_beta_pdf_lower_zero)
{
    const double value = rng_beta_pdf(2, 3, 0);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-23
FT_TEST(test_rng_beta_pdf_upper_zero)
{
    const double value = rng_beta_pdf(3, 2, 1);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-24
FT_TEST(test_rng_beta_cdf_zero_alpha)
{
    const double value = rng_beta_cdf(0, 1, 0.5);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-25
FT_TEST(test_rng_beta_cdf_zero_beta)
{
    const double value = rng_beta_cdf(1, 0, 0.5);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-26
FT_TEST(test_rng_beta_cdf_lower)
{
    const double value = rng_beta_cdf(2, 3, 0);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-27
FT_TEST(test_rng_beta_cdf_upper)
{
    const double value = rng_beta_cdf(2, 3, 1);
    FT_ASSERT_EQ(1.0, value);
    return (1);
}

// RDF-28
FT_TEST(test_rng_beta_cdf_below)
{
    const double value = rng_beta_cdf(2, 3, -0.5);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-29
FT_TEST(test_rng_beta_cdf_above)
{
    const double value = rng_beta_cdf(2, 3, 1.5);
    FT_ASSERT_EQ(1.0, value);
    return (1);
}

// RDF-30
FT_TEST(test_rng_chi_squared_pdf_zero_degrees)
{
    const double value = rng_chi_squared_pdf(0, 1);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-31
FT_TEST(test_rng_chi_squared_pdf_negative)
{
    const double value = rng_chi_squared_pdf(2, -1);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-32
FT_TEST(test_rng_chi_squared_pdf_exponential)
{
    const double value = rng_chi_squared_pdf(2, 0);
    FT_ASSERT_EQ(0.5, value);
    return (1);
}

// RDF-33
FT_TEST(test_rng_chi_squared_pdf_singular)
{
    const double value = rng_chi_squared_pdf(1, 0);
    FT_ASSERT(std::isinf(value) && value > 0.0);
    return (1);
}

// RDF-34
FT_TEST(test_rng_chi_squared_cdf_zero_degrees)
{
    const double value = rng_chi_squared_cdf(0, 1);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-35
FT_TEST(test_rng_chi_squared_cdf_lower)
{
    const double value = rng_chi_squared_cdf(2, 0);
    FT_ASSERT_EQ(0.0, value);
    return (1);
}

// RDF-36
FT_TEST(test_rng_chi_squared_cdf_infinity)
{
    const double value = rng_chi_squared_cdf(4, std::numeric_limits<double>::infinity());
    FT_ASSERT_EQ(1.0, value);
    return (1);
}

// RDF-37
FT_TEST(test_rng_chi_squared_cdf_far_tail)
{
    const double value = rng_chi_squared_cdf(4, 1e6);
    const double reference = 1.0 - 500001.0 * std::exp(-5e5);
    FT_ASSERT(std::isfinite(value) && value > 0.0);
    FT_ASSERT(std::fabs(value - reference) <= 1e-12);
    return (1);
}

// RSS-01
FT_TEST(test_rng_split_missing_text_preserves_seed)
{
    uint64_t seed = 0xabcdef0123456789ULL;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rng_stream_seed_from_string(ft_nullptr, 33, &seed));
    FT_ASSERT_EQ(0xabcdef0123456789ULL, seed);
    return (1);
}

// RSS-02
FT_TEST(test_rng_split_text_odd_sequence_guards)
{
    uint32_t buffer[5] = {71U, 0U, 0U, 0U, 73U};
    uint32_t expected[3]{};
    const uint64_t base = ft_random_seed("example-seed");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_stream_seed_sequence(base, 33, expected, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        rng_stream_seed_sequence_from_string("example-seed", 33, buffer + 1U, 3));
    FT_ASSERT_EQ(71U, buffer[0]);
    FT_ASSERT_EQ(expected[0], buffer[1]);
    FT_ASSERT_EQ(expected[1], buffer[2]);
    FT_ASSERT_EQ(expected[2], buffer[3]);
    FT_ASSERT_EQ(73U, buffer[4]);
    return (1);
}

// RSS-03
FT_TEST(test_rng_split_empty_preserves_word)
{
    uint32_t word = 91U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_stream_seed_sequence(777, 21, &word, 0));
    FT_ASSERT_EQ(91U, word);
    return (1);
}

// RSS-04
FT_TEST(test_rng_split_empty_text_sequence)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        rng_stream_seed_sequence_from_string("example-seed", 33, ft_nullptr, 0));
    return (1);
}

// RSS-05
FT_TEST(test_rng_split_empty_missing_seed)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        rng_stream_seed_sequence_from_string(ft_nullptr, 33, ft_nullptr, 0));
    return (1);
}
