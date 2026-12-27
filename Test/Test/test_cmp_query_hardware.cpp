#include "../test_internal.hpp"
#include "compatebility_system_test_hooks.hpp"
#include "../../Modules/Compatebility/compatebility_query_test_hooks.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>

namespace
{
struct hardware_probe
{
    cmp_query_native_calls saved = g_cmp_query_native;
    inline static thread_local hardware_probe *active = ft_nullptr;
    int32_t calls = 0;
    int32_t fail_at = 0;
    int32_t error = 0;
    ft_bool cpu = FT_FALSE;
    ft_bool valid = FT_TRUE;

#if defined(_WIN32) || defined(_WIN64)
    static void WINAPI processors(LPSYSTEM_INFO info)
    {
        ++active->calls;
        active->valid = active->cpu;
        *info = {};
        info->dwNumberOfProcessors = 37;
    }

    static BOOL WINAPI memory(LPMEMORYSTATUSEX info)
    {
        ++active->calls;
        active->valid = !active->cpu && info->dwLength == sizeof(*info);
        if (active->fail_at == active->calls)
        {
            SetLastError(active->error);
            return (FALSE);
        }
        info->ullTotalPhys = 8589934635ULL;
        info->ullAvailPhys = 4096U;
        return (TRUE);
    }
#elif defined(__APPLE__) && defined(__MACH__)
    static int lookup(const char *name, void *target, size_t *size, void *input, size_t input_size)
    {
        hardware_probe &p = *active;
        ++p.calls;
        p.valid = target && size && !input && input_size == 0U && errno == 0;
        if (p.cpu)
            p.valid = p.valid && std::strcmp(name, "hw.ncpu") == 0 && *size == sizeof(int32_t);
        else
            p.valid = p.valid && std::strcmp(name, "hw.memsize") == 0 && *size == sizeof(uint64_t);
        if (!p.valid || p.fail_at == p.calls)
        {
            errno = p.error;
            return (-1);
        }
        if (p.cpu)
            *static_cast<int32_t *>(target) = 37;
        else
            *static_cast<uint64_t *>(target) = 8589934635ULL;
        return (0);
    }
#else
    static long lookup(int selector) noexcept
    {
        hardware_probe &p = *active;
        ++p.calls;
        p.valid = p.valid && errno == 0;
        if (p.cpu)
            p.valid = p.valid && selector == _SC_NPROCESSORS_ONLN;
        else if (p.calls == 1)
            p.valid = p.valid && selector == _SC_PHYS_PAGES;
        else
            p.valid = p.valid && selector == _SC_PAGE_SIZE;
        if (p.fail_at == p.calls)
        {
            errno = p.error;
            return (-1);
        }
        if (p.cpu)
            return (37);
        if (p.calls == 1)
            return (2097153);
        return (4096);
    }
#endif

    hardware_probe()
    {
        cmp_clear_force_cpu_count_result();
        cmp_clear_force_total_memory_result();
        active = this;
#if defined(_WIN32) || defined(_WIN64)
        g_cmp_query_native.call_GetSystemInfo = processors;
        g_cmp_query_native.call_GlobalMemoryStatusEx = memory;
#elif defined(__APPLE__) && defined(__MACH__)
        g_cmp_query_native.call_sysctlbyname = lookup;
#else
        g_cmp_query_native.call_sysconf = lookup;
#endif
    }

    ~hardware_probe()
    {
        g_cmp_query_native = saved;
        active = ft_nullptr;
    }
};
}
#if defined(_WIN32) || defined(_WIN64)

// CSY-01
FT_TEST(test_cmp_query_windows_processors)
{
    hardware_probe p;
    p.cpu = FT_TRUE;
    FT_ASSERT_EQ(37U, cmp_get_cpu_count());
    FT_ASSERT(p.valid && p.calls == 1);
    return (1);
}
#elif defined(__APPLE__) && defined(__MACH__)

// CSY-02
FT_TEST(test_cmp_query_mac_processors)
{
    hardware_probe p;
    p.cpu = FT_TRUE;
    FT_ASSERT_EQ(37U, cmp_get_cpu_count());
    FT_ASSERT(p.valid && p.calls == 1);
    return (1);
}

// CSY-03
FT_TEST(test_cmp_query_mac_processors_failed)
{
    hardware_probe p;
    p.cpu = FT_TRUE;
    p.fail_at = 1;
    p.error = EIO;
    FT_ASSERT_EQ(0U, cmp_get_cpu_count());
    FT_ASSERT(p.valid && p.calls == 1);
    return (1);
}
#else

// CSY-04
FT_TEST(test_cmp_query_posix_processors)
{
    hardware_probe p;
    p.cpu = FT_TRUE;
    FT_ASSERT_EQ(37U, cmp_get_cpu_count());
    FT_ASSERT(p.valid && p.calls == 1);
    return (1);
}

// CSY-05
FT_TEST(test_cmp_query_posix_processors_failed)
{
    hardware_probe p;
    p.cpu = FT_TRUE;
    p.fail_at = 1;
    p.error = EIO;
    FT_ASSERT_EQ(0U, cmp_get_cpu_count());
    FT_ASSERT(p.valid && p.calls == 1);
    return (1);
}
#endif

// CSY-06
FT_TEST(test_cmp_query_null_memory)
{
    hardware_probe p;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_get_total_memory(ft_nullptr));
    FT_ASSERT_EQ(0, p.calls);
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CSY-07
FT_TEST(test_cmp_query_windows_memory)
{
    hardware_probe p;
    uint64_t total = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_get_total_memory(&total));
    FT_ASSERT_EQ(8589934635ULL, total);
    FT_ASSERT(p.valid && p.calls == 1);
    return (1);
}

// CSY-08
FT_TEST(test_cmp_query_windows_memory_failure)
{
    hardware_probe p;
    uint64_t total = 123U;
    p.fail_at = 1;
    p.error = ERROR_NOT_ENOUGH_MEMORY;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_get_total_memory(&total));
    FT_ASSERT_EQ(0U, total);
    FT_ASSERT(p.valid && p.calls == 1);
    return (1);
}

// CSY-09
FT_TEST(test_cmp_query_windows_memory_no_error)
{
    hardware_probe p;
    uint64_t total = 123U;
    p.fail_at = 1;
    p.error = 0;
    FT_ASSERT_EQ(FT_ERR_TERMINATED, cmp_get_total_memory(&total));
    FT_ASSERT_EQ(0U, total);
    FT_ASSERT(p.valid && p.calls == 1);
    return (1);
}
#elif defined(__APPLE__) && defined(__MACH__)

// CSY-10
FT_TEST(test_cmp_query_mac_memory)
{
    hardware_probe p;
    uint64_t total = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_get_total_memory(&total));
    FT_ASSERT_EQ(8589934635ULL, total);
    FT_ASSERT(p.valid && p.calls == 1);
    return (1);
}

// CSY-11
FT_TEST(test_cmp_query_mac_memory_failure)
{
    hardware_probe p;
    uint64_t total = 123U;
    p.fail_at = 1;
    p.error = ENOMEM;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_get_total_memory(&total));
    FT_ASSERT_EQ(0U, total);
    FT_ASSERT(p.valid && p.calls == 1);
    return (1);
}

// CSY-12
FT_TEST(test_cmp_query_mac_memory_no_error)
{
    hardware_probe p;
    uint64_t total = 123U;
    p.fail_at = 1;
    p.error = 0;
    FT_ASSERT_EQ(FT_ERR_TERMINATED, cmp_get_total_memory(&total));
    FT_ASSERT_EQ(0U, total);
    FT_ASSERT(p.valid && p.calls == 1);
    return (1);
}
#else

// CSY-13
FT_TEST(test_cmp_query_posix_memory)
{
    hardware_probe p;
    uint64_t total = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_get_total_memory(&total));
    FT_ASSERT_EQ(8589938688ULL, total);
    FT_ASSERT(p.valid && p.calls == 2);
    return (1);
}

// CSY-14
FT_TEST(test_cmp_query_posix_memory_failure)
{
    hardware_probe p;
    uint64_t total = 123U;
    p.fail_at = 1;
    p.error = ENOMEM;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_get_total_memory(&total));
    FT_ASSERT_EQ(0U, total);
    FT_ASSERT(p.valid && p.calls == 1);
    return (1);
}

// CSY-15
FT_TEST(test_cmp_query_posix_memory_no_error)
{
    hardware_probe p;
    uint64_t total = 123U;
    p.fail_at = 1;
    p.error = 0;
    FT_ASSERT_EQ(FT_ERR_TERMINATED, cmp_get_total_memory(&total));
    FT_ASSERT_EQ(0U, total);
    FT_ASSERT(p.valid && p.calls == 1);
    return (1);
}

// CSY-16
FT_TEST(test_cmp_query_posix_page_size_failure)
{
    hardware_probe p;
    uint64_t total = 123U;
    p.fail_at = 2;
    p.error = ENOMEM;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_get_total_memory(&total));
    FT_ASSERT_EQ(0U, total);
    FT_ASSERT(p.valid && p.calls == 2);
    return (1);
}

// CSY-17
FT_TEST(test_cmp_query_posix_page_size_no_error)
{
    hardware_probe p;
    uint64_t total = 123U;
    p.fail_at = 2;
    p.error = 0;
    FT_ASSERT_EQ(FT_ERR_TERMINATED, cmp_get_total_memory(&total));
    FT_ASSERT_EQ(0U, total);
    FT_ASSERT(p.valid && p.calls == 2);
    return (1);
}
#endif
