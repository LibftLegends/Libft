#pragma once
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Compatebility/compatebility_diagnostic_test_hooks.hpp"
#include <cstdarg>
#include <cstring>

struct diagnostic_sink
{
    inline static thread_local diagnostic_sink *active = ft_nullptr;
    cmp_diagnostic_native_calls saved = g_cmp_diagnostic_native;
    int32_t allocations = 0;
    int32_t opens = 0;
    int32_t closes = 0;
    int32_t writes = 0;
    ft_bool fail = FT_FALSE;
    ft_bool valid = FT_TRUE;
    const char *identifier = ft_nullptr;
    char recorded[64]{};
    char message[128]{};
    char events[16]{};

    static char *allocate(ft_size_t size)
    {
        ++active->allocations;
        if (active->fail)
            return (ft_nullptr);
        return (new (std::nothrow) char[size]);
    }

    static void open(const char *id, int flags, int facility) noexcept
    {
        diagnostic_sink &s = *active;
        if (flags != (LOG_PID | LOG_CONS) || facility != LOG_USER)
            s.valid = FT_FALSE;
        if (s.opens + s.closes < 15)
            s.events[s.opens + s.closes] = 'O';
        ++s.opens;
        s.identifier = id;
    }

    static void close() noexcept
    {
        diagnostic_sink &s = *active;
        if (s.opens + s.closes < 15)
            s.events[s.opens + s.closes] = 'C';
        ++s.closes;
        s.identifier = ft_nullptr;
    }

    static void write(int priority, const char *format, ...) noexcept
    {
        diagnostic_sink &s = *active;
        ++s.writes;
        if (priority != LOG_INFO || std::strcmp(format, "%s") != 0)
        {
            s.valid = FT_FALSE;
            return ;
        }
        va_list args;
        va_start(args, format);
        std::snprintf(s.message, sizeof(s.message), "%s", va_arg(args, const char *));
        va_end(args);
        if (s.identifier)
            std::snprintf(s.recorded, sizeof(s.recorded), "%s", s.identifier);
    }

    diagnostic_sink()
    {
        active = this;
        g_cmp_diagnostic_native.allocate = allocate;
        g_cmp_diagnostic_native.call_openlog = open;
        g_cmp_diagnostic_native.call_closelog = close;
        g_cmp_diagnostic_native.call_syslog = write;
    }

    ~diagnostic_sink()
    {
        if (opens > closes)
            cmp_syslog_close();
        g_cmp_diagnostic_native = saved;
        active = ft_nullptr;
    }
};
