#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>
#include "../../Modules/Compatebility/compatebility_time_test_hooks.hpp"
#if defined(_WIN32) || defined(_WIN64)
# include <process.h>
#endif

namespace
{
#if defined(_WIN32) || defined(_WIN64)
static intptr_t run_clock_fixture(const wchar_t *id)
{
    wchar_t file[32768] = {};
    const DWORD count = GetModuleFileNameW(ft_nullptr, file, 32768);
    if (!count || count >= 32768U)
        return (-1);
    return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-counter-test",
            id, static_cast<const wchar_t *>(ft_nullptr)));
}
#else
struct clock_probe
{
    cmp_time_native_calls saved = g_cmp_time_native;
    inline static thread_local clock_probe *active = ft_nullptr;
    int32_t calls = 0;
    int32_t failure = 0;
    ft_bool valid = FT_TRUE;
    struct timespec value = {};

    static int read_clock(clockid_t id, struct timespec *out) noexcept
    {
        clock_probe &p = *active;
        ++p.calls;
        clockid_t expected = CLOCK_MONOTONIC;
#ifdef CLOCK_MONOTONIC_RAW
        if (p.calls == 1)
            expected = CLOCK_MONOTONIC_RAW;
#endif
        p.valid = p.valid && id == expected && out;
        if (p.calls == 1 && p.failure)
        {
            errno = p.failure;
            return (-1);
        }
        *out = p.value;
        return (0);
    }

    clock_probe()
    {
        active = this;
        g_cmp_time_native.call_clock_gettime = read_clock;
    }

    ~clock_probe()
    {
        g_cmp_time_native = saved;
        active = ft_nullptr;
    }
};
#endif
}

// CTM-14
FT_TEST(test_cmp_time_contract_high_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_high_resolution_time(ft_nullptr));
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CTM-15
FT_TEST(test_cmp_time_contract_counter_failed)
{
    FT_ASSERT_EQ(0, run_clock_fixture(L"15"));
    return (1);
}

// CTM-16
FT_TEST(test_cmp_time_contract_frequency_failed)
{
    FT_ASSERT_EQ(0, run_clock_fixture(L"16"));
    return (1);
}

// CTM-17
FT_TEST(test_cmp_time_contract_zero_frequency)
{
    FT_ASSERT_EQ(0, run_clock_fixture(L"17"));
    return (1);
}

// CTM-18
FT_TEST(test_cmp_time_contract_integral_scale)
{
    FT_ASSERT_EQ(0, run_clock_fixture(L"18"));
    return (1);
}

// CTM-19
FT_TEST(test_cmp_time_contract_fractional_scale)
{
    FT_ASSERT_EQ(0, run_clock_fixture(L"19"));
    return (1);
}

// CTM-20
FT_TEST(test_cmp_time_contract_scale_overflow)
{
    FT_ASSERT_EQ(0, run_clock_fixture(L"20"));
    return (1);
}
#else
# ifdef CLOCK_MONOTONIC_RAW

// CTM-21
FT_TEST(test_cmp_time_contract_raw_fallback)
{
    clock_probe p;
    p.failure = EINVAL;
    p.value.tv_sec = 37;
    p.value.tv_nsec = 123456789;
    int64_t result = -73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_high_resolution_time(&result));
    FT_ASSERT(p.valid && p.calls == 2);
    FT_ASSERT_EQ(37123456789LL, result);
    return (1);
}

// CTM-22
FT_TEST(test_cmp_time_contract_raw_failure)
{
    clock_probe p;
    p.failure = ENOMEM;
    int64_t result = -73;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_high_resolution_time(&result));
    FT_ASSERT(p.valid && p.calls == 1);
    FT_ASSERT_EQ(-73, result);
    return (1);
}
# endif

// CTM-23
FT_TEST(test_cmp_time_contract_timespec_overflow)
{
    clock_probe p;
    p.value.tv_sec = 9223372036LL;
    p.value.tv_nsec = 854775808;
    int64_t result = -73;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, cmp_high_resolution_time(&result));
    FT_ASSERT(p.valid && p.calls == 1);
    FT_ASSERT_EQ(-73, result);
    return (1);
}
#endif

// CTM-24
FT_TEST(test_cmp_time_contract_active_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_active_clock_now_microseconds(ft_nullptr));
    return (1);
}

// CTM-25
FT_TEST(test_cmp_time_contract_active_failed)
{
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT_EQ(0, run_clock_fixture(L"25"));
#else
    clock_probe p;
    p.failure = ENOMEM;
    uint64_t output = 73;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, cmp_active_clock_now_microseconds(&output));
    FT_ASSERT(p.valid && p.calls == 1);
    FT_ASSERT_EQ(73U, output);
#endif
    return (1);
}

// CTM-26
FT_TEST(test_cmp_time_contract_active_fraction)
{
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT_EQ(0, run_clock_fixture(L"26"));
#else
    clock_probe p;
    p.value.tv_nsec = 1999;
    uint64_t output = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_active_clock_now_microseconds(&output));
    FT_ASSERT(p.valid && p.calls == 1);
    FT_ASSERT_EQ(1U, output);
#endif
    return (1);
}
