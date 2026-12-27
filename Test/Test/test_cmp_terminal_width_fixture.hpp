#ifndef TEST_CMP_TERMINAL_WIDTH_FIXTURE_HPP
#define TEST_CMP_TERMINAL_WIDTH_FIXTURE_HPP
#include "../../Modules/Compatebility/compatebility_terminal_test_hooks.hpp"
#include <cstdarg>
#include <cerrno>

namespace
{
struct width_probe
{
    cmp_terminal_native_calls saved = g_cmp_terminal_native;
    inline static thread_local width_probe *active = ft_nullptr;
    int32_t handles = 0;
    int32_t queries = 0;
    int32_t width = 73;
    ft_bool fail = FT_FALSE;
    ft_bool valid = FT_TRUE;
#if defined(_WIN32) || defined(_WIN64)
    ft_bool no_handle = FT_FALSE;

    static HANDLE WINAPI handle(DWORD channel)
    {
        ++active->handles;
        active->valid = active->valid && channel == STD_OUTPUT_HANDLE;
        if (active->no_handle)
        {
            SetLastError(ERROR_NOT_ENOUGH_MEMORY);
            return (INVALID_HANDLE_VALUE);
        }
        return (active);
    }

    static BOOL WINAPI query(HANDLE output, PCONSOLE_SCREEN_BUFFER_INFO info)
    {
        ++active->queries;
        active->valid = active->valid && output == active && info;
        if (active->fail)
        {
            SetLastError(0);
            return (FALSE);
        }
        *info = {};
        info->dwSize.X = 200;
        info->srWindow.Left = 12;
        info->srWindow.Right = static_cast<SHORT>(11 + active->width);
        return (TRUE);
    }
#else
    template <typename Request>
    static int query(int fd, Request request, ...) noexcept
    {
        ++active->queries;
        active->valid = active->valid && fd == STDOUT_FILENO && request == TIOCGWINSZ;
        if (active->fail || !active->valid)
        {
            errno = ENOMEM;
            return (-1);
        }
        va_list args;
        va_start(args, request);
        struct winsize *info = va_arg(args, struct winsize *);
        va_end(args);
        *info = {};
        info->ws_col = static_cast<unsigned short>(active->width);
        return (0);
    }
#endif

    width_probe()
    {
        active = this;
#if defined(_WIN32) || defined(_WIN64)
        g_cmp_terminal_native.call_GetStdHandle = handle;
        g_cmp_terminal_native.call_GetConsoleScreenBufferInfo = query;
#else
        g_cmp_terminal_native.call_ioctl = query;
#endif
    }

    ~width_probe()
    {
        g_cmp_terminal_native = saved;
        active = ft_nullptr;
    }
};
}
#endif
