#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Compatebility/compatebility_diagnostic_test_hooks.hpp"
#include "../../Modules/Printf/printf.hpp"
#include <cstring>
#include <cerrno>
#include <climits>
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
namespace
{
struct trace_probe
{
    inline static thread_local trace_probe *active = ft_nullptr;
    cmp_diagnostic_native_calls saved = g_cmp_diagnostic_native;
    static constexpr int32_t limit = CMP_STACK_TRACE_MAX_FRAMES + 8;
    int32_t tokens[limit + 1]{};
    void *frames[limit + 1]{};
    int32_t captures = 0;
    int32_t calls = 0;
    int32_t result = 0;
    uint64_t count = 0;
    uint64_t skipped = 0;
    FILE *stream = ft_nullptr;
    char text[512]{};
#if defined(_WIN32)
    int32_t mode = 0;

    static USHORT WINAPI capture(ULONG skip, ULONG size, PVOID *dest, PULONG)
    {
        ++active->captures;
        active->count = size;
        active->skipped = skip;
        if (active->result == 1)
            dest[0] = active->tokens;
        return (static_cast<USHORT>(active->result));
    }

    static int32_t lookup(const void *, char *symbol, ft_size_t,
        char *location, ft_size_t)
    {
        ++active->calls;
        if (active->mode == 0)
            return (FT_ERR_NOT_FOUND);
        std::strcpy(symbol, "frame");
        location[0] = 0;
        if (active->mode == 1)
            std::strcpy(location, "trace.cpp:42");
        return (FT_ERR_SUCCESS);
    }
#else
    static int capture(void **dest, int size) noexcept
    {
        ++active->captures;
        active->count = static_cast<uint64_t>(size);
        int32_t index = 0;
        while (index < size && index < active->result && index < limit)
        {
            dest[index] = &active->tokens[index];
            ++index;
        }
        return (index);
    }

# if defined(__linux__)
    static int lookup(const void *, Dl_info *) noexcept
    {
        ++active->calls;
        return (0);
    }
# else
    char **list = ft_nullptr;
    int32_t released = 0;
    int32_t symbol_count = 0;

    static char **symbols(void *const *, int size) noexcept
    {
        ++active->calls;
        active->symbol_count = size;
        return (active->list);
    }

    static void release(void *ptr) noexcept
    {
        if (ptr == active->list)
        {
            ++active->released;
            active->list = ft_nullptr;
        }
        std::free(ptr);
    }

    static int lookup(const void *, Dl_info *info) noexcept
    {
        ++active->calls;
        info->dli_sname = "__fixture";
        return (1);
    }
# endif
#endif

    trace_probe()
    {
        active = this;
        int32_t index = 0;
        while (index <= limit)
            frames[index++] = &tokens[limit];
#if defined(_WIN32)
        g_cmp_diagnostic_native.call_RtlCaptureStackBackTrace = capture;
        g_cmp_diagnostic_native.call_cmp_stack_trace_symbolize_address = lookup;
#else
        g_cmp_diagnostic_native.call_backtrace = capture;
        g_cmp_diagnostic_native.call_dladdr = lookup;
# if defined(__APPLE__)
        g_cmp_diagnostic_native.call_backtrace_symbols = symbols;
        g_cmp_diagnostic_native.call_free = release;
# endif
#endif
    }

    ~trace_probe()
    {
        g_cmp_diagnostic_native = saved;
        active = ft_nullptr;
        if (stream)
            std::fclose(stream);
#if defined(__APPLE__)
        std::free(list);
#endif
    }

    ft_bool read()
    {
        std::rewind(stream);
        const auto size = std::fread(text, 1, sizeof(text) - 1U, stream);
        return (size < sizeof(text) - 1U && !std::ferror(stream));
    }
};
}

// CDI-01
FT_TEST(test_cmp_diagnostic_null_storage)
{
    trace_probe p;
    FT_ASSERT_EQ(0U, cmp_stack_trace_capture(ft_nullptr, 2U, 0U));
    FT_ASSERT_EQ(0, p.captures);
    return (1);
}

// CDI-02
FT_TEST(test_cmp_diagnostic_empty_storage)
{
    trace_probe p;
    p.result = 0;
    FT_ASSERT_EQ(0U, cmp_stack_trace_capture(p.frames, 0U, 0U));
    FT_ASSERT_EQ(0, p.captures);
    FT_ASSERT(p.frames[0] == &p.tokens[p.limit]);
    FT_ASSERT(p.frames[1] == &p.tokens[p.limit]);
    return (1);
}
#if !defined(_WIN32)

// CDI-03
FT_TEST(test_cmp_diagnostic_skip_limit)
{
    trace_probe p;
    p.result = 0;
    FT_ASSERT_EQ(0U, cmp_stack_trace_capture(p.frames, 2U, p.limit));
    FT_ASSERT_EQ(0, p.captures);
    FT_ASSERT(p.frames[0] == &p.tokens[p.limit]);
    FT_ASSERT(p.frames[1] == &p.tokens[p.limit]);
    return (1);
}

// CDI-05
FT_TEST(test_cmp_diagnostic_all_skipped)
{
    trace_probe p;
    p.result = 2;
    FT_ASSERT_EQ(0U, cmp_stack_trace_capture(p.frames, 2U, 2U));
    FT_ASSERT_EQ(1, p.captures);
    FT_ASSERT(p.frames[0] == &p.tokens[p.limit]);
    FT_ASSERT(p.frames[1] == &p.tokens[p.limit]);
    return (1);
}

// CDI-06
FT_TEST(test_cmp_diagnostic_no_frames)
{
    trace_probe p;
    p.result = 0;
    FT_ASSERT_EQ(0U, cmp_stack_trace_capture(p.frames, 2U, 0U));
    FT_ASSERT_EQ(1, p.captures);
    FT_ASSERT(p.frames[0] == &p.tokens[p.limit]);
    FT_ASSERT(p.frames[1] == &p.tokens[p.limit]);
    return (1);
}

// CDI-04
FT_TEST(test_cmp_diagnostic_capped_capture)
{
    trace_probe p;
    p.result = p.limit;
    FT_ASSERT_EQ(p.limit - 1U, cmp_stack_trace_capture(p.frames, p.limit + 1U, 1U));
    FT_ASSERT_EQ(1, p.captures);
    FT_ASSERT_EQ(p.limit, p.count);
    int32_t index = 0;
    while (index < p.limit - 1)
    {
        FT_ASSERT(p.frames[index] == &p.tokens[index + 1]);
        ++index;
    }
    FT_ASSERT(p.frames[index] == &p.tokens[p.limit]);
    return (1);
}

// DT-F08
FT_TEST(test_cmp_diagnostic_exact_capture)
{
    trace_probe p;
    p.result = 3;
    FT_ASSERT_EQ(3 - 1U, cmp_stack_trace_capture(p.frames, 2U, 1U));
    FT_ASSERT_EQ(1, p.captures);
    FT_ASSERT_EQ(3, p.count);
    int32_t index = 0;
    while (index < 3 - 1)
    {
        FT_ASSERT(p.frames[index] == &p.tokens[index + 1]);
        ++index;
    }
    FT_ASSERT(p.frames[index] == &p.tokens[p.limit]);
    return (1);
}
#else

// CDI-07
FT_TEST(test_cmp_diagnostic_native_capacity_limit)
{
    trace_probe p;
    FT_ASSERT_EQ(0U, cmp_stack_trace_capture(p.frames, USHRT_MAX + 1U, 0U));
    FT_ASSERT_EQ(1, p.captures);
    FT_ASSERT_EQ(USHRT_MAX, p.count);
    return (1);
}
# if SIZE_MAX > ULONG_MAX

// CDI-08
FT_TEST(test_cmp_diagnostic_native_skip_limit)
{
    trace_probe p;
    FT_ASSERT_EQ(0U, cmp_stack_trace_capture(p.frames, 1U, uint64_t{ULONG_MAX} + 1U));
    FT_ASSERT_EQ(1, p.captures);
    FT_ASSERT_EQ(ULONG_MAX, p.skipped);
    return (1);
}
# endif

// DT-F12
FT_TEST(test_cmp_diagnostic_windows_short_capture)
{
    trace_probe p;
    p.result = 1;
    FT_ASSERT_EQ(1U, cmp_stack_trace_capture(p.frames, 2U, 1U));
    FT_ASSERT_EQ(1, p.captures);
    FT_ASSERT_EQ(2U, p.count);
    FT_ASSERT_EQ(1U, p.skipped);
    FT_ASSERT(p.frames[0] == p.tokens && p.frames[1] == &p.tokens[p.limit]);
    return (1);
}

// DT-F13
FT_TEST(test_cmp_diagnostic_raw_frame)
{
    trace_probe p;
    p.stream = std::tmpfile();
    FT_ASSERT(p.stream != ft_nullptr);
    p.mode = 0;
    cmp_stack_trace_print(p.stream, p.frames, 1U);
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT(p.read());
    char expected[128]{};
    FT_ASSERT(pf_snprintf(expected, sizeof(expected), "    #0 %p\n", p.frames[0]) > 0);
    FT_ASSERT_EQ(0, std::strcmp(p.text, expected));
    return (1);
}

// DT-F14
FT_TEST(test_cmp_diagnostic_located_frame)
{
    trace_probe p;
    p.stream = std::tmpfile();
    FT_ASSERT(p.stream != ft_nullptr);
    p.mode = 1;
    cmp_stack_trace_print(p.stream, p.frames, 1U);
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT(p.read());
    FT_ASSERT_EQ(0, std::strcmp(p.text, "    #0 frame\n       trace.cpp:42\n"));
    return (1);
}

// DT-F15
FT_TEST(test_cmp_diagnostic_symbol_only)
{
    trace_probe p;
    p.stream = std::tmpfile();
    FT_ASSERT(p.stream != ft_nullptr);
    p.mode = 2;
    cmp_stack_trace_print(p.stream, p.frames, 1U);
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT(p.read());
    FT_ASSERT_EQ(0, std::strcmp(p.text, "    #0 frame\n"));
    return (1);
}
#endif

// DT-F10
FT_TEST(test_cmp_diagnostic_null_stream)
{
    trace_probe p;
    cmp_stack_trace_print(ft_nullptr, p.frames, 1U);
    FT_ASSERT_EQ(0, p.calls);
    return (1);
}

// CDI-09
FT_TEST(test_cmp_diagnostic_empty_trace)
{
    trace_probe p;
    p.stream = std::tmpfile();
    FT_ASSERT(p.stream != ft_nullptr);
    cmp_stack_trace_print(p.stream, p.frames, 0U);
    FT_ASSERT_EQ(0, p.calls);
    FT_ASSERT_EQ(0L, std::ftell(p.stream));
    return (1);
}

// DT-F11
FT_TEST(test_cmp_diagnostic_null_frames)
{
    trace_probe p;
    p.stream = std::tmpfile();
    FT_ASSERT(p.stream != ft_nullptr);
    cmp_stack_trace_print(p.stream, ft_nullptr, 1U);
    FT_ASSERT_EQ(0, p.calls);
    FT_ASSERT_EQ(0L, std::ftell(p.stream));
    return (1);
}
#if defined(__APPLE__)

// CDI-10
FT_TEST(test_cmp_diagnostic_mac_raw_lines)
{
    trace_probe p;
    p.stream = std::tmpfile();
    FT_ASSERT(p.stream != ft_nullptr);
    p.frames[1] = p.tokens;
    cmp_stack_trace_print(p.stream, p.frames, 2U);
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT(p.read());
    char expected[128]{};
    FT_ASSERT(pf_snprintf(expected, sizeof(expected), "    #0 %p\n    #1 %p\n", p.frames[0], p.frames[1]) > 0);
    FT_ASSERT_EQ(0, std::strcmp(expected, p.text));
    return (1);
}

// CDI-11
FT_TEST(test_cmp_diagnostic_mac_release_symbols)
{
    trace_probe p;
    p.stream = std::tmpfile();
    FT_ASSERT(p.stream != ft_nullptr);
    char first[] = "alpha";
    char second[] = "beta";
    p.list = static_cast<char **>(std::malloc(2U * sizeof(char *)));
    FT_ASSERT(p.list != ft_nullptr);
    p.list[0] = first;
    p.list[1] = second;
    cmp_stack_trace_print(p.stream, p.frames, 2U);
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT_EQ(2, p.symbol_count);
    FT_ASSERT_EQ(1, p.released);
    FT_ASSERT(p.read());
    FT_ASSERT_EQ(0, std::strcmp("    #0 alpha\n    #1 beta\n", p.text));
    return (1);
}

// CDI-24
FT_TEST(test_cmp_diagnostic_mac_single_underscore)
{
    trace_probe p;
    char symbol[64] = "seed";
    char location[64] = "seed";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_stack_trace_symbolize_address(p.tokens,
        symbol, sizeof(symbol), location, sizeof(location)));
    FT_ASSERT_EQ(1, p.calls);
    FT_ASSERT_EQ(0, std::strcmp("_fixture", symbol));
    FT_ASSERT_EQ(0, location[0]);
    return (1);
}
#endif
#endif
