#include "../test_internal.hpp"
#include "compatebility_system_test_hooks.hpp"
#include "../../Modules/Compatebility/compatebility_query_test_hooks.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>

namespace
{
struct message_probe
{
    cmp_query_native_calls saved = g_cmp_query_native;
    inline static thread_local message_probe *active = ft_nullptr;
    int32_t formats = 0;
    int32_t fallbacks = 0;
    const char *text = ft_nullptr;
    ft_bool valid = FT_TRUE;
    char fallback[16] = "fallback";

    static char *lookup(int code) noexcept
    {
        ++active->fallbacks;
        active->valid = active->valid && code == 73;
        return (active->fallback);
    }

#if defined(_WIN32) || defined(_WIN64)
    static DWORD WINAPI format(DWORD flags, LPCVOID source, DWORD code, DWORD language,
        LPSTR output, DWORD size, va_list *arguments)
    {
        ++active->formats;
        active->valid = active->valid && code == 73 && !source && !arguments
            && language == MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT)
            && flags == (FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS)
            && size == 512U && output;
        if (!active->valid || !active->text)
            return (0);
        std::strcpy(output, active->text);
        return (static_cast<DWORD>(std::strlen(output)));
    }
#endif

    message_probe()
    {
        active = this;
        g_cmp_query_native.call_strerror = lookup;
#if defined(_WIN32) || defined(_WIN64)
        g_cmp_query_native.call_FormatMessageA = format;
#endif
    }

    ~message_probe()
    {
        active = ft_nullptr;
        g_cmp_query_native = saved;
    }
};
}

// CSY-18
FT_TEST(test_cmp_query_message_offset)
{
    message_probe p;
    FT_ASSERT_EQ(ft_nullptr, cmp_system_strerror(ERRNO_OFFSET));
    FT_ASSERT_EQ(0, p.formats);
    FT_ASSERT_EQ(0, p.fallbacks);
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CSY-19
FT_TEST(test_cmp_query_message_trim)
{
    message_probe p;
    p.text = "native message \t\r\n";
    const char *message = cmp_system_strerror(ERRNO_OFFSET + 73);
    FT_ASSERT(message && std::strcmp(message, "native message") == 0);
    FT_ASSERT(p.valid && p.formats == 1 && p.fallbacks == 0);
    return (1);
}

// CSY-20
FT_TEST(test_cmp_query_message_failure)
{
    message_probe p;
    const char *message = cmp_system_strerror(ERRNO_OFFSET + 73);
    FT_ASSERT(message && std::strcmp(message, "fallback") == 0);
    FT_ASSERT(p.valid && p.formats == 1 && p.fallbacks == 1);
    return (1);
}

// CSY-21
FT_TEST(test_cmp_query_message_whitespace)
{
    message_probe p;
    p.text = " \t\r\n";
    const char *message = cmp_system_strerror(ERRNO_OFFSET + 73);
    FT_ASSERT(message && std::strcmp(message, "fallback") == 0);
    FT_ASSERT(p.valid && p.formats == 1 && p.fallbacks == 1);
    return (1);
}
#endif
