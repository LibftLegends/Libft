#include "../test_internal.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/System_utils/system_utils_service_test_hooks.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Sink/sink.hpp"
#include <cerrno>
#include <csignal>
#include <cstring>
#if defined(_WIN32) || defined(_WIN64)
# include <process.h>
# include <windows.h>
#else
# include <unistd.h>
# include <setjmp.h>
#endif

struct service_observation
{
    char events[32];
    ft_size_t count;
    char fail;
    int32_t written_descriptor;
    int32_t closed_descriptor;
    int32_t close_status;
};

static thread_local service_observation g_service;

static void service_event(char event)
{
    if (g_service.count < sizeof(g_service.events) - 1U)
        g_service.events[g_service.count++] = event;
    return ;
}

static FILE *record_redirect(const char *path, const char *mode, FILE *stream)
{
    char event = '?';
    if (ft_strcmp(path, cmp_service_null_device_path()) == 0)
    {
        if (stream == stdin && ft_strcmp(mode, "r") == 0)
            event = 'I';
        if (stream == stdout && ft_strcmp(mode, "w") == 0)
            event = 'O';
        if (stream == stderr && ft_strcmp(mode, "w") == 0)
            event = 'E';
    }
    service_event(event);
    if (event == g_service.fail)
    {
        errno = EIO;
        return (ft_nullptr);
    }
    return (stream);
}

static int64_t reject_service_write(int32_t descriptor, const void *, ft_size_t)
{
    g_service.written_descriptor = descriptor;
    service_event('W');
    errno = EIO;
    return (-1);
}

static int32_t close_service_file(int32_t descriptor)
{
    service_event('C');
    g_service.closed_descriptor = descriptor;
    g_service.close_status = su_close(descriptor);
    if (g_service.fail == 'C')
        return (-1);
    return (g_service.close_status);
}

#if defined(_WIN32) || defined(_WIN64)
static int32_t scripted_console_release(void)
{
    service_event('R');
    if (g_service.fail == 'R')
        SetLastError(ERROR_ACCESS_DENIED);
    else
        SetLastError(ERROR_INVALID_HANDLE);
    return (0);
}
#else
static int32_t scripted_service_fork(void)
{
    char event = 'F';
    if (g_service.count != 0U)
        event = 'B';
    service_event(event);
    if (event == g_service.fail)
        return (-1);
    if (event == 'F' && g_service.fail == 'P')
        return (123);
    return (0);
}

static int32_t scripted_session(void)
{
    service_event('S');
    if (g_service.fail == 'S')
        return (-1);
    return (42);
}

static void record_mask(uint32_t mask)
{
    if (mask == 0U)
        service_event('M');
    else
        service_event('?');
    return ;
}
#endif

static ft_bool check_service_setup(char fail, ft_bool attached, ft_bool redirect,
    int32_t expected_status, const char *events, ft_bool expect_pid)
{
    char path[96];
    char expected[64];
    char contents[128] = {};
#if defined(_WIN32) || defined(_WIN64)
    const int32_t pid = _getpid();
#else
    const int32_t pid = getpid();
#endif
    std::snprintf(path, sizeof(path), "libft_setup_%d.pid", pid);
    std::snprintf(expected, sizeof(expected), "%d\n", pid);
    FILE *fixture = std::fopen(path, "wx");
    if (!fixture)
        return (FT_FALSE);
    const char *old = "old PID contents that must be truncated";
    const int32_t seeded = std::fputs(old, fixture);
    if (std::fclose(fixture) != 0 || seeded < 0)
    {
        (void)std::remove(path);
        return (FT_FALSE);
    }
    g_service = {};
    g_service.fail = fail;
    g_su_service_hooks.before_directory = [](){ service_event('D'); };
    g_su_service_hooks.before_open = [](){ service_event('A'); };
    g_su_service_hooks.reopen = record_redirect;
    g_su_service_hooks.close_pid = close_service_file;
#if defined(_WIN32) || defined(_WIN64)
    g_su_service_hooks.release_console = scripted_console_release;
#else
    g_su_service_hooks.fork_process = scripted_service_fork;
    g_su_service_hooks.start_session = scripted_session;
    g_su_service_hooks.set_mask = record_mask;
#endif
    if (fail == 'W')
        su_set_write_syscall_hook(reject_service_write);
    su_service_force_no_fork(attached);
    const int32_t result = su_service_daemonize(".", path, redirect);
    su_service_force_no_fork(FT_FALSE);
    if (fail == 'W')
        su_reset_write_syscall_hook();
    g_su_service_hooks = {};
    fixture = std::fopen(path, "r");
    if (!fixture)
    {
        (void)std::remove(path);
        return (FT_FALSE);
    }
    const ft_size_t count = std::fread(contents, 1U, sizeof(contents), fixture);
    const ft_bool complete = std::feof(fixture) && !std::ferror(fixture);
    const int32_t closed = std::fclose(fixture);
    const int32_t removed = std::remove(path);
    if (!complete || closed != 0 || removed != 0 || result != expected_status
        || ft_strcmp(g_service.events, events) != 0 || g_service.close_status != 0)
        return (FT_FALSE);
    if (fail == 'W')
        return (count == 0U && g_service.written_descriptor >= 0
            && g_service.written_descriptor == g_service.closed_descriptor);
    const char *wanted = old;
    if (expect_pid)
        wanted = expected;
    return (count == std::strlen(wanted) && std::memcmp(contents, wanted, count) == 0);
}

// SSD-01
FT_TEST(test_system_utils_service_stdin_failure)
{
    FT_ASSERT(check_service_setup('I', FT_TRUE, FT_TRUE, -1,
        "DI", FT_FALSE));
    return (1);
}

// SSD-02
FT_TEST(test_system_utils_service_stdout_failure)
{
    FT_ASSERT(check_service_setup('O', FT_TRUE, FT_TRUE, -1,
        "DIO", FT_FALSE));
    return (1);
}

// SSD-03
FT_TEST(test_system_utils_service_stderr_failure)
{
    FT_ASSERT(check_service_setup('E', FT_TRUE, FT_TRUE, -1,
        "DIOE", FT_FALSE));
    return (1);
}

// SSD-04
FT_TEST(test_system_utils_service_redirect_order)
{
    FT_ASSERT(check_service_setup('-', FT_TRUE, FT_TRUE, 0,
        "DIOEAC", FT_TRUE));
    return (1);
}

// SSD-05
FT_TEST(test_system_utils_service_pid_write_failure)
{
    FT_ASSERT(check_service_setup('W', FT_TRUE, FT_FALSE, -1,
        "DAWC", FT_FALSE));
    return (1);
}

// SSD-06
FT_TEST(test_system_utils_service_pid_close_failure)
{
    FT_ASSERT(check_service_setup('C', FT_TRUE, FT_FALSE, -1,
        "DAC", FT_TRUE));
    return (1);
}

// SSD-07
FT_TEST(test_system_utils_service_truncate_pid)
{
    FT_ASSERT(check_service_setup('-', FT_TRUE, FT_FALSE, 0,
        "DAC", FT_TRUE));
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// SSD-08
FT_TEST(test_system_utils_service_missing_console)
{
    FT_ASSERT(check_service_setup('-', FT_FALSE, FT_TRUE, 0,
        "RDIOEAC", FT_TRUE));
    return (1);
}

// SSD-09
FT_TEST(test_system_utils_service_release_denied)
{
    FT_ASSERT(check_service_setup('R', FT_FALSE, FT_TRUE, -1,
        "R", FT_FALSE));
    return (1);
}
#else

// SSD-10
FT_TEST(test_system_utils_service_first_fork)
{
    FT_ASSERT(check_service_setup('F', FT_FALSE, FT_TRUE, -1,
        "F", FT_FALSE));
    return (1);
}

// SSD-11
FT_TEST(test_system_utils_service_parent_return)
{
    FT_ASSERT(check_service_setup('P', FT_FALSE, FT_TRUE, 1,
        "F", FT_FALSE));
    return (1);
}

// SSD-12
FT_TEST(test_system_utils_service_session_failure)
{
    FT_ASSERT(check_service_setup('S', FT_FALSE, FT_TRUE, -1,
        "FS", FT_FALSE));
    return (1);
}

// SSD-13
FT_TEST(test_system_utils_service_second_fork)
{
    FT_ASSERT(check_service_setup('B', FT_FALSE, FT_TRUE, -1,
        "FSB", FT_FALSE));
    return (1);
}

// SSD-14
FT_TEST(test_system_utils_service_final_child)
{
    FT_ASSERT(check_service_setup('-', FT_FALSE, FT_TRUE, 0,
        "FSBMDIOEAC", FT_TRUE));
    return (1);
}
#endif

#if !defined(_WIN32) && !defined(_WIN64) && defined(SIGHUP)
static volatile std::sig_atomic_t g_prior_signal = 0;
static volatile std::sig_atomic_t g_registered_signal = 0;

static void remember_prior(int32_t number)
{
    g_prior_signal = number;
    return ;
}

static void remember_registration(int32_t number, void *)
{
    g_registered_signal = number;
    return ;
}

static ft_bool service_signals_in_child(ft_bool reject)
{
    struct sigaction action = {};
    action.sa_handler = remember_prior;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGINT, &action, ft_nullptr) != 0
        || sigaction(SIGTERM, &action, ft_nullptr) != 0
        || sigaction(SIGHUP, &action, ft_nullptr) != 0)
        return (FT_FALSE);
    int32_t context = 1;
    g_su_service_hooks.fail_hangup = reject;
    const int32_t result = su_service_install_signal_handlers(
        remember_registration, &context);
    if (reject)
    {
        if (result != -1 || cmp_service_callback_present_for_test())
            return (FT_FALSE);
    }
    else
    {
        if (result != 0 || std::raise(SIGHUP) != 0
            || g_registered_signal != SIGHUP || g_prior_signal != 0)
            return (FT_FALSE);
        su_service_clear_signal_handlers();
    }
    g_registered_signal = 0;
    return (std::raise(SIGINT) == 0 && g_prior_signal == SIGINT
        && std::raise(SIGTERM) == 0 && g_prior_signal == SIGTERM
        && std::raise(SIGHUP) == 0 && g_prior_signal == SIGHUP
        && g_registered_signal == 0 && !cmp_service_callback_present_for_test());
}

static ft_bool check_service_signals(ft_bool reject)
{
    const pid_t child = fork();
    if (child < 0)
        return (FT_FALSE);
    if (child == 0)
    {
        if (service_signals_in_child(reject))
            _exit(0);
        _exit(1);
    }
    int32_t status = 0;
    return (waitpid(child, &status, 0) == child
        && WIFEXITED(status) && WEXITSTATUS(status) == 0);
}

// SSD-15
FT_TEST(test_system_utils_service_hangup_rollback)
{
    FT_ASSERT(check_service_signals(FT_TRUE));
    return (1);
}

// SSD-16
FT_TEST(test_system_utils_service_hangup_clear)
{
    FT_ASSERT(check_service_signals(FT_FALSE));
    return (1);
}

#endif

static ft_bool check_unknown_assertion(void)
{
    sink_record record = {};
    return (sink_get_record(0U, &record) == FT_ERR_SUCCESS
        && record.level == 3 && record.message != ft_nullptr
        && ft_strcmp(record.message, "Assertion failed: unknown") == 0);
}

#if !defined(_WIN32) && !defined(_WIN64)
static sigjmp_buf g_service_abort_jump;

static void return_from_assertion(int32_t)
{
    siglongjmp(g_service_abort_jump, 1);
}

// The abort fixture forks. Inspect the child sink outside the signal handler.
static void inspect_child_assertion(void)
{
    if (sigsetjmp(g_service_abort_jump, 1) == 0)
    {
        if (std::signal(SIGABRT, return_from_assertion) == SIG_ERR)
            _exit(1);
        su_assert(FT_FALSE, ft_nullptr);
        _exit(1);
    }
    if (!check_unknown_assertion() || std::signal(SIGABRT, SIG_DFL) == SIG_ERR)
        _exit(1);
    (void)std::raise(SIGABRT);
    _exit(1);
}
#endif

// SSD-17
FT_TEST(test_system_utils_service_assertion_default)
{
    sink_clear();
#if defined(_WIN32) || defined(_WIN64)
    const int32_t aborted = test_expect_sigabrt_signal([]()
    {
        su_assert(FT_FALSE, ft_nullptr);
    });
    const ft_bool matched = check_unknown_assertion();
    (void)su_internal_take_abort_reason();
    sink_clear();
    FT_ASSERT(aborted);
    FT_ASSERT(matched);
#else
    FT_ASSERT(test_expect_sigabrt_signal(inspect_child_assertion));
#endif
    return (1);
}
