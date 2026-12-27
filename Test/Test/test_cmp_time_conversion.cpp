#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>
#include "../../Modules/Compatebility/compatebility_time_test_hooks.hpp"

namespace
{
struct conversion_probe
{
    cmp_time_native_calls saved = g_cmp_time_native;
    inline static thread_local conversion_probe *active = ft_nullptr;
    std::time_t input = 123456;
    std::tm output = {};
    int32_t calls = 0;
    int32_t error = EINVAL;
    ft_bool valid = FT_FALSE;
    ft_bool utc = FT_FALSE;

    static void record(const std::time_t *time, std::tm *out, ft_bool universal)
    {
        ++active->calls;
        active->valid = time == &active->input && out == &active->output
            && universal == active->utc;
    }

#if defined(_WIN32) || defined(_WIN64)
    static errno_t local(std::tm *out, const std::time_t *time)
    {
        record(time, out, FT_FALSE);
        return (active->error);
    }

    static errno_t universal(std::tm *out, const std::time_t *time)
    {
        record(time, out, FT_TRUE);
        return (active->error);
    }
#else
    static std::tm *local(const std::time_t *time, std::tm *out) noexcept
    {
        record(time, out, FT_FALSE);
        errno = active->error;
        return (ft_nullptr);
    }

    static std::tm *universal(const std::time_t *time, std::tm *out) noexcept
    {
        record(time, out, FT_TRUE);
        errno = active->error;
        return (ft_nullptr);
    }
#endif

    conversion_probe()
    {
        active = this;
        output.tm_year = 84;
        output.tm_sec = 17;
#if defined(_WIN32) || defined(_WIN64)
        g_cmp_time_native.call_localtime_s = local;
        g_cmp_time_native.call_gmtime_s = universal;
#else
        g_cmp_time_native.call_localtime_r = local;
        g_cmp_time_native.call_gmtime_r = universal;
#endif
    }

    ~conversion_probe()
    {
        g_cmp_time_native = saved;
        active = ft_nullptr;
    }
};
}

// CTM-01
FT_TEST(test_cmp_time_contract_localtime_null_input)
{
    conversion_probe p;
    unsigned char previous[sizeof(p.output)];
    std::memcpy(previous, &p.output, sizeof(previous));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_localtime(ft_nullptr, &p.output));
    FT_ASSERT_EQ(0, p.calls);
    FT_ASSERT_EQ(0, std::memcmp(&p.output, previous, sizeof(previous)));
    return (1);
}

// CTM-02
FT_TEST(test_cmp_time_contract_localtime_null_output)
{
    conversion_probe p;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_localtime(&p.input, ft_nullptr));
    FT_ASSERT_EQ(0, p.calls);
    return (1);
}

// CTM-03
FT_TEST(test_cmp_time_contract_gmtime_null_input)
{
    conversion_probe p;
    unsigned char previous[sizeof(p.output)];
    std::memcpy(previous, &p.output, sizeof(previous));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_gmtime(ft_nullptr, &p.output));
    FT_ASSERT_EQ(0, p.calls);
    FT_ASSERT_EQ(0, std::memcmp(&p.output, previous, sizeof(previous)));
    return (1);
}

// CTM-04
FT_TEST(test_cmp_time_contract_gmtime_null_output)
{
    conversion_probe p;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_gmtime(&p.input, ft_nullptr));
    FT_ASSERT_EQ(0, p.calls);
    return (1);
}

// CTM-05
FT_TEST(test_cmp_time_contract_localtime_error)
{
    conversion_probe p;
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EINVAL), cmp_localtime(&p.input, &p.output));
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT(p.valid);
    return (1);
}

// CTM-06
FT_TEST(test_cmp_time_contract_gmtime_error)
{
    conversion_probe p;
    p.utc = FT_TRUE;
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EINVAL), cmp_gmtime(&p.input, &p.output));
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT(p.valid);
    return (1);
}
#if !defined(_WIN32) && !defined(_WIN64)

// CTM-07
FT_TEST(test_cmp_time_contract_localtime_zero_error)
{
    conversion_probe p;
    p.error = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_localtime(&p.input, &p.output));
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT(p.valid);
    return (1);
}

// CTM-08
FT_TEST(test_cmp_time_contract_gmtime_zero_error)
{
    conversion_probe p;
    p.utc = FT_TRUE;
    p.error = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_gmtime(&p.input, &p.output));
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT(p.valid);
    return (1);
}
#endif
