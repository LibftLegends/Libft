#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>
#include "../../Modules/Compatebility/compatebility_terminal_test_hooks.hpp"

namespace
{
struct mode_probe
{
    cmp_terminal_native_calls saved = g_cmp_terminal_native;
    inline static thread_local mode_probe *active = ft_nullptr;
    int32_t handles = 0;
    int32_t queries = 0;
    int32_t changes = 0;
    char failure = 0;
    ft_bool valid = FT_TRUE;
#if defined(_WIN32) || defined(_WIN64)
    DWORD error = ERROR_NOT_ENOUGH_MEMORY;
    static constexpr DWORD initial = ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT
        | ENABLE_PROCESSED_INPUT | ENABLE_MOUSE_INPUT;

    static HANDLE WINAPI handle(DWORD channel)
    {
        ++active->handles;
        active->valid = active->valid && channel == STD_INPUT_HANDLE;
        if (active->failure == 'h')
        {
            SetLastError(active->error);
            return (INVALID_HANDLE_VALUE);
        }
        return (active);
    }

    static BOOL WINAPI get(HANDLE input, LPDWORD mode)
    {
        ++active->queries;
        active->valid = active->valid && input == active && mode;
        if (active->failure == 'g')
        {
            SetLastError(active->error);
            return (FALSE);
        }
        *mode = initial;
        return (TRUE);
    }

    static BOOL WINAPI set(HANDLE input, DWORD mode)
    {
        ++active->changes;
        DWORD expected = initial;
        if (active->changes == 1)
            expected = ENABLE_PROCESSED_INPUT | ENABLE_MOUSE_INPUT;
        active->valid = active->valid && input == active && mode == expected;
        if (active->failure == 's')
        {
            SetLastError(active->error);
            return (FALSE);
        }
        return (TRUE);
    }
#else
    struct termios original = {};

    static int tty(int fd) noexcept
    {
        ++active->handles;
        active->valid = active->valid && fd == STDIN_FILENO;
        return (active->failure != 'h');
    }

    static int get(int fd, struct termios *mode) noexcept
    {
        ++active->queries;
        active->valid = active->valid && fd == STDIN_FILENO && mode;
        if (active->failure == 'g')
        {
            errno = ENOMEM;
            return (-1);
        }
        *mode = active->original;
        return (0);
    }

    static int set(int fd, int action, const struct termios *mode) noexcept
    {
        ++active->changes;
        struct termios expected = active->original;
        if (active->changes == 1)
            expected.c_lflag &= ~(ECHO | ICANON);
        active->valid = active->valid && fd == STDIN_FILENO && action == TCSANOW
            && mode && mode->c_lflag == expected.c_lflag && mode->c_iflag == expected.c_iflag
            && mode->c_oflag == expected.c_oflag && mode->c_cflag == expected.c_cflag
            && std::memcmp(mode->c_cc, expected.c_cc, sizeof(expected.c_cc)) == 0;
        if (active->failure == 's')
        {
            errno = ENOMEM;
            return (-1);
        }
        return (0);
    }
#endif

    mode_probe()
    {
        active = this;
#if defined(_WIN32) || defined(_WIN64)
        g_cmp_terminal_native.call_GetStdHandle = handle;
        g_cmp_terminal_native.call_GetConsoleMode = get;
        g_cmp_terminal_native.call_SetConsoleMode = set;
#else
        original.c_lflag = ECHO | ICANON | ISIG;
        original.c_iflag = ICRNL;
        original.c_oflag = OPOST;
        original.c_cflag = CREAD;
        original.c_cc[VMIN] = 3;
        original.c_cc[VTIME] = 7;
        g_cmp_terminal_native.call_isatty = tty;
        g_cmp_terminal_native.call_tcgetattr = get;
        g_cmp_terminal_native.call_tcsetattr = set;
#endif
    }

    ~mode_probe()
    {
        failure = 0;
        (void)cmp_readline_disable_raw_mode();
        g_cmp_terminal_native = saved;
        active = ft_nullptr;
    }
};
}

// CTI-01
FT_TEST(test_cmp_terminal_contract_inactive)
{
    mode_probe p;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.handles == 0 && p.queries == 0 && p.changes == 0);
    return (1);
}

// CTI-02
FT_TEST(test_cmp_terminal_contract_no_output)
{
    mode_probe p;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_enable_raw_mode(ft_nullptr));
    FT_ASSERT(p.valid && p.handles == 1 && p.queries == 1 && p.changes == 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.changes == 2);
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CTI-03
FT_TEST(test_cmp_terminal_contract_handle_invalid)
{
    mode_probe p;
    p.failure = 'h';
    p.error = ERROR_INVALID_HANDLE;
    ft_bool activated = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(!activated);
    p.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.handles == 1 && p.queries == 0 && p.changes == 0);
    return (1);
}

// CTI-04
FT_TEST(test_cmp_terminal_contract_handle_error)
{
    mode_probe p;
    p.failure = 'h';
    ft_bool activated = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(!activated);
    p.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.handles == 1 && p.queries == 0 && p.changes == 0);
    return (1);
}

// CTI-05
FT_TEST(test_cmp_terminal_contract_query_invalid)
{
    mode_probe p;
    p.failure = 'g';
    p.error = ERROR_INVALID_HANDLE;
    ft_bool activated = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(!activated);
    p.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.handles == 1 && p.queries == 1 && p.changes == 0);
    return (1);
}

// CTI-06
FT_TEST(test_cmp_terminal_contract_query_error)
{
    mode_probe p;
    p.failure = 'g';
    ft_bool activated = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(!activated);
    p.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.handles == 1 && p.queries == 1 && p.changes == 0);
    return (1);
}

// CTI-07
FT_TEST(test_cmp_terminal_contract_apply_invalid)
{
    mode_probe p;
    p.failure = 's';
    p.error = ERROR_INVALID_HANDLE;
    ft_bool activated = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(!activated);
    p.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.handles == 1 && p.queries == 1 && p.changes == 1);
    return (1);
}

// CTI-08
FT_TEST(test_cmp_terminal_contract_apply_error)
{
    mode_probe p;
    p.failure = 's';
    ft_bool activated = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(!activated);
    p.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.handles == 1 && p.queries == 1 && p.changes == 1);
    return (1);
}

// CTI-09
FT_TEST(test_cmp_terminal_contract_restore_handle)
{
    mode_probe p;
    ft_bool activated = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(activated && p.valid && p.handles == 1 && p.queries == 1 && p.changes == 1);
    p.failure = 'h';
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_readline_disable_raw_mode());
    p.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.handles == 3 && p.queries == 1 && p.changes == 2);
    return (1);
}

// CTI-10
FT_TEST(test_cmp_terminal_contract_restore_mode)
{
    mode_probe p;
    ft_bool activated = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(activated && p.valid && p.handles == 1 && p.queries == 1 && p.changes == 1);
    p.failure = 's';
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_readline_disable_raw_mode());
    p.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.handles == 3 && p.queries == 1 && p.changes == 3);
    return (1);
}
#else

// CTI-11
FT_TEST(test_cmp_terminal_contract_not_tty)
{
    mode_probe p;
    p.failure = 'h';
    ft_bool activated = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(!activated);
    p.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.handles == 1 && p.queries == 0 && p.changes == 0);
    return (1);
}

// CTI-12
FT_TEST(test_cmp_terminal_contract_getattr)
{
    mode_probe p;
    p.failure = 'g';
    ft_bool activated = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(!activated);
    p.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.handles == 1 && p.queries == 1 && p.changes == 0);
    return (1);
}

// CTI-13
FT_TEST(test_cmp_terminal_contract_setattr)
{
    mode_probe p;
    p.failure = 's';
    ft_bool activated = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(!activated);
    p.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.handles == 1 && p.queries == 1 && p.changes == 1);
    return (1);
}

// CTI-14
FT_TEST(test_cmp_terminal_contract_restore_attributes)
{
    mode_probe p;
    ft_bool activated = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(activated && p.valid && p.handles == 1 && p.queries == 1 && p.changes == 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.queries == 1 && p.changes == 2);
    return (1);
}

// CTI-15
FT_TEST(test_cmp_terminal_contract_retry_attributes)
{
    mode_probe p;
    ft_bool activated = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(activated && p.valid && p.handles == 1 && p.queries == 1 && p.changes == 1);
    p.failure = 's';
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_readline_disable_raw_mode());
    p.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.handles == 1 && p.queries == 1 && p.changes == 3);
    return (1);
}

// CTI-16
FT_TEST(test_cmp_terminal_contract_repeated_enable)
{
    mode_probe p;
    ft_bool activated = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(activated && p.valid && p.handles == 1 && p.queries == 1 && p.changes == 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_enable_raw_mode(&activated));
    FT_ASSERT(!activated);
    FT_ASSERT(p.handles == 1 && p.queries == 1 && p.changes == 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_disable_raw_mode());
    FT_ASSERT(p.valid && p.changes == 2);
    return (1);
}
#endif
