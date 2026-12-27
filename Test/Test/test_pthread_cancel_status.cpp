#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/Compatebility/compatebility_wait_test_hooks.hpp"
#include <cerrno>

namespace
{
thread_local int32_t calls{};
#ifdef _WIN32
BOOL WINAPI reject_cancel(HANDLE, DWORD)
{
    ++calls;
    SetLastError(ERROR_ACCESS_DENIED);
    return (FALSE);
}
#else
int32_t reject_cancel(pthread_t) noexcept
{
    ++calls;
    errno = EINVAL;
    return (ESRCH);
}
#endif
}

#ifdef _WIN32

// PTP-19
FT_TEST(test_pthread_windows_cancel_status)
{
    const auto old_error = GetLastError();
    const auto prior = g_cmp_wait_native.terminate;
    calls = 0;
    g_cmp_wait_native.terminate = reject_cancel;
    const auto result = pt_thread_cancel(pthread_t{});
    g_cmp_wait_native.terminate = prior;
    SetLastError(old_error);
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ERROR_ACCESS_DENIED), result);
    return (1);
}
#else

// PTP-20
FT_TEST(test_pthread_posix_cancel_status)
{
    const auto old_error = errno;
    const auto prior = g_cmp_wait_native.cancel;
    calls = 0;
    g_cmp_wait_native.cancel = reject_cancel;
    const auto result = pt_thread_cancel(pthread_self());
    g_cmp_wait_native.cancel = prior;
    errno = old_error;
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ESRCH), result);
    return (1);
}
#endif
