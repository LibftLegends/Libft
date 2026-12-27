#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/Networking/networking.hpp"
#include <limits>
#include <cstring>

// TIME-OWN-22
FT_TEST(test_time_owner_clock_null_stop)
{
    FT_ASSERT_EQ(FT_FALSE, time_active_clock_stop(ft_nullptr));
    return (1);
}

// TIME-OWN-23
FT_TEST(test_time_owner_clock_null_restart)
{
    FT_ASSERT_EQ(FT_FALSE, time_active_clock_restart(ft_nullptr));
    return (1);
}

// TIME-OWN-24
FT_TEST(test_time_owner_clock_null_report)
{
    FT_ASSERT_EQ(0U, time_active_clock_report(ft_nullptr));
    return (1);
}

// TIME-OWN-40
FT_TEST(test_time_owner_clock_null_resume)
{
    FT_ASSERT_EQ(FT_FALSE, time_active_clock_resume(ft_nullptr));
    return (1);
}

// TIME-OWN-25
FT_TEST(test_time_owner_sleep_null_complete)
{
    FT_ASSERT_EQ(FT_TRUE, time_async_sleep_is_complete(ft_nullptr));
    return (1);
}

// TIME-OWN-26
FT_TEST(test_time_owner_sleep_null_remaining)
{
    FT_ASSERT_EQ(0, time_async_sleep_remaining_ms(ft_nullptr));
    return (1);
}

// TIME-OWN-27
FT_TEST(test_time_owner_sleep_null_poll)
{
    event_loop loop;
    event_loop_init(&loop);
    const auto result = time_async_sleep_poll(&loop, ft_nullptr);
    event_loop_clear(&loop);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    return (1);
}

static int32_t check_rejected_sample(double sample, int32_t expected)
{
    t_time_benchmark data{};
    time_benchmark_init(&data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_benchmark_add_sample(&data, 2.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_benchmark_add_sample(&data, 6.0));
    if (expected == FT_ERR_OUT_OF_RANGE)
        data.sample_count = std::numeric_limits<ft_size_t>::max();
    const auto before = data;
    FT_ASSERT_EQ(expected, time_benchmark_add_sample(&data, sample));
    FT_ASSERT_EQ(expected, data.error_code);
    FT_ASSERT_EQ(before.sample_count, data.sample_count);
    FT_ASSERT_EQ(0, std::memcmp(&before.rolling_mean_ms, &data.rolling_mean_ms, sizeof(double)));
    FT_ASSERT_EQ(0, std::memcmp(&before.rolling_m2_ms, &data.rolling_m2_ms, sizeof(double)));
    FT_ASSERT_EQ(0, std::memcmp(&before.minimum_ms, &data.minimum_ms, sizeof(double)));
    FT_ASSERT_EQ(0, std::memcmp(&before.maximum_ms, &data.maximum_ms, sizeof(double)));
    return (1);
}

// TIME-OWN-28a
FT_TEST(test_time_owner_benchmark_nan)
{
    FT_ASSERT_EQ(1, check_rejected_sample(std::numeric_limits<double>::quiet_NaN(), FT_ERR_INVALID_ARGUMENT));
    return (1);
}

// TIME-OWN-28b
FT_TEST(test_time_owner_benchmark_infinity)
{
    FT_ASSERT_EQ(1, check_rejected_sample(std::numeric_limits<double>::infinity(), FT_ERR_INVALID_ARGUMENT));
    return (1);
}

// TIME-OWN-29
FT_TEST(test_time_owner_benchmark_overflow)
{
    FT_ASSERT_EQ(1, check_rejected_sample(0.0, FT_ERR_OUT_OF_RANGE));
    return (1);
}
