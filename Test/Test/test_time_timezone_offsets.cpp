#include "../test_internal.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Compatebility/compatebility_time_test_hooks.hpp"
#include "../../Modules/Compatebility/compatebility_query_test_hooks.hpp"
#include <cerrno>

namespace
{
thread_local int32_t local_calls;
thread_local int32_t epoch_calls;
thread_local ft_bool reject_local;
thread_local std::time_t epoch_value;
thread_local int32_t epoch_error;
thread_local std::time_t observed_time;
thread_local int32_t observed_dst;

static ft_bool local_sample(const std::time_t *input, std::tm *out)
{
    ++local_calls;
    observed_time = *input;
    if (reject_local)
        return (FT_FALSE);
    *out = std::tm{};
    out->tm_isdst = 1;
    return (FT_TRUE);
}

#if defined(_WIN32) || defined(_WIN64)
static errno_t read_local(std::tm *out, const std::time_t *input)
{
    if (!local_sample(input, out))
        return (EINVAL);
    return (0);
}
#else
static std::tm *read_local(const std::time_t *input, std::tm *out) noexcept
{
    if (!local_sample(input, out))
    {
        errno = EINVAL;
        return (ft_nullptr);
    }
    return (out);
}
#endif

static std::time_t read_epoch(std::tm *input) noexcept
{
    ++epoch_calls;
    observed_dst = input->tm_isdst;
    if (epoch_error != 0)
        errno = epoch_error;
    return (epoch_value);
}

struct timezone_scope
{
    cmp_time_native_calls saved_time = g_cmp_time_native;
    cmp_query_native_calls saved_query = g_cmp_query_native;
    int32_t saved_errno = errno;

    timezone_scope()
    {
        local_calls = 0;
        epoch_calls = 0;
        observed_time = 0;
        observed_dst = 0;
        reject_local = FT_FALSE;
        epoch_value = 5459;
        epoch_error = 0;
#if defined(_WIN32) || defined(_WIN64)
        g_cmp_time_native.call_localtime_s = read_local;
        g_cmp_query_native.call__mkgmtime = read_epoch;
#else
        g_cmp_time_native.call_localtime_r = read_local;
        g_cmp_query_native.call_timegm = read_epoch;
#endif
    }

    ~timezone_scope()
    {
        g_cmp_time_native = saved_time;
        g_cmp_query_native = saved_query;
        errno = saved_errno;
    }
};
}

// TTZ-01
FT_TEST(test_time_timezone_offsets_offset_only)
{
    timezone_scope scope;
    int32_t offset = 37;
    FT_ASSERT_EQ(FT_TRUE, time_get_local_offset(59, &offset, ft_nullptr));
    FT_ASSERT_EQ(1, local_calls);
    FT_ASSERT_EQ(59, observed_time);
    FT_ASSERT_EQ(1, epoch_calls);
    FT_ASSERT_EQ(1, observed_dst);
    FT_ASSERT_EQ(90, offset);
    return (1);
}

// TTZ-02
FT_TEST(test_time_timezone_offsets_dst_only)
{
    timezone_scope scope;
    ft_bool dst_flag = FT_FALSE;
    FT_ASSERT_EQ(FT_TRUE, time_get_local_offset(59, ft_nullptr, &dst_flag));
    FT_ASSERT_EQ(1, local_calls);
    FT_ASSERT_EQ(59, observed_time);
    FT_ASSERT_EQ(0, epoch_calls);
    FT_ASSERT_EQ(FT_TRUE, dst_flag);
    return (1);
}

// TTZ-03
FT_TEST(test_time_timezone_offsets_local_failure)
{
    timezone_scope scope;
    int32_t offset = 37;
    ft_bool dst_flag = FT_FALSE;
    reject_local = FT_TRUE;
    FT_ASSERT_EQ(FT_FALSE, time_get_local_offset(59, &offset, &dst_flag));
    FT_ASSERT_EQ(1, local_calls);
    FT_ASSERT_EQ(59, observed_time);
    FT_ASSERT_EQ(0, epoch_calls);
    FT_ASSERT_EQ(37, offset);
    FT_ASSERT_EQ(FT_FALSE, dst_flag);
    return (1);
}

// TTZ-04
FT_TEST(test_time_timezone_offsets_epoch_failure)
{
    timezone_scope scope;
    int32_t offset = 37;
    ft_bool dst_flag = FT_FALSE;
    epoch_value = -1;
    epoch_error = EOVERFLOW;
    FT_ASSERT_EQ(FT_FALSE, time_get_local_offset(59, &offset, &dst_flag));
    FT_ASSERT_EQ(1, local_calls);
    FT_ASSERT_EQ(59, observed_time);
    FT_ASSERT_EQ(1, epoch_calls);
    FT_ASSERT_EQ(1, observed_dst);
    FT_ASSERT_EQ(37, offset);
    FT_ASSERT_EQ(FT_FALSE, dst_flag);
    return (1);
}

// TTZ-05
FT_TEST(test_time_timezone_offsets_valid_negative_epoch)
{
    timezone_scope scope;
    int32_t offset = 37;
    ft_bool dst_flag = FT_FALSE;
    epoch_value = -1;
    errno = EIO;
    FT_ASSERT_EQ(FT_TRUE, time_get_local_offset(59, &offset, &dst_flag));
    FT_ASSERT_EQ(1, local_calls);
    FT_ASSERT_EQ(59, observed_time);
    FT_ASSERT_EQ(1, epoch_calls);
    FT_ASSERT_EQ(1, observed_dst);
    FT_ASSERT_EQ(-1, offset);
    FT_ASSERT_EQ(FT_TRUE, dst_flag);
    return (1);
}

// TTZ-06
FT_TEST(test_time_timezone_offsets_maximum_difference)
{
    t_time output = 7;
    FT_ASSERT_EQ(FT_TRUE, time_convert_timezone(0, INT32_MIN, INT32_MAX, &output));
    FT_ASSERT_EQ(257698037700LL, output);
    return (1);
}

// TTZ-07
FT_TEST(test_time_timezone_offsets_minimum_difference)
{
    t_time output = 7;
    FT_ASSERT_EQ(FT_TRUE, time_convert_timezone(0, INT32_MAX, INT32_MIN, &output));
    FT_ASSERT_EQ(-257698037700LL, output);
    return (1);
}
