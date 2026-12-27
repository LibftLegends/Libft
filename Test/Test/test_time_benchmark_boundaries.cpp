#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/Errno/errno.hpp"

static ft_bool benchmark_is_zero(double value)
{
    return (value >= 0.0 && value <= 0.0);
}

// TIME-SB-07
FT_TEST(test_time_benchmark_null_source_preserves_snapshot)
{
    t_time_benchmark_snapshot output{7U, 2.0, 3.0, 1.0, 5.0};
    FT_ASSERT_EQ(FT_FALSE, time_benchmark_snapshot(ft_nullptr, &output));
    FT_ASSERT_EQ(7U, output.sample_count);
    FT_ASSERT(output.average_ms >= 2.0 && output.average_ms <= 2.0);
    FT_ASSERT(output.jitter_ms >= 3.0 && output.jitter_ms <= 3.0);
    FT_ASSERT(output.minimum_ms >= 1.0 && output.minimum_ms <= 1.0);
    FT_ASSERT(output.maximum_ms >= 5.0 && output.maximum_ms <= 5.0);
    return (1);
}

// TIME-SB-08
FT_TEST(test_time_benchmark_null_snapshot_preserves_data)
{
    t_time_benchmark data{};
    time_benchmark_init(&data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_benchmark_add_sample(&data, 5.0));
    FT_ASSERT_EQ(FT_FALSE, time_benchmark_snapshot(&data, ft_nullptr));
    FT_ASSERT_EQ(1U, data.sample_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, data.error_code);
    FT_ASSERT(benchmark_is_zero(data.rolling_m2_ms));
    FT_ASSERT(data.rolling_mean_ms >= 5.0 && data.rolling_mean_ms <= 5.0);
    FT_ASSERT(data.minimum_ms >= 5.0 && data.minimum_ms <= 5.0);
    FT_ASSERT(data.maximum_ms >= 5.0 && data.maximum_ms <= 5.0);
    return (1);
}

// TIME-SB-09a
FT_TEST(test_time_benchmark_null_sample_count)
{
    FT_ASSERT_EQ(0U, time_benchmark_get_sample_count(ft_nullptr));
    return (1);
}

// TIME-SB-09b
FT_TEST(test_time_benchmark_null_average_ms)
{
    FT_ASSERT(benchmark_is_zero(time_benchmark_get_average_ms(ft_nullptr)));
    return (1);
}

// TIME-SB-09c
FT_TEST(test_time_benchmark_null_jitter_ms)
{
    FT_ASSERT(benchmark_is_zero(time_benchmark_get_jitter_ms(ft_nullptr)));
    return (1);
}

// TIME-SB-09d
FT_TEST(test_time_benchmark_null_minimum_ms)
{
    FT_ASSERT(benchmark_is_zero(time_benchmark_get_minimum_ms(ft_nullptr)));
    return (1);
}

// TIME-SB-09e
FT_TEST(test_time_benchmark_null_maximum_ms)
{
    FT_ASSERT(benchmark_is_zero(time_benchmark_get_maximum_ms(ft_nullptr)));
    return (1);
}

// TIME-SB-09f
FT_TEST(test_time_benchmark_null_error)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, time_benchmark_get_error(ft_nullptr));
    return (1);
}

// TIME-SB-09g
FT_TEST(test_time_benchmark_null_error_message)
{
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_INVALID_ARGUMENT),
        time_benchmark_get_error_str(ft_nullptr));
    return (1);
}

// TIME-SB-16
FT_TEST(test_time_benchmark_null_add)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, time_benchmark_add_sample(ft_nullptr, 3.5));
    return (1);
}

// TIME-SB-17
FT_TEST(test_time_benchmark_fresh_snapshot)
{
    t_time_benchmark data{};
    time_benchmark_init(&data);
    t_time_benchmark_snapshot output{7U, 2.0, 3.0, 1.0, 5.0};
    FT_ASSERT_EQ(FT_TRUE, time_benchmark_snapshot(&data, &output));
    FT_ASSERT_EQ(0U, output.sample_count);
    FT_ASSERT(benchmark_is_zero(output.average_ms));
    FT_ASSERT(benchmark_is_zero(output.jitter_ms));
    FT_ASSERT(benchmark_is_zero(output.minimum_ms));
    FT_ASSERT(benchmark_is_zero(output.maximum_ms));
    return (1);
}

// TIME-SB-18
FT_TEST(test_time_benchmark_single_sample_jitter)
{
    t_time_benchmark data{};
    time_benchmark_init(&data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_benchmark_add_sample(&data, 4.0));
    FT_ASSERT(benchmark_is_zero(time_benchmark_get_jitter_ms(&data)));
    return (1);
}

// TIME-SB-19
FT_TEST(test_time_benchmark_rejected_sample_jitter)
{
    t_time_benchmark data{};
    time_benchmark_init(&data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_benchmark_add_sample(&data, 2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_benchmark_add_sample(&data, 6.0));
    FT_ASSERT(time_benchmark_get_jitter_ms(&data) > 2.8);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, time_benchmark_add_sample(&data, -1.0));
    FT_ASSERT(benchmark_is_zero(time_benchmark_get_jitter_ms(&data)));
    FT_ASSERT(data.rolling_m2_ms > 7.9);
    FT_ASSERT_EQ(2U, data.sample_count);
    return (1);
}
