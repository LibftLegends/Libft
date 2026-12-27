#include "../test_internal.hpp"
#include "../../Modules/Debug/debug.hpp"
#include "../../Modules/Debug/debug_test_hooks.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

#include <unistd.h>

static int32_t debug_capture(const char *message, ft_bool stack, const char *expected)
{
    char bytes[64]{};
    if (std::fflush(stderr) != 0)
        return (0);
    FILE *capture = std::tmpfile();
    if (capture == ft_nullptr)
        return (0);
    const int32_t saved = dup(STDERR_FILENO);
    if (saved < 0 || dup2(fileno(capture), STDERR_FILENO) < 0)
    {
        if (saved >= 0)
            close(saved);
        std::fclose(capture);
        return (0);
    }
    if (stack)
        dbg_print_stack_trace();
    else
        dbg_trace_message(message);
    const int32_t flushed = std::fflush(stderr);
    const int32_t restored = dup2(saved, STDERR_FILENO);
    close(saved);
    std::rewind(capture);
    std::size_t count = std::fread(bytes, 1U, sizeof(bytes), capture);
    const int32_t read_error = std::ferror(capture);
    std::fclose(capture);
    FT_ASSERT(restored >= 0);
    FT_ASSERT_EQ(0, flushed);
    FT_ASSERT_EQ(0, read_error);
#if defined(_WIN32)
    if (count >= 2U && bytes[count - 2U] == '\r' && bytes[count - 1U] == '\n')
    {
        bytes[count - 2U] = '\n';
        count--;
    }
#endif
    FT_ASSERT_EQ(std::strlen(expected), count);
    FT_ASSERT_EQ(0, std::memcmp(bytes, expected, count));
    return (1);
}

// DT-F01
FT_TEST(test_debug_trace_null_is_silent)
{
    return (debug_capture(ft_nullptr, FT_FALSE, ""));
}

// DT-F02
FT_TEST(test_debug_trace_empty_newline)
{
    return (debug_capture("", FT_FALSE, "\n"));
}

// DT-F03
FT_TEST(test_debug_trace_literal_percent)
{
    return (debug_capture("trace %s 100%", FT_FALSE, "trace %s 100%\n"));
}

// DT-F04
FT_TEST(test_debug_stack_trace_noop)
{
    return (debug_capture(ft_nullptr, FT_TRUE, ""));
}
