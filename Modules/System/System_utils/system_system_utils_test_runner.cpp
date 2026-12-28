#include "test_system_utils_runner.hpp"

#include "../../Memory/CMA/CMA.hpp"
#ifdef LIBFT_TEST_BUILD
# include "../../Memory/CMA/cma_internal.hpp"
#endif
#include "../../Diagnostics/Sink/sink.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "../../Concurrency/PThread/pthread_lock_tracking.hpp"
#include "../../Memory/SCMA/SCMA.hpp"
#include "../Compatebility/compatebility_internal.hpp"
#include "../../Network/Networking/socket_handle.hpp"
#include "../../Network/Networking/networking.hpp"
#include "../../IO/GetNextLine/get_next_line.hpp"
#include "../../Diagnostics/Logger/logger.hpp"
#include "../../Network/API/api.hpp"
#include "../../Diagnostics/Observability/observability_task_scheduler_bridge.hpp"
#include "../../Concurrency/Threading/task_scheduler_tracing.hpp"
#include "system_utils.hpp"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <filesystem>
#include <cstring>
#include <cstdlib>
#include <exception>
#include <csignal>
#include <chrono>
#include <condition_variable>
#include <fcntl.h>
#include <mutex>
#include <thread>
#if !defined(_WIN32) && !defined(_WIN64)
# include <sys/ioctl.h>
#endif
#include <unistd.h>
#if defined(_WIN32) || defined(_WIN64)
# include <io.h>
#endif
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/pthread.hpp"
#include "../../Core/Errno/errno.hpp"

int32_t cmp_readline_terminal_width(int32_t *width_out);
#ifdef LIBFT_TEST_BUILD
void observability_task_scheduler_bridge_destroy_for_tests(void);
void task_scheduler_trace_destroy_for_tests(void);
void gnl_destroy_streams_for_tests(void);
void networking_dns_destroy_cache_for_tests(void) noexcept;
void api_retry_circuit_destroy_for_tests(void);
void ft_log_destroy_async_runtime_for_tests(void);
void ft_log_destroy_remote_health_for_tests(void);

static std::atomic<const char *> g_current_test_name;
#endif

static std::mutex g_test_failure_log_mutex;
static const int32_t TEST_PROGRESS_INTERVAL = 100;

static void append_test_failure_log(const char *message)
{
    FILE *failure_log;

    if (message == NULL)
        return ;
    g_test_failure_log_mutex.lock();
    failure_log = std::fopen("tmp/build_logs/test_failures.log", "a");
    if (failure_log != NULL)
    {
        std::fprintf(failure_log, "%s\n", message);
        std::fclose(failure_log);
    }
    g_test_failure_log_mutex.unlock();
    return ;
}

#ifndef FT_TEST_RUNNER_INITIAL_CAPACITY
# define FT_TEST_RUNNER_INITIAL_CAPACITY 4096
#endif

struct s_test_case
{
    t_test_func func;
    const char *description;
    const char *module;
    const char *name;
};

#ifdef LIBFT_TEST_BUILD
static uint32_t test_timeout_seconds(void)
{
    const char *value;
    char *end_pointer;
    unsigned long parsed_value;

    value = std::getenv("FT_TEST_TIMEOUT_SECONDS");
    if (value == NULL || value[0] == '\0')
        return (0U);
    parsed_value = std::strtoul(value, &end_pointer, 10);
    if (end_pointer == value || *end_pointer != '\0'
        || parsed_value > UINT32_MAX)
        return (0U);
    return (static_cast<uint32_t>(parsed_value));
}

static void test_abort_for_timeout(const s_test_case *test)
{
    std::fprintf(stderr, "[LIBFT][Test] timeout: %s/%s exceeded %s seconds\n",
        test->module, test->name, std::getenv("FT_TEST_TIMEOUT_SECONDS"));
    std::fflush(stderr);
    std::raise(SIGABRT);
    std::abort();
}

class test_timeout_watchdog
{
    private:
        std::atomic<ft_bool> _stop_requested;
        std::condition_variable _condition;
        std::mutex _mutex;
        ft_bool _test_active;
        const s_test_case *_active_test;
        std::chrono::steady_clock::time_point _deadline;
        std::thread _thread;

    public:
        test_timeout_watchdog() noexcept
            : _stop_requested(FT_FALSE), _condition(), _mutex(),
              _test_active(FT_FALSE), _active_test(ft_nullptr), _deadline(),
              _thread()
        {
            if (test_timeout_seconds() == 0U)
                return ;
            try
            {
                this->_thread = std::thread([this]()
                {
                    std::unique_lock<std::mutex> lock(this->_mutex);
                    while (this->_stop_requested.load(
                            std::memory_order_acquire) == FT_FALSE)
                    {
                        if (this->_test_active == FT_FALSE)
                        {
                            this->_condition.wait(lock);
                            continue ;
                        }
                        if (this->_condition.wait_until(lock, this->_deadline)
                            == std::cv_status::timeout
                            && this->_test_active != FT_FALSE)
                        {
                            const s_test_case *test;

                            test = this->_active_test;
                            lock.unlock();
                            test_abort_for_timeout(test);
                            return ;
                        }
                    }
                });
            }
            catch (...)
            {
                std::fprintf(stderr,
                    "[LIBFT][Test] unable to start persistent timeout watchdog\n");
                std::fflush(stderr);
                return ;
            }
        }

        ~test_timeout_watchdog() noexcept
        {
            this->_stop_requested.store(FT_TRUE, std::memory_order_release);
            this->_condition.notify_all();
            if (this->_thread.joinable())
                this->_thread.join();
        }

        void begin_test(const s_test_case *test) noexcept
        {
            if (!this->_thread.joinable())
                return ;
            const uint32_t timeout = test_timeout_seconds();
            if (timeout == 0U)
                return ;
            {
                std::lock_guard<std::mutex> lock(this->_mutex);
                this->_active_test = test;
                this->_deadline = std::chrono::steady_clock::now()
                    + std::chrono::seconds(timeout);
                this->_test_active = FT_TRUE;
            }
            this->_condition.notify_all();
            return ;
        }

        void finish_test() noexcept
        {
            if (!this->_thread.joinable())
                return ;
            {
                std::lock_guard<std::mutex> lock(this->_mutex);
                this->_test_active = FT_FALSE;
                this->_active_test = ft_nullptr;
            }
            this->_condition.notify_all();
            return ;
        }

        test_timeout_watchdog(const test_timeout_watchdog &other) noexcept = delete;
        test_timeout_watchdog &operator=(const test_timeout_watchdog &other) noexcept = delete;
};

static test_timeout_watchdog *g_test_timeout_watchdog = ft_nullptr;
#endif

#ifdef LIBFT_TEST_BUILD
static void write_test_trace(int32_t test_number, const s_test_case *test)
{
    FILE *trace_file;

    if (std::getenv("FT_TEST_TRACE_CURRENT_TEST") == NULL || test == NULL)
        return ;
    trace_file = std::fopen("tmp/build_logs/test_current.log", "w");
    if (trace_file == NULL)
        return ;
    std::fprintf(trace_file, "started %d %s/%s\n", test_number,
        test->module, test->name);
    std::fflush(trace_file);
    std::fclose(trace_file);
    return ;
}
#endif

static int32_t *get_test_count(void)
{
    static int32_t test_count = 0;

    return (&test_count);
}

static int32_t *get_test_capacity(void)
{
    static int32_t test_capacity = 0;

    return (&test_capacity);
}

static s_test_case **get_test_storage(void)
{
    static s_test_case *tests = NULL;

    return (&tests);
}

static s_test_case *get_tests(void)
{
    return (*get_test_storage());
}

static void release_test_storage(void)
{
    s_test_case **tests;

    tests = get_test_storage();
    if (*tests != NULL)
    {
        std::free(*tests);
        *tests = NULL;
    }
    *get_test_count() = 0;
    *get_test_capacity() = 0;
    return ;
}

static int32_t ensure_test_capacity(int32_t required_capacity)
{
    s_test_case **tests;
    int32_t *test_capacity;
    int32_t new_capacity;
    ft_size_t allocation_size;
    void *new_tests;

    if (required_capacity <= 0)
        return (FT_ERR_SUCCESS);
    tests = get_test_storage();
    test_capacity = get_test_capacity();
    if (required_capacity <= *test_capacity)
        return (FT_ERR_SUCCESS);
    new_capacity = *test_capacity;
    if (new_capacity < 1)
        new_capacity = FT_TEST_RUNNER_INITIAL_CAPACITY;
    if (new_capacity < 1)
        new_capacity = 1;
    while (new_capacity < required_capacity)
    {
        if (new_capacity > 1073741823)
        {
            new_capacity = required_capacity;
            break ;
        }
        new_capacity = new_capacity * 2;
    }
    allocation_size = sizeof(s_test_case)
        * static_cast<ft_size_t>(new_capacity);
    new_tests = std::realloc(*tests, allocation_size);
    if (new_tests == NULL)
        return (FT_ERR_NO_MEMORY);
    *tests = static_cast<s_test_case *>(new_tests);
    *test_capacity = new_capacity;
    return (FT_ERR_SUCCESS);
}

static char *get_last_failure_message(void)
{
    static char last_failure_message[2048];

    return (last_failure_message);
}

static void clear_last_failure_message(void)
{
    char *last_failure_message;

    last_failure_message = get_last_failure_message();
    last_failure_message[0] = '\0';
    return ;
}

static void set_last_failure_message(const char *message)
{
    char *last_failure_message;

    if (message == NULL)
        return ;
    last_failure_message = get_last_failure_message();
    (void)std::snprintf(last_failure_message, 2048, "%s", message);
    return ;
}

#ifdef LIBFT_TEST_BUILD
static void cleanup_test_runtimes(void)
{
    ft_test_runner_set_current_test_name("suite_cleanup");
    observability_task_scheduler_bridge_destroy_for_tests();
    task_scheduler_trace_destroy_for_tests();
    gnl_destroy_streams_for_tests();
    networking_dns_destroy_cache_for_tests();
    api_retry_circuit_destroy_for_tests();
    ft_log_destroy_async_runtime_for_tests();
    ft_log_destroy_remote_health_for_tests();
    ft_test_runner_set_current_test_name(NULL);
    return ;
}
#endif

static void sort_tests(void)
{
    s_test_case *tests;
    int32_t *test_count;

    tests = get_tests();
    test_count = get_test_count();
    std::sort(tests, tests + *test_count,
        [](const s_test_case &left_test, const s_test_case &right_test) -> bool
        {
            int module_comparison;

            module_comparison = std::strcmp(left_test.module,
                right_test.module);
            if (module_comparison != 0)
                return (module_comparison < 0);
            return (std::strcmp(left_test.name, right_test.name) < 0);
        });
    return ;
}

static const char *get_name_filter(void)
{
    const char *filter;

    filter = getenv("FT_TEST_NAME_FILTER");
    if (!filter)
        return (NULL);
    if (!filter[0])
        return (NULL);
    return (filter);
}

static const char *get_name_skip_filter(void)
{
    const char *filter;

    filter = getenv("FT_TEST_SKIP_NAME_FILTER");
    if (!filter)
        return (NULL);
    if (!filter[0])
        return (NULL);
    return (filter);
}

static int32_t filter_token_is_substring(const char *token,
    ft_size_t token_length, const char *name)
{
    ft_size_t name_index;

    if (token == NULL || name == NULL || token_length == 0)
        return (0);
    name_index = 0;
    while (name[name_index] != '\0')
    {
        if (std::strncmp(name + name_index, token, token_length) == 0)
            return (1);
        name_index++;
    }
    return (0);
}

static int32_t name_matches_filter(const char *filter, const char *name)
{
    const char *cursor;
    const char *start;
    ft_size_t length;

    cursor = filter;
    while (*cursor)
    {
        while (*cursor == ' ' || *cursor == ',')
            cursor++;
        start = cursor;
        while (*cursor && *cursor != ',')
            cursor++;
        length = static_cast<ft_size_t>(cursor - start);
        if (filter_token_is_substring(start, length, name) != 0)
            return (1);
        if (*cursor == ',')
            cursor++;
    }
    return (0);
}

static int32_t test_is_selected(const char *name_filter,
    const char *name_skip_filter, const s_test_case *test)
{
    if (name_filter && !name_matches_filter(name_filter, test->name))
        return (0);
    if (name_skip_filter && name_matches_filter(name_skip_filter, test->name))
        return (0);
    return (1);
}

static int32_t env_value_is_enabled(const char *value)
{
    if (value == NULL)
        return (0);
    if (value[0] == '\0')
        return (0);
    if (std::strcmp(value, "0") == 0)
        return (0);
    if (std::strcmp(value, "false") == 0)
        return (0);
    if (std::strcmp(value, "FALSE") == 0)
        return (0);
    if (std::strcmp(value, "no") == 0)
        return (0);
    if (std::strcmp(value, "NO") == 0)
        return (0);
    if (std::strcmp(value, "off") == 0)
        return (0);
    if (std::strcmp(value, "OFF") == 0)
        return (0);
    return (1);
}

static int32_t hide_successful_tests_enabled(void)
{
    const char *hide_successful;

    hide_successful = getenv("FT_TEST_HIDE_SUCCESSFUL");
    if (env_value_is_enabled(hide_successful) != 0)
        return (1);
    hide_successful = getenv("FT_TEST_HIDE_SUCCESSES");
    if (env_value_is_enabled(hide_successful) != 0)
        return (1);
    return (0);
}

static int32_t get_stdout_terminal_width(void)
{
#if defined(_WIN32) || defined(_WIN64)
    int32_t terminal_width;

    if (cmp_readline_terminal_width(&terminal_width) != FT_ERR_SUCCESS)
        return (80);
    if (terminal_width <= 0)
        return (80);
    return (terminal_width);
#else
    struct winsize terminal_size;

    if (isatty(STDOUT_FILENO) == 0)
        return (0);
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &terminal_size) != 0)
        return (80);
    if (terminal_size.ws_col == 0)
        return (80);
    return (static_cast<int32_t>(terminal_size.ws_col));
#endif
}

static int32_t stdout_is_terminal(void)
{
#if defined(_WIN32) || defined(_WIN64)
    return (_isatty(_fileno(stdout)) != 0);
#else
    return (isatty(STDOUT_FILENO) != 0);
#endif
}

static void print_running_test_line(int32_t test_number,
    const char *description, int32_t terminal_width)
{
    int32_t prefix_length;
    int32_t available_description_length;
    int32_t description_index;

    if (terminal_width <= 0)
        return ;
    printf("\r\033[2KRunning test %d \"", test_number);
    prefix_length = std::snprintf(ft_nullptr, 0, "Running test %d \"",
        test_number);
    available_description_length = terminal_width - prefix_length - 2;
    if (available_description_length < 0)
        available_description_length = 0;
    description_index = 0;
    while (description != ft_nullptr
        && description[description_index] != '\0'
        && description_index < available_description_length)
    {
        putchar(description[description_index]);
        description_index++;
    }
    putchar('"');
    fflush(stdout);
    return ;
}

static void reset_mutex_failure_overrides(void)
{
#ifdef LIBFT_TEST_BUILD
    pt_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    pt_lock_tracking_notify_acquired_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    pt_lock_tracking_detect_cycle_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
#endif
    return ;
}

static void report_runner_failure(const char *message)
{
    if (message == NULL)
        message = "unknown test runner failure";
    std::fprintf(stderr, "TEST RUNNER FAILURE: %s\n", message);
    {
        char failure_message[1200];

        (void)std::snprintf(failure_message, sizeof(failure_message),
            "TEST RUNNER FAILURE: %s", message);
        append_test_failure_log(failure_message);
    }
    return ;
}

static int32_t restore_descriptor_checked(int32_t saved_descriptor,
    int32_t target_descriptor, const char *message)
{
    if (saved_descriptor < 0)
        return (1);
    if (dup2(saved_descriptor, target_descriptor) < 0)
    {
        report_runner_failure(message);
        return (0);
    }
    return (1);
}

static int32_t restore_baseline_descriptors(int32_t baseline_stdin_descriptor,
    int32_t baseline_stdout_descriptor, int32_t baseline_stderr_descriptor)
{
    int32_t restore_ok;

    restore_ok = restore_descriptor_checked(baseline_stdin_descriptor,
        STDIN_FILENO, "runner failed to restore stdin after test");
    if (restore_ok == 0)
        return (0);
    restore_ok = restore_descriptor_checked(baseline_stdout_descriptor,
        STDOUT_FILENO, "runner failed to restore stdout after test");
    if (restore_ok == 0)
        return (0);
    restore_ok = restore_descriptor_checked(baseline_stderr_descriptor,
        STDERR_FILENO, "runner failed to restore stderr after test");
    if (restore_ok == 0)
        return (0);
    return (1);
}

static int32_t diagnostic_output_enabled(void)
{
    const char *diagnostic_output;

    diagnostic_output = std::getenv("FT_TEST_DIAGNOSTIC_OUTPUT");
    return (env_value_is_enabled(diagnostic_output));
}

static int32_t execute_test_function(const s_test_case *test,
    int32_t baseline_stdin_descriptor, int32_t baseline_stdout_descriptor,
    int32_t baseline_stderr_descriptor, int32_t null_descriptor)
{
    int32_t reset_error;
    int32_t result;
    int32_t preserve_output;

    /*
     * Tests which exercise abort behaviour install temporary signal handlers.
     * Reset the process-wide signal state before each test so an incomplete
     * handler cleanup cannot make a later expected abort terminate the runner.
     */
    std::signal(SIGABRT, SIG_DFL);
#if defined(SIGINT)
    std::signal(SIGINT, SIG_DFL);
#endif
#if defined(SIGTERM)
    std::signal(SIGTERM, SIG_DFL);
#endif
#if defined(SIGHUP)
    std::signal(SIGHUP, SIG_DFL);
#endif
#if defined(SIGIOT) && SIGIOT != SIGABRT
    std::signal(SIGIOT, SIG_DFL);
#endif
#if !defined(_WIN32) && !defined(_WIN64)
    sigset_t unblocked_signals;
    sigemptyset(&unblocked_signals);
    sigaddset(&unblocked_signals, SIGABRT);
#if defined(SIGINT)
    sigaddset(&unblocked_signals, SIGINT);
#endif
#if defined(SIGTERM)
    sigaddset(&unblocked_signals, SIGTERM);
#endif
#if defined(SIGHUP)
    sigaddset(&unblocked_signals, SIGHUP);
#endif
#if defined(SIGIOT) && SIGIOT != SIGABRT
    sigaddset(&unblocked_signals, SIGIOT);
#endif
    (void)pthread_sigmask(SIG_UNBLOCK, &unblocked_signals, nullptr);
#endif
    su_service_clear_signal_handlers();
#ifdef LIBFT_TEST_BUILD
    su_service_force_no_fork(FT_FALSE);
#endif

    preserve_output = diagnostic_output_enabled();
    if (preserve_output == 0 && dup2(null_descriptor, STDOUT_FILENO) < 0)
        return (0);
    if (preserve_output == 0 && dup2(null_descriptor, STDERR_FILENO) < 0)
    {
        if (restore_baseline_descriptors(baseline_stdin_descriptor,
                baseline_stdout_descriptor, baseline_stderr_descriptor) == 0)
            return (0);
        return (0);
    }
    reset_error = cma_set_alloc_limit(0);
    if (reset_error != FT_ERR_SUCCESS)
    {
        (void)restore_baseline_descriptors(baseline_stdin_descriptor,
            baseline_stdout_descriptor, baseline_stderr_descriptor);
        report_runner_failure("runner failed to reset CMA alloc limit before test");
        return (0);
    }
    sink_clear();
    reset_mutex_failure_overrides();
    clear_last_failure_message();
#ifdef LIBFT_TEST_BUILD
    ft_test_runner_set_current_test_name(test->name);
    if (g_test_timeout_watchdog != ft_nullptr)
        g_test_timeout_watchdog->begin_test(test);
    g_cma_malloc_failure_for_test = {};
    g_cma_last_arena_mutex_error_for_test = FT_ERR_SUCCESS;
#endif
    try
    {
        result = test->func();
    }
    catch (const std::exception &exception)
    {
        {
            char failure_message[2048];

            (void)std::snprintf(failure_message, sizeof(failure_message),
                "Exception in %s/%s: %s", test->module, test->name,
                exception.what());
            append_test_failure_log(failure_message);
        }
        set_last_failure_message(exception.what());
        result = 0;
    }
    catch (...)
    {
        {
            char failure_message[1024];

            (void)std::snprintf(failure_message, sizeof(failure_message),
                "Unknown exception in %s/%s", test->module, test->name);
            append_test_failure_log(failure_message);
        }
        set_last_failure_message("unknown exception");
        result = 0;
    }
    reset_error = cma_set_alloc_limit(0);
    if (reset_error != FT_ERR_SUCCESS)
    {
        (void)restore_baseline_descriptors(baseline_stdin_descriptor,
            baseline_stdout_descriptor, baseline_stderr_descriptor);
        result = 0;
    }
    sink_clear();
    reset_mutex_failure_overrides();
#ifdef LIBFT_TEST_BUILD
    if (g_test_timeout_watchdog != ft_nullptr)
        g_test_timeout_watchdog->finish_test();
#endif
    if (restore_baseline_descriptors(baseline_stdin_descriptor,
            baseline_stdout_descriptor, baseline_stderr_descriptor) == 0)
        result = 0;
    return (result);
}

#ifdef LIBFT_TEST_BUILD
int32_t ft_test_runner_reserve_capacity(int32_t required_capacity)
{
    return (ensure_test_capacity(required_capacity));
}

int32_t ft_test_runner_registered_count(void)
{
    return (*get_test_count());
}

int32_t ft_test_runner_registered_capacity(void)
{
    return (*get_test_capacity());
}

void ft_test_runner_set_current_test_name(const char *name)
{
    g_current_test_name.store(name, std::memory_order_release);
    return ;
}

const char *ft_test_runner_current_test_name(void)
{
    return (g_current_test_name.load(std::memory_order_acquire));
}
#endif

int32_t ft_register_test(t_test_func func, const char *description, const char *module, const char *name)
{
    s_test_case test_case;
    s_test_case *tests;
    int32_t *test_count;
    int32_t error_code;

    test_case.func = func;
    test_case.description = description;
    test_case.module = module;
    test_case.name = name;
    test_count = get_test_count();
    error_code = ensure_test_capacity(*test_count + 1);
    if (error_code != FT_ERR_SUCCESS)
    {
        return (error_code);
    }
    tests = get_tests();
    tests[*test_count] = test_case;
    *test_count = *test_count + 1;
    return (FT_ERR_SUCCESS);
}

void ft_test_fail(const char *expression, const char *file, int32_t line)
{
    char failure_message[1024];

    (void)std::snprintf(failure_message, sizeof(failure_message),
        "%s:%d: %s", file, line, expression);
    set_last_failure_message(failure_message);

    append_test_failure_log(failure_message);
    return ;
}

void ft_test_fail_values(const char *expression, const char *file, int32_t line,
    const char *expected_value, const char *actual_value)
{
    char failure_message[2048];

    (void)std::snprintf(failure_message, sizeof(failure_message),
        "%s:%d: %s | expected: %s | actual: %s",
        file, line, expression, expected_value, actual_value);
    set_last_failure_message(failure_message);

    append_test_failure_log(failure_message);
#ifdef LIBFT_TEST_BUILD
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    if (failure.phase != ft_nullptr && actual_value != ft_nullptr
        && std::strcmp(actual_value, "-1") == 0)
    {
        char diagnostic[192];
        (void)std::snprintf(diagnostic, sizeof(diagnostic),
            "Last CMA failure in %s, error %d, request %" FT_PRIu64
            ", limit %" FT_PRIu64 ", last arena mutex error %d",
            failure.phase, failure.error, failure.size, failure.allocation_limit,
            g_cma_last_arena_mutex_error_for_test);
        append_test_failure_log(diagnostic);
    }
#endif
    return ;
}

ft_bool ft_test_assert_condition(ft_bool condition, const char *expression,
    const char *file, int32_t line)
{
    if (condition != FT_FALSE)
        return (FT_TRUE);
    ft_test_fail(expression, file, line);
    return (FT_FALSE);
}

ft_bool ft_test_assert_values_condition(ft_bool condition,
    const char *expression, const char *file, int32_t line,
    const char *expected_value, const char *actual_value)
{
    if (condition != FT_FALSE)
        return (FT_TRUE);
    ft_test_fail_values(expression, file, line, expected_value, actual_value);
    return (FT_FALSE);
}

int32_t ft_run_registered_tests(void)
{
    FILE *log_file;
    const char *name_filter;
    const char *name_skip_filter;
    int32_t null_descriptor;
    int32_t baseline_stdin_descriptor;
    int32_t baseline_stdout_descriptor;
    int32_t baseline_stderr_descriptor;
    int32_t index;
    int32_t passed;
    s_test_case *tests;
    s_test_case current_test;
    int32_t *test_count;
    int32_t total_tests;
    int32_t selected_tests;
    int32_t hide_successful_tests;
    int32_t terminal_width;
#ifdef LIBFT_TEST_BUILD
    test_timeout_watchdog timeout_watchdog;
#endif
    std::error_code directory_error;
    std::filesystem::create_directories("tmp/build_logs", directory_error);
    if (directory_error)
    {
        std::fprintf(stderr, "Test runner: cannot create tmp/build_logs: %s\n",
            directory_error.message().c_str());
        return (1);
    }
    log_file = fopen("tmp/build_logs/test_failures.log", "w");
    if (log_file)
        fclose(log_file);
    sort_tests();
    tests = get_tests();
    test_count = get_test_count();
    name_filter = get_name_filter();
    name_skip_filter = get_name_skip_filter();
    baseline_stdin_descriptor = dup(STDIN_FILENO);
    baseline_stdout_descriptor = dup(STDOUT_FILENO);
    baseline_stderr_descriptor = dup(STDERR_FILENO);
#ifdef _WIN32
    ft_bool socket_runtime_acquired;

    socket_runtime_acquired = FT_FALSE;
    if (ft_socket_runtime_acquire() != FT_ERR_SUCCESS)
    {
        report_runner_failure("runner failed to initialize socket runtime before test loop");
        if (baseline_stdin_descriptor >= 0)
            (void)close(baseline_stdin_descriptor);
        if (baseline_stdout_descriptor >= 0)
            (void)close(baseline_stdout_descriptor);
        if (baseline_stderr_descriptor >= 0)
            (void)close(baseline_stderr_descriptor);
        release_test_storage();
        return (1);
    }
    socket_runtime_acquired = FT_TRUE;
#endif
    null_descriptor = open(cmp_service_null_device_path(), O_WRONLY);
    if (null_descriptor < 0)
    {
        report_runner_failure("runner failed to open null device before test loop");
#ifdef _WIN32
        if (socket_runtime_acquired == FT_TRUE)
            ft_socket_runtime_release();
#endif
        if (baseline_stdin_descriptor >= 0)
            (void)close(baseline_stdin_descriptor);
        if (baseline_stdout_descriptor >= 0)
            (void)close(baseline_stdout_descriptor);
        if (baseline_stderr_descriptor >= 0)
            (void)close(baseline_stderr_descriptor);
        release_test_storage();
        return (1);
    }
    total_tests = *test_count;
#ifdef LIBFT_TEST_BUILD
    g_test_timeout_watchdog = &timeout_watchdog;
#endif
    selected_tests = 0;
    hide_successful_tests = hide_successful_tests_enabled();
    const ft_bool show_running_line = hide_successful_tests == 0
        || stdout_is_terminal() != 0;
    terminal_width = 0;
    if (show_running_line)
        terminal_width = get_stdout_terminal_width();
    index = 0;
    passed = 0;
    while (index < total_tests)
    {
        tests = get_tests();
        if (!test_is_selected(name_filter, name_skip_filter, &tests[index]))
        {
            index++;
            continue ;
        }
        selected_tests++;
        current_test = tests[index];
        if (show_running_line != 0)
        {
            print_running_test_line(selected_tests, current_test.description,
                terminal_width);
        }
#ifdef LIBFT_TEST_BUILD
        write_test_trace(selected_tests, &current_test);
#endif
        if (execute_test_function(&current_test, baseline_stdin_descriptor,
                baseline_stdout_descriptor, baseline_stderr_descriptor,
                null_descriptor))
        {
            if (hide_successful_tests != 0)
            {
                if (show_running_line != 0)
                    printf("\r\033[2K");
                if (selected_tests % TEST_PROGRESS_INTERVAL == 0)
                    printf("[LIBFT][Test] %d tests completed\n", selected_tests);
            }
            else
                printf("\r\033[2K\033[32mSUCCESS\033[0m %d %s\n",
                    selected_tests, current_test.description);
            fflush(stdout);
            passed++;
        }
        else
        {
            if (show_running_line != 0)
                printf("\r\033[2K");
            printf("\033[31mFAIL\033[0m %d %s\n", selected_tests, current_test.description);
            fflush(stdout);
        }
        index++;
    }
    if (baseline_stdin_descriptor >= 0)
        (void)close(baseline_stdin_descriptor);
    if (baseline_stdout_descriptor >= 0)
        (void)close(baseline_stdout_descriptor);
    if (baseline_stderr_descriptor >= 0)
        (void)close(baseline_stderr_descriptor);
    if (null_descriptor >= 0)
        (void)close(null_descriptor);
#ifdef LIBFT_TEST_BUILD
    g_test_timeout_watchdog = ft_nullptr;
#endif
#ifdef _WIN32
    if (socket_runtime_acquired == FT_TRUE)
        ft_socket_runtime_release();
#endif
    if (selected_tests == 0)
    {
        printf("0/0 tests passed\n");
        fflush(stdout);
        release_test_storage();
        return (1);
    }
    printf("%d/%d tests passed\n", passed, selected_tests);
    fflush(stdout);
    release_test_storage();
#ifdef LIBFT_TEST_BUILD
    cleanup_test_runtimes();
#endif
    if (passed != selected_tests)
        return (1);
    return (0);
}
