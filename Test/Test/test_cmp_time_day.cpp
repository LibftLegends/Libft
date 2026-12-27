#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>
#include "../../Modules/Compatebility/compatebility_time_test_hooks.hpp"

namespace
{
struct day_probe
{
    cmp_time_native_calls saved = g_cmp_time_native;
    inline static thread_local day_probe *active = ft_nullptr;
    struct timeval output = {};
    int32_t calls = 0;
    int32_t failure = -1;
    ft_bool valid = FT_FALSE;

#if defined(_WIN32) || defined(_WIN64)
    static void WINAPI query(FILETIME *out)
    {
        ++active->calls;
        active->valid = out != ft_nullptr;
        ULARGE_INTEGER value = {};
        value.QuadPart = 116444736012345678ULL;
        out->dwLowDateTime = value.LowPart;
        out->dwHighDateTime = value.HighPart;
    }
#else
    template <typename Zone>
    static int query(struct timeval *out, Zone *zone) noexcept
    {
        ++active->calls;
        active->valid = out == &active->output && !zone;
        if (active->failure >= 0)
        {
            errno = active->failure;
            return (-1);
        }
        out->tv_sec = 834;
        out->tv_usec = 999998;
        return (0);
    }
#endif

    day_probe()
    {
        active = this;
#if defined(_WIN32) || defined(_WIN64)
        g_cmp_time_native.call_GetSystemTimeAsFileTime = query;
#else
        g_cmp_time_native.call_gettimeofday = query;
#endif
    }

    ~day_probe()
    {
        g_cmp_time_native = saved;
        active = ft_nullptr;
    }
};
}

// CTM-09
FT_TEST(test_cmp_time_contract_day_null)
{
    day_probe p;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_time_get_time_of_day(ft_nullptr));
    FT_ASSERT_EQ(0, p.calls);
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CTM-10
FT_TEST(test_cmp_time_contract_filetime)
{
    day_probe p;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_time_get_time_of_day(&p.output));
    FT_ASSERT(p.calls == 1 && p.valid);
    FT_ASSERT_EQ(1, p.output.tv_sec);
    FT_ASSERT_EQ(234567, p.output.tv_usec);
    return (1);
}
#else

// CTM-11
FT_TEST(test_cmp_time_contract_gettimeofday)
{
    day_probe p;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_time_get_time_of_day(&p.output));
    FT_ASSERT(p.calls == 1 && p.valid);
    FT_ASSERT_EQ(834, p.output.tv_sec);
    FT_ASSERT_EQ(999998, p.output.tv_usec);
    return (1);
}

// CTM-12
FT_TEST(test_cmp_time_contract_day_error_native)
{
    day_probe p;
    p.failure = ENOMEM;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_time_get_time_of_day(&p.output));
    FT_ASSERT(p.calls == 1 && p.valid);
    return (1);
}

// CTM-13
FT_TEST(test_cmp_time_contract_day_error_zero)
{
    day_probe p;
    p.failure = 0;
    FT_ASSERT_EQ(FT_ERR_IO, cmp_time_get_time_of_day(&p.output));
    FT_ASSERT(p.calls == 1 && p.valid);
    return (1);
}
#endif
