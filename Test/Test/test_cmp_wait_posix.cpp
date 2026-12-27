#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>
#include "../../Modules/Compatebility/compatebility_wait_test_hooks.hpp"
#if !defined(_WIN32) && !defined(_WIN64)
# if defined(__linux__)
#  include <linux/futex.h>
# endif

namespace
{
struct wait_probe
{
    inline static thread_local wait_probe *active = ft_nullptr;
    cmp_wait_native_calls saved = g_cmp_wait_native;
    std::atomic<uint32_t> value{37U};
    int32_t calls = 0;
    int32_t error = 0;
    ft_bool valid = FT_TRUE;
    int32_t operation = 0;
    uint32_t count = 37U;
    ft_bool timed = FT_FALSE;

    static int fail_yield() noexcept
    {
        ++active->calls;
        errno = ENOMEM;
        return (-1);
    }

    static int fail_sleep(const timespec *request, timespec *remaining) noexcept
    {
        ++active->calls;
        if (!request || request->tv_sec != 1 || request->tv_nsec != 234000000L || remaining)
            active->valid = FT_FALSE;
        errno = EINTR;
        return (-1);
    }

# if defined(__linux__)
    static int64_t futex_call(uint32_t *address, int32_t op, uint32_t amount,
        const timespec *timeout)
    {
        wait_probe &p = *active;
        ++p.calls;
        if (address != reinterpret_cast<uint32_t *>(&p.value)
            || op != p.operation || amount != p.count
            || (p.timed && (!timeout || timeout->tv_sec != 1 || timeout->tv_nsec != 234000000L))
            || (!p.timed && timeout))
            p.valid = FT_FALSE;
        if (p.calls > 1)
            return (0);
        errno = p.error;
        return (-1);
    }
# endif

    wait_probe()
    {
        active = this;
        g_cmp_wait_native.yield = fail_yield;
        g_cmp_wait_native.sleep = fail_sleep;
# if defined(__linux__)
        g_cmp_wait_native.futex = futex_call;
# endif
    }

    ~wait_probe()
    {
        g_cmp_wait_native = saved;
        active = ft_nullptr;
    }
};
}

# if defined(__linux__)

// CWT-14
FT_TEST(test_cmp_wait_contract_untimed_value_race)
{
    wait_probe p;
    p.error = EAGAIN;
    p.operation = FUTEX_WAIT_PRIVATE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_thread_wait_uint32(&p.value, 37U));
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-15
FT_TEST(test_cmp_wait_contract_untimed_interruption_retries)
{
    wait_probe p;
    p.error = EINTR;
    p.operation = FUTEX_WAIT_PRIVATE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_thread_wait_uint32(&p.value, 37U));
    FT_ASSERT_EQ(2, p.calls);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-16
FT_TEST(test_cmp_wait_contract_untimed_error)
{
    wait_probe p;
    p.error = ENOMEM;
    p.operation = FUTEX_WAIT_PRIVATE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_thread_wait_uint32(&p.value, 37U));
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-17
FT_TEST(test_cmp_wait_contract_relative_deadline)
{
    wait_probe p;
    p.error = ETIMEDOUT;
    p.operation = FUTEX_WAIT_PRIVATE;
    p.timed = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, cmp_thread_wait_uint32_timed(&p.value, 37U, 1234U));
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-18
FT_TEST(test_cmp_wait_contract_timed_value_race)
{
    wait_probe p;
    p.error = EAGAIN;
    p.operation = FUTEX_WAIT_PRIVATE;
    p.timed = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_thread_wait_uint32_timed(&p.value, 37U, 1234U));
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-20
FT_TEST(test_cmp_wait_contract_timed_error)
{
    wait_probe p;
    p.error = ENOMEM;
    p.operation = FUTEX_WAIT_PRIVATE;
    p.timed = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_thread_wait_uint32_timed(&p.value, 37U, 1234U));
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-21
FT_TEST(test_cmp_wait_contract_wake_one_failure)
{
    wait_probe p;
    p.error = ENOMEM;
    p.operation = FUTEX_WAKE_PRIVATE;
    p.count = 1U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_thread_wake_one_uint32(&p.value));
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-22
FT_TEST(test_cmp_wait_contract_wake_all_failure)
{
    wait_probe p;
    p.error = ENOMEM;
    p.operation = FUTEX_WAKE_PRIVATE;
    p.count = 0x7FFFFFFFU;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_thread_wake_all_uint32(&p.value));
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
# endif

// CWT-39
FT_TEST(test_cmp_wait_contract_yield_errno)
{
    wait_probe p;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_thread_yield());
    FT_ASSERT_EQ(1, p.calls);
    return (1);
}

// CWT-40
FT_TEST(test_cmp_wait_contract_sleep_interruption)
{
    wait_probe p;
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EINTR), cmp_thread_sleep(1234U));
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
#endif
