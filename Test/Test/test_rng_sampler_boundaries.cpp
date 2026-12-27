#include "../test_internal.hpp"
#include "test_rng_engine_snapshot.hpp"
#include "../../Modules/RNG/rng.hpp"
#include "../../Modules/RNG/rng_stream.hpp"
#include "../../Modules/RNG/rng_internal.hpp"
#include "../../Modules/RNG/rng_sampler_test_hooks.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cmath>
#include <limits>
#include <random>

namespace
{
constexpr uint32_t SAMPLE_SEED = 217341U;

int32_t expected_product(std::mt19937 &engine, double rate)
{
    std::uniform_real_distribution<float> uniform(0.0f, 1.0f);
    const double limit = math_exp(-rate);
    double product = 1.0;
    int32_t count = -1;
    while (product > limit)
    {
        product *= static_cast<double>(uniform(engine));
        ++count;
    }
    return (count);
}
}

// RSO-01
FT_TEST(test_rng_stream_boundary_reseed_from_string_empty)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(ft_random_seed("")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed_from_string(""));
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-02
FT_TEST(test_rng_stream_boundary_dice_roll_both_zero)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.dice_roll(0, 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-03
FT_TEST(test_rng_stream_boundary_dice_roll_zero_count)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.dice_roll(0, 6);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-04
FT_TEST(test_rng_stream_boundary_dice_roll_zero_faces)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.dice_roll(2, 0);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-05
FT_TEST(test_rng_stream_boundary_dice_roll_negative_count)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.dice_roll(-1, 6);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-06
FT_TEST(test_rng_stream_boundary_dice_roll_negative_faces)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.dice_roll(2, -1);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-07
FT_TEST(test_rng_stream_boundary_dice_roll_one_face)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.dice_roll(4, 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.key);
    FT_ASSERT_EQ(4, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-08
FT_TEST(test_rng_stream_boundary_dice_roll_overflow)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    std::mt19937 reference(SAMPLE_SEED);
    uint32_t seed = 0;
    int64_t sum = 0;
    while (seed < 1024U && sum <= INT32_MAX)
    {
        ++seed;
        reference.seed(seed);
        sum = (expected_integer(reference) % INT32_MAX) + 1;
        sum += (expected_integer(reference) % INT32_MAX) + 1;
    }
    FT_ASSERT(sum > INT32_MAX);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(seed));
    const auto sample = stream.dice_roll(2, INT32_MAX);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(expected_integer(reference), next.value);
    return (1);
}

// RSO-09
FT_TEST(test_rng_stream_boundary_random_float_uniform)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    std::mt19937 reference(SAMPLE_SEED);
    std::uniform_real_distribution<float> uniform(0.0f, 1.0f);
    const auto sample = stream.random_float();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.key);
    FT_ASSERT(sample.value >= 0.0f && sample.value < 1.0f);
    FT_ASSERT_EQ(uniform(reference), sample.value);
    const auto next = stream.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(expected_integer(reference), next.value);
    return (1);
}

// RSO-10
FT_TEST(test_rng_stream_boundary_random_exponential_zero)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_exponential(0.0f);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-11
FT_TEST(test_rng_stream_boundary_random_exponential_negative)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_exponential(-1.0f);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-12
FT_TEST(test_rng_stream_boundary_random_exponential_nan)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_exponential(std::numeric_limits<float>::quiet_NaN());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-13
FT_TEST(test_rng_stream_boundary_random_exponential_infinity)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_exponential(std::numeric_limits<float>::infinity());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-14
FT_TEST(test_rng_stream_boundary_random_poisson_zero)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_poisson(0.0);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-15
FT_TEST(test_rng_stream_boundary_random_poisson_negative)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_poisson(-1.0);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-16
FT_TEST(test_rng_stream_boundary_random_poisson_infinity)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_poisson(std::numeric_limits<double>::infinity());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-17
FT_TEST(test_rng_stream_boundary_random_poisson_below)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    std::mt19937 reference(SAMPLE_SEED);
    const double rate = std::nextafter(16.0, 0.0);
    const auto expected = expected_product(reference, rate);
    const auto sample = stream.random_poisson(rate);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.key);
    FT_ASSERT_EQ(expected, sample.value);
    const auto next = stream.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(expected_integer(reference), next.value);
    return (1);
}

// RSO-18
FT_TEST(test_rng_stream_boundary_random_poisson_at)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    std::mt19937 reference(SAMPLE_SEED);
    const double rate = 16.0;
    const auto expected = expected_product(reference, rate);
    const auto sample = stream.random_poisson(rate);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.key);
    FT_ASSERT_EQ(expected, sample.value);
    const auto next = stream.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(expected_integer(reference), next.value);
    return (1);
}

// RSO-19
FT_TEST(test_rng_stream_boundary_random_poisson_above)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    std::mt19937 reference(SAMPLE_SEED);
    const double rate = std::nextafter(16.0, std::numeric_limits<double>::infinity());
    std::poisson_distribution<int64_t> distribution(rate);
    const auto expected = distribution(reference);
    const auto sample = stream.random_poisson(rate);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.key);
    FT_ASSERT_EQ(expected, sample.value);
    const auto next = stream.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(expected_integer(reference), next.value);
    return (1);
}

// RSO-20
FT_TEST(test_rng_stream_boundary_random_binomial_zero_trials)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_binomial(0, 0.4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-21
FT_TEST(test_rng_stream_boundary_random_binomial_zero_probability)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_binomial(3, 0.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-22
FT_TEST(test_rng_stream_boundary_random_binomial_certainty)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_binomial(3, 1.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.key);
    FT_ASSERT_EQ(3, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-23
FT_TEST(test_rng_stream_boundary_random_binomial_negative_trials)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_binomial(-1, 0.4);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-24
FT_TEST(test_rng_stream_boundary_random_binomial_below)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_binomial(3, -0.1);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-25
FT_TEST(test_rng_stream_boundary_random_binomial_above)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_binomial(3, 1.1);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-26
FT_TEST(test_rng_stream_boundary_random_binomial_nan)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_binomial(3, std::numeric_limits<double>::quiet_NaN());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-27
FT_TEST(test_rng_stream_boundary_random_geometric_zero)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_geometric(0.0);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-28
FT_TEST(test_rng_stream_boundary_random_geometric_negative)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_geometric(-0.1);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-29
FT_TEST(test_rng_stream_boundary_random_geometric_above)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_geometric(1.1);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-30
FT_TEST(test_rng_stream_boundary_random_geometric_certainty)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_geometric(1.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.key);
    FT_ASSERT_EQ(1, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-31
FT_TEST(test_rng_stream_boundary_random_gamma_zero_shape)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_gamma(0.0f, 1.0f);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-32
FT_TEST(test_rng_stream_boundary_random_gamma_negative_shape)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_gamma(-1.0f, 1.0f);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-33
FT_TEST(test_rng_stream_boundary_random_gamma_zero_scale)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_gamma(2.0f, 0.0f);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-34
FT_TEST(test_rng_stream_boundary_random_gamma_negative_scale)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_gamma(2.0f, -1.0f);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-35
FT_TEST(test_rng_stream_boundary_random_gamma_infinite_shape)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_gamma(std::numeric_limits<float>::infinity(), 1.0f);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-36
FT_TEST(test_rng_stream_boundary_random_gamma_infinite_scale)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_gamma(2.0f, std::numeric_limits<float>::infinity());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-37
FT_TEST(test_rng_stream_boundary_random_beta_zero_alpha)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_beta(0.0f, 1.0f);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-38
FT_TEST(test_rng_stream_boundary_random_beta_negative_alpha)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_beta(-1.0f, 1.0f);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-39
FT_TEST(test_rng_stream_boundary_random_beta_zero_beta)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_beta(1.0f, 0.0f);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-40
FT_TEST(test_rng_stream_boundary_random_beta_negative_beta)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_beta(1.0f, -1.0f);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-41
FT_TEST(test_rng_stream_boundary_random_beta_nan_alpha)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_beta(std::numeric_limits<float>::quiet_NaN(), 1.0f);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-42
FT_TEST(test_rng_stream_boundary_random_beta_infinite_alpha)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_beta(std::numeric_limits<float>::infinity(), 1.0f);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-43
FT_TEST(test_rng_stream_boundary_random_beta_nan_beta)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    const auto sample = stream.random_beta(1.0f, std::numeric_limits<float>::quiet_NaN());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-44
FT_TEST(test_rng_stream_boundary_random_beta_bounded)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    const auto sample = stream.random_beta(2.0f, 3.0f);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.key);
    FT_ASSERT(std::isfinite(sample.value) && sample.value >= 0.0f);
    FT_ASSERT(sample.value <= 1.0f);
    return (1);
}

// RSO-45
FT_TEST(test_rng_stream_boundary_random_chi_squared_finite)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    const auto sample = stream.random_chi_squared(4.0f);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.key);
    FT_ASSERT(std::isfinite(sample.value) && sample.value >= 0.0f);
    return (1);
}

// RSO-46
FT_TEST(test_rng_stream_boundary_random_poisson_overflow)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    auto *mutex = stream.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    rng_sampler_script script;
    script.poisson = static_cast<int64_t>(INT32_MAX) + 1;
    const auto sample = stream.random_poisson(128.0);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, sample.key);
    FT_ASSERT_EQ(0, sample.value);
    FT_ASSERT_EQ(1, script.poisson_calls);
    FT_ASSERT(!mutex->lockState());
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RSO-47
FT_TEST(test_rng_stream_boundary_random_beta_equal_max)
{
    engine_snapshot guard;
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(SAMPLE_SEED));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(SAMPLE_SEED));
    rng_sampler_script script;
    script.gamma = std::numeric_limits<float>::max();
    const auto sample = stream.random_beta(2.0f, 2.0f);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.key);
    FT_ASSERT_EQ(0.5f, sample.value);
    FT_ASSERT_EQ(2, script.gamma_calls);
    const auto next = stream.random_int();
    const auto untouched = peer.random_int();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.key);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untouched.key);
    FT_ASSERT_EQ(untouched.value, next.value);
    return (1);
}

// RGSAMP-01
FT_TEST(test_rng_global_boundary_random_exponential_negative)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    const auto sample = ft_random_exponential(-1.0f);
    FT_ASSERT_EQ(0.0f, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-02
FT_TEST(test_rng_global_boundary_random_exponential_nan)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    const auto sample = ft_random_exponential(std::numeric_limits<float>::quiet_NaN());
    FT_ASSERT_EQ(0.0f, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-03
FT_TEST(test_rng_global_boundary_random_exponential_infinity)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    const auto sample = ft_random_exponential(std::numeric_limits<float>::infinity());
    FT_ASSERT_EQ(0.0f, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-04
FT_TEST(test_rng_global_boundary_random_binomial_nan)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    const auto sample = ft_random_binomial(3, std::numeric_limits<double>::quiet_NaN());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-05
FT_TEST(test_rng_global_boundary_random_binomial_single)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    const auto sample = ft_random_binomial(1, 0.4);
    std::uniform_real_distribution<float> uniform(0.0f, 1.0f);
    const int32_t expected = static_cast<int32_t>(static_cast<double>(uniform(reference)) < 0.4);
    FT_ASSERT_EQ(expected, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-06
FT_TEST(test_rng_global_boundary_random_poisson_negative)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    const auto sample = ft_random_poisson(-1.0);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-07
FT_TEST(test_rng_global_boundary_random_poisson_at)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    const auto sample = ft_random_poisson(16.0);
    FT_ASSERT_EQ(expected_product(reference, 16.0), sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-08
FT_TEST(test_rng_global_boundary_random_poisson_above)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    const auto sample = ft_random_poisson(std::nextafter(16.0, std::numeric_limits<double>::infinity()));
    std::poisson_distribution<int64_t> distribution(std::nextafter(16.0, std::numeric_limits<double>::infinity()));
    FT_ASSERT_EQ(distribution(reference), sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-09
FT_TEST(test_rng_global_boundary_random_poisson_locked)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    rng_sampler_script script;
    const auto prior = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto sample = ft_random_poisson(128.0);
    pt_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, sample);
    FT_ASSERT_EQ(0, script.poisson_calls);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-10
FT_TEST(test_rng_global_boundary_random_poisson_overflow)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    rng_sampler_script script;
    script.poisson = static_cast<int64_t>(INT32_MAX) + 1;
    const auto sample = ft_random_poisson(128.0);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, sample);
    FT_ASSERT_EQ(1, script.poisson_calls);
    FT_ASSERT(rng_engine_mutex_for_test());
    FT_ASSERT(!rng_engine_mutex_for_test()->lockState());
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-11
FT_TEST(test_rng_global_boundary_random_gamma_zero_shape)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    const auto sample = ft_random_gamma(0.0f, 1.0f);
    FT_ASSERT_EQ(0.0f, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-12
FT_TEST(test_rng_global_boundary_random_gamma_zero_scale)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    const auto sample = ft_random_gamma(2.0f, 0.0f);
    FT_ASSERT_EQ(0.0f, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-13
FT_TEST(test_rng_global_boundary_random_gamma_locked)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    const auto prior = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto sample = ft_random_gamma(2.0f, 1.0f);
    pt_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(0.0f, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-14
FT_TEST(test_rng_global_boundary_random_beta_zero_alpha)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    const auto sample = ft_random_beta(0.0f, 1.0f);
    FT_ASSERT_EQ(0.0f, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-15
FT_TEST(test_rng_global_boundary_random_beta_zero_beta)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    const auto sample = ft_random_beta(1.0f, 0.0f);
    FT_ASSERT_EQ(0.0f, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-16
FT_TEST(test_rng_global_boundary_random_beta_locked)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    const auto prior = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto sample = ft_random_beta(2.0f, 3.0f);
    pt_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(0.0f, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-17
FT_TEST(test_rng_global_boundary_random_chi_squared_negative)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    const auto sample = ft_random_chi_squared(-2.0f);
    FT_ASSERT_EQ(0.0f, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-18
FT_TEST(test_rng_global_boundary_random_chi_squared_locked)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    const auto prior = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto sample = ft_random_chi_squared(4.0f);
    pt_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(0.0f, sample);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-19
FT_TEST(test_rng_global_boundary_random_normal_zero_pair)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    rng_sampler_script script;
    const auto sample = ft_random_normal();
    FT_ASSERT_EQ(1, script.pair_calls);
    FT_ASSERT_EQ(2U, script.pair_size);
    const double expected = std::sqrt(-2.0 * std::log(1e-10));
    FT_ASSERT(std::isfinite(sample));
    FT_ASSERT(std::fabs(static_cast<double>(sample) - expected) <= expected * 1e-5);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-20
FT_TEST(test_rng_global_boundary_random_exponential_zero_draw)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    rng_sampler_script script;
    const auto sample = ft_random_exponential(2.0f);
    FT_ASSERT_EQ(1, script.single_calls);
    const double expected = -std::log(1e-10) / 2.0;
    FT_ASSERT(std::isfinite(sample));
    FT_ASSERT(std::fabs(static_cast<double>(sample) - expected) <= expected * 1e-5);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGSAMP-21
FT_TEST(test_rng_global_boundary_random_beta_equal_max)
{
    engine_snapshot guard;
    ft_seed_random_engine(SAMPLE_SEED);
    std::mt19937 reference(SAMPLE_SEED);
    rng_sampler_script script;
    script.gamma = std::numeric_limits<float>::max();
    const auto sample = ft_random_beta(2.0f, 2.0f);
    FT_ASSERT_EQ(0.5f, sample);
    FT_ASSERT_EQ(2, script.gamma_calls);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}
