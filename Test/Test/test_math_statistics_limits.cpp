#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/math.hpp"
#include "test_parser_dom_fixture.hpp"
#include <limits>
#include <cmath>
#include <cstring>
#include <new>

// MSTS-01
FT_TEST(test_math_statistics_median_denied)
{
    const double samples[] = {
        33, 32, 31, 30, 29, 28, 27, 26, 25, 24,
        23, 22, 21, 20, 19, 18, 17, 16, 15, 14,
        13, 12, 11, 10, 9, 8, 7, 6, 5, 4,
        3, 2, 1
    };
    double snapshot[sizeof(samples) / sizeof(double)];
    std::memcpy(snapshot, samples, sizeof(samples));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    ft_bool caught = FT_FALSE;
    try
    {
        (void)ft_median(samples, 33);
    }
    catch (const std::bad_alloc &)
    {
        caught = FT_TRUE;
    }
    FT_ASSERT(caught);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(samples), heap.control.denied_size);
    FT_ASSERT_EQ(0, std::memcmp(samples, snapshot, sizeof(samples)));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    const double result = ft_median(samples, 33);
    FT_ASSERT_DOUBLE_EQ(17.0, result);
    FT_ASSERT_EQ(0, std::memcmp(samples, snapshot, sizeof(samples)));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MSTS-02
FT_TEST(test_math_statistics_mode_denied)
{
    const double samples[] = {
        30, 29, 28, 27, 26, 25, 24, 23, 22, 21,
        20, 19, 18, 17, 16, 15, 14, 13, 12, 11,
        10, 9, 8, 7, 6, 5, 4, 3, 2, 1,
        0, 7, 7
    };
    double snapshot[sizeof(samples) / sizeof(double)];
    std::memcpy(snapshot, samples, sizeof(samples));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    ft_bool caught = FT_FALSE;
    try
    {
        (void)ft_mode(samples, 33);
    }
    catch (const std::bad_alloc &)
    {
        caught = FT_TRUE;
    }
    FT_ASSERT(caught);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(samples), heap.control.denied_size);
    FT_ASSERT_EQ(0, std::memcmp(samples, snapshot, sizeof(samples)));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    const double result = ft_mode(samples, 33);
    FT_ASSERT_DOUBLE_EQ(7.0, result);
    FT_ASSERT_EQ(0, std::memcmp(samples, snapshot, sizeof(samples)));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MSTS-03
FT_TEST(test_math_statistics_median_inline)
{
    const double samples[] = {
        32, 31, 30, 29, 28, 27, 26, 25, 24, 23,
        22, 21, 20, 19, 18, 17, 16, 15, 14, 13,
        12, 11, 10, 9, 8, 7, 6, 5, 4, 3,
        2, 1
    };
    double snapshot[sizeof(samples) / sizeof(double)];
    std::memcpy(snapshot, samples, sizeof(samples));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const double result = ft_median(samples, 32);
    FT_ASSERT_DOUBLE_EQ(16.5, result);
    FT_ASSERT_EQ(0, std::memcmp(samples, snapshot, sizeof(samples)));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// MSTS-04
FT_TEST(test_math_statistics_mode_inline)
{
    const double samples[] = {
        29, 28, 27, 26, 25, 24, 23, 22, 21, 20,
        19, 18, 17, 16, 15, 14, 13, 12, 11, 10,
        9, 8, 7, 6, 5, 4, 3, 2, 1, 0,
        7, 7
    };
    double snapshot[sizeof(samples) / sizeof(double)];
    std::memcpy(snapshot, samples, sizeof(samples));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const double result = ft_mode(samples, 32);
    FT_ASSERT_DOUBLE_EQ(7.0, result);
    FT_ASSERT_EQ(0, std::memcmp(samples, snapshot, sizeof(samples)));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// MSTS-05
FT_TEST(test_math_statistics_median_ordered)
{
    const double samples[] = {
        1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
        11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
        21, 22, 23, 24, 25, 26, 27, 28, 29, 30,
        31, 32, 33
    };
    double snapshot[sizeof(samples) / sizeof(double)];
    std::memcpy(snapshot, samples, sizeof(samples));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const double result = ft_median(samples, 33);
    FT_ASSERT_DOUBLE_EQ(17.0, result);
    FT_ASSERT_EQ(0, std::memcmp(samples, snapshot, sizeof(samples)));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// MSTS-06
FT_TEST(test_math_statistics_mode_ordered)
{
    const double samples[] = {
        0, 1, 2, 3, 4, 5, 6, 7, 7, 7,
        8, 9, 10, 11, 12, 13, 14, 15, 16, 17,
        18, 19, 20, 21, 22, 23, 24, 25, 26, 27,
        28, 29, 30
    };
    double snapshot[sizeof(samples) / sizeof(double)];
    std::memcpy(snapshot, samples, sizeof(samples));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const double result = ft_mode(samples, 33);
    FT_ASSERT_DOUBLE_EQ(7.0, result);
    FT_ASSERT_EQ(0, std::memcmp(samples, snapshot, sizeof(samples)));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// MSTS-07
FT_TEST(test_math_statistics_median_heap_even)
{
    const double samples[] = {
        34, 33, 32, 31, 30, 29, 28, 27, 26, 25,
        24, 23, 22, 21, 20, 19, 18, 17, 16, 15,
        14, 13, 12, 11, 10, 9, 8, 7, 6, 5,
        4, 3, 2, 1
    };
    double snapshot[sizeof(samples) / sizeof(double)];
    std::memcpy(snapshot, samples, sizeof(samples));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const double result = ft_median(samples, 34);
    FT_ASSERT_DOUBLE_EQ(17.5, result);
    FT_ASSERT_EQ(0, std::memcmp(samples, snapshot, sizeof(samples)));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(heap.control.allocation_attempts > 0U);
    return (1);
}

// MSTS-08
FT_TEST(test_math_statistics_median_heap_signed_zero)
{
    const double samples[] = {
        -0.0, 0.0, -1, -2, -3, -4, -5, -6, -7, -8,
        -9, -10, -11, -12, -13, -14, -15, -16, 1, 2,
        3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
        13, 14, 15
    };
    double snapshot[sizeof(samples) / sizeof(double)];
    std::memcpy(snapshot, samples, sizeof(samples));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const double result = ft_median(samples, 33);
    FT_ASSERT_DOUBLE_EQ(0.0, result);
    FT_ASSERT_EQ(0, std::memcmp(samples, snapshot, sizeof(samples)));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(heap.control.allocation_attempts > 0U);
    FT_ASSERT(std::signbit(result));
    return (1);
}

// MSTS-09
FT_TEST(test_math_statistics_median_maximum)
{
    const double maximum = std::numeric_limits<double>::max();
    const double samples[] = {maximum, maximum};
    const double result = ft_median(samples, 2);
    FT_ASSERT(std::isfinite(result));
    FT_ASSERT_EQ(maximum, result);
    return (1);
}

// MSTS-10
FT_TEST(test_math_statistics_median_unordered_maximum)
{
    const double maximum = std::numeric_limits<double>::max();
    const double samples[] = {maximum, -3.0, maximum, maximum};
    const double result = ft_median(samples, 4);
    FT_ASSERT(std::isfinite(result));
    FT_ASSERT_EQ(maximum, result);
    return (1);
}

// MSTS-11
FT_TEST(test_math_statistics_mean_maximum)
{
    const double maximum = std::numeric_limits<double>::max();
    const double samples[] = {maximum, maximum};
    const double result = ft_mean(samples, 2);
    FT_ASSERT(std::isfinite(result));
    FT_ASSERT_EQ(maximum, result);
    return (1);
}

// MSTS-12
FT_TEST(test_math_statistics_variance_maximum)
{
    const double maximum = std::numeric_limits<double>::max();
    const double samples[] = {maximum, maximum};
    const double result = ft_variance(samples, 2);
    FT_ASSERT(std::isfinite(result));
    FT_ASSERT_EQ(FP_ZERO, std::fpclassify(result));
    return (1);
}

// MSTS-13
FT_TEST(test_math_statistics_stddev_maximum)
{
    const double maximum = std::numeric_limits<double>::max();
    const double samples[] = {maximum, maximum};
    const double result = ft_stddev(samples, 2);
    FT_ASSERT(std::isfinite(result));
    FT_ASSERT_EQ(FP_ZERO, std::fpclassify(result));
    return (1);
}
