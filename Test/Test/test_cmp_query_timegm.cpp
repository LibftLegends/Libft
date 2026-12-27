#include "../test_internal.hpp"
#include "compatebility_system_test_hooks.hpp"
#include "../../Modules/Compatebility/compatebility_query_test_hooks.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>

namespace
{
thread_local int32_t conversions = 0;
thread_local std::tm *expected_input = ft_nullptr;
thread_local ft_bool clean = FT_FALSE;

static std::time_t convert(std::tm *input) noexcept
{
    ++conversions;
    clean = errno == 0 && input == expected_input;
    return (1456791234);
}

static std::time_t observe_conversion(std::tm *input)
{
    conversions = 0;
    expected_input = input;
    clean = FT_FALSE;
    const auto saved = g_cmp_query_native;
#if defined(_WIN32) || defined(_WIN64)
    g_cmp_query_native.call__mkgmtime = convert;
#else
    g_cmp_query_native.call_timegm = convert;
#endif
    errno = EIO;
    const std::time_t result = cmp_timegm(input);
    g_cmp_query_native = saved;
    expected_input = ft_nullptr;
    return (result);
}
}

// CSY-22
FT_TEST(test_cmp_query_utc_null)
{
    FT_ASSERT_EQ(-1, observe_conversion(ft_nullptr));
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

// CSY-23
FT_TEST(test_cmp_query_utc_errno)
{
    std::tm input = {};
    FT_ASSERT_EQ(1456791234, observe_conversion(&input));
    FT_ASSERT_EQ(1, conversions);
    FT_ASSERT(clean);
    return (1);
}
