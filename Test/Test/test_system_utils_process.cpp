#include "../test_internal.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Sink/sink.hpp"
#include <csignal>
#include <string>

static volatile std::sig_atomic_t g_process_signal = 0;

static void remember_process_signal(int32_t number)
{
    g_process_signal = number;
    return ;
}

static ft_bool check_process_signal(int32_t number, void (*operation)(void))
{
    g_process_signal = 0;
    void (*previous)(int32_t) = std::signal(number, remember_process_signal);
    if (previous == SIG_ERR)
        return (FT_FALSE);
    operation();
    if (std::signal(number, previous) == SIG_ERR)
        return (FT_FALSE);
    return (g_process_signal == number);
}
#if !defined(_WIN32) && !defined(_WIN64)

// SU-PE-02
FT_TEST(test_system_utils_process_home_exact)
{
    const char *home = su_getenv("HOME");
    std::string saved;
    const ft_bool present = home != ft_nullptr;
    if (present)
        saved = home;
    const char *expected = "/tmp/libft home fixture";
    FT_ASSERT_EQ(0, cmp_setenv("HOME", expected, 1));
    const char *actual = su_get_home_directory();
    const ft_bool matches = actual && ft_strcmp(actual, expected) == 0;
    int32_t status;
    if (present)
        status = cmp_setenv("HOME", saved.c_str(), 1);
    else
        status = cmp_unsetenv("HOME");
    FT_ASSERT_EQ(0, status);
    FT_ASSERT(matches);
    return (1);
}
#endif

// SU-PE-04
FT_TEST(test_system_utils_process_abort)
{
    FT_ASSERT(test_expect_sigabrt_signal(su_abort));
    return (1);
}

// SU-PE-05
FT_TEST(test_system_utils_process_sigabrt)
{
    FT_ASSERT(test_expect_sigabrt_signal(su_sigabrt));
    return (1);
}

// SU-PE-06
FT_TEST(test_system_utils_process_assert_true)
{
    ft_size_t before = 0;
    ft_size_t after = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_get_record_count(&before));
    su_assert(FT_TRUE, "unexpected record");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_get_record_count(&after));
    FT_ASSERT_EQ(before, after);
    return (1);
}

// SU-PE-07
FT_TEST(test_system_utils_process_assert_false)
{
    const int32_t aborted = test_expect_sigabrt_signal([]()
    {
        su_assert(FT_FALSE, "process fixture");
    });
    (void)su_internal_take_abort_reason();
    sink_clear();
    FT_ASSERT(aborted);
    return (1);
}

// SU-PE-08
FT_TEST(test_system_utils_process_sigfpe)
{
    FT_ASSERT(check_process_signal(SIGFPE, su_sigfpe));
    return (1);
}

// SU-PE-09
FT_TEST(test_system_utils_process_sigill)
{
    FT_ASSERT(check_process_signal(SIGILL, su_sigill));
    return (1);
}

// SU-PE-10
FT_TEST(test_system_utils_process_sigint)
{
    FT_ASSERT(check_process_signal(SIGINT, su_sigint));
    return (1);
}

// SU-PE-11
FT_TEST(test_system_utils_process_sigsegv)
{
    FT_ASSERT(check_process_signal(SIGSEGV, su_sigsegv));
    return (1);
}

// SU-PE-12
FT_TEST(test_system_utils_process_sigterm)
{
    FT_ASSERT(check_process_signal(SIGTERM, su_sigterm));
    return (1);
}

static int32_t run_service_attached(const char *directory, const char *path)
{
    su_service_force_no_fork(FT_TRUE);
    const int32_t result = su_service_daemonize(directory, path, FT_FALSE);
    su_service_force_no_fork(FT_FALSE);
    return (result);
}

// SU-PE-13
FT_TEST(test_system_utils_process_skip_pid)
{
    FT_ASSERT_EQ(0, run_service_attached(".", ft_nullptr));
    return (1);
}

// SU-PE-14
FT_TEST(test_system_utils_process_invalid_directory)
{
    const char *missing = "libft_missing_service_parent_61db5c6e/child";
    FT_ASSERT_EQ(-1, run_service_attached(missing, ft_nullptr));
    return (1);
}

// SU-PE-15
FT_TEST(test_system_utils_process_invalid_pid_parent)
{
    const char *missing = "libft_missing_service_parent_61db5c6e/child";
    FT_ASSERT_EQ(-1, run_service_attached(".", missing));
    return (1);
}
