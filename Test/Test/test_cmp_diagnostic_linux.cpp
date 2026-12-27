#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Compatebility/compatebility_diagnostic_test_hooks.hpp"
#include "../../Modules/Printf/printf.hpp"
#include <cstring>
#include <cerrno>
#if defined(__linux__)
namespace
{
struct helper_probe
{
    inline static thread_local helper_probe *active = ft_nullptr;
    cmp_diagnostic_native_calls saved = g_cmp_diagnostic_native;
    int32_t id;
    int32_t lookups = 0;
    int32_t pipes = 0;
    int32_t streams = 0;
    int32_t reads_closed = 0;
    int32_t writes_closed = 0;
    int32_t streams_closed = 0;
    int32_t initialized = 0;
    int32_t duplicated = 0;
    int32_t destroyed = 0;
    int32_t spawned = 0;
    int32_t waited = 0;
    ft_bool valid = FT_TRUE;
    char symbol[64] = "seed";
    char location[64] = "seed";
    FILE *input = ft_nullptr;

    static int lookup(const void *, Dl_info *info) noexcept
    {
        ++active->lookups;
        info->dli_fname = "/dev/null";
        info->dli_fbase = ft_nullptr;
        if (active->id == 12)
            return (0);
        return (1);
    }

    static int pipe_pair(int *descriptors, int flags) noexcept
    {
        ++active->pipes;
        if (flags != O_CLOEXEC)
            active->valid = FT_FALSE;
        if (active->id == 13)
            return (-1);
        descriptors[0] = 71;
        descriptors[1] = 72;
        return (0);
    }

    static int close_descriptor(int fd) noexcept
    {
        if (fd == 71)
            ++active->reads_closed;
        else if (fd == 72)
            ++active->writes_closed;
        else
            active->valid = FT_FALSE;
        return (0);
    }

    static FILE *open_stream(int fd, const char *mode) noexcept
    {
        helper_probe &p = *active;
        ++p.streams;
        if (fd != 71 || std::strcmp(mode, "r") != 0)
            p.valid = FT_FALSE;
        if (p.id == 14)
            return (ft_nullptr);
        p.input = std::tmpfile();
        if (!p.input)
        {
            p.valid = FT_FALSE;
            return (ft_nullptr);
        }
        if (p.id == 18)
            std::fputs("incomplete\n", p.input);
        else if (p.id == 19)
        {
            int32_t left = 1500;
            while (left-- > 0)
                std::fputc('a', p.input);
            std::fputs("\nfirst.cpp:1\nsecond\nsecond.cpp:2\n", p.input);
        }
        else
            std::fputs("symbol\nsource.cpp:4\n", p.input);
        std::rewind(p.input);
        return (p.input);
    }

    static int close_stream(FILE *file) noexcept
    {
        if (file != active->input)
        {
            active->valid = FT_FALSE;
            return (-1);
        }
        ++active->streams_closed;
        active->input = ft_nullptr;
        return (std::fclose(file));
    }

    static int init(posix_spawn_file_actions_t *actions) noexcept
    {
        ++active->initialized;
        if (active->id == 15)
            return (ENOMEM);
        return (posix_spawn_file_actions_init(actions));
    }

    static int duplicate(posix_spawn_file_actions_t *actions, int from, int to) noexcept
    {
        ++active->duplicated;
        if (from != 72 || to != STDOUT_FILENO)
            active->valid = FT_FALSE;
        if (active->id == 16)
            return (EBADF);
        return (posix_spawn_file_actions_adddup2(actions, from, to));
    }

    static int destroy(posix_spawn_file_actions_t *actions) noexcept
    {
        ++active->destroyed;
        return (posix_spawn_file_actions_destroy(actions));
    }

    static int spawn(pid_t *child, const char *path, const posix_spawn_file_actions_t *,
        const posix_spawnattr_t *, char *const *, char *const *) noexcept
    {
        ++active->spawned;
        if (std::strcmp(path, "addr2line") != 0)
            active->valid = FT_FALSE;
        if (active->id == 17)
            return (ENOENT);
        *child = 713;
        return (0);
    }

    static pid_t wait(pid_t child, int *, int flags) noexcept
    {
        ++active->waited;
        if (child != 713 || flags != 0 || active->streams_closed != 1)
            active->valid = FT_FALSE;
        if (active->id == 20 && active->waited == 1)
        {
            errno = EINTR;
            return (-1);
        }
        return (child);
    }

    explicit helper_probe(int32_t script) : id(script)
    {
        active = this;
        auto &calls = g_cmp_diagnostic_native;
        calls.call_dladdr = lookup;
        calls.call_pipe2 = pipe_pair;
        calls.call_fdopen = open_stream;
        calls.call_close = close_descriptor;
        calls.call_fclose = close_stream;
        calls.call_posix_spawn_file_actions_init = init;
        calls.call_posix_spawn_file_actions_adddup2 = duplicate;
        calls.call_posix_spawn_file_actions_destroy = destroy;
        calls.call_posix_spawnp = spawn;
        calls.call_waitpid = wait;
    }

    ~helper_probe()
    {
        if (input)
            std::fclose(input);
        g_cmp_diagnostic_native = saved;
        active = ft_nullptr;
    }

    int32_t resolve()
    {
        return (cmp_stack_trace_symbolize_address(this, symbol, sizeof(symbol),
            location, sizeof(location)));
    }
};
}

// CDI-12
FT_TEST(test_cmp_diagnostic_missing_module)
{
    helper_probe p(12);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, p.resolve());
    FT_ASSERT_EQ(0, p.symbol[0]);
    FT_ASSERT_EQ(0, p.location[0]);
    FT_ASSERT_EQ(1, p.lookups);
    FT_ASSERT_EQ(0, p.pipes);
    FT_ASSERT_EQ(0, p.streams);
    FT_ASSERT_EQ(0, p.reads_closed);
    FT_ASSERT_EQ(0, p.writes_closed);
    FT_ASSERT_EQ(0, p.streams_closed);
    FT_ASSERT_EQ(0, p.initialized);
    FT_ASSERT_EQ(0, p.duplicated);
    FT_ASSERT_EQ(0, p.destroyed);
    FT_ASSERT_EQ(0, p.spawned);
    FT_ASSERT_EQ(0, p.waited);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-13
FT_TEST(test_cmp_diagnostic_pipe_failure)
{
    helper_probe p(13);
    FT_ASSERT_EQ(FT_ERR_SYSTEM, p.resolve());
    FT_ASSERT_EQ(0, p.symbol[0]);
    FT_ASSERT_EQ(0, p.location[0]);
    FT_ASSERT_EQ(1, p.lookups);
    FT_ASSERT_EQ(1, p.pipes);
    FT_ASSERT_EQ(0, p.streams);
    FT_ASSERT_EQ(0, p.reads_closed);
    FT_ASSERT_EQ(0, p.writes_closed);
    FT_ASSERT_EQ(0, p.streams_closed);
    FT_ASSERT_EQ(0, p.initialized);
    FT_ASSERT_EQ(0, p.duplicated);
    FT_ASSERT_EQ(0, p.destroyed);
    FT_ASSERT_EQ(0, p.spawned);
    FT_ASSERT_EQ(0, p.waited);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-14
FT_TEST(test_cmp_diagnostic_stream_failure)
{
    helper_probe p(14);
    FT_ASSERT_EQ(FT_ERR_SYSTEM, p.resolve());
    FT_ASSERT_EQ(0, p.symbol[0]);
    FT_ASSERT_EQ(0, p.location[0]);
    FT_ASSERT_EQ(1, p.lookups);
    FT_ASSERT_EQ(1, p.pipes);
    FT_ASSERT_EQ(1, p.streams);
    FT_ASSERT_EQ(1, p.reads_closed);
    FT_ASSERT_EQ(1, p.writes_closed);
    FT_ASSERT_EQ(0, p.streams_closed);
    FT_ASSERT_EQ(0, p.initialized);
    FT_ASSERT_EQ(0, p.duplicated);
    FT_ASSERT_EQ(0, p.destroyed);
    FT_ASSERT_EQ(0, p.spawned);
    FT_ASSERT_EQ(0, p.waited);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-15
FT_TEST(test_cmp_diagnostic_actions_failure)
{
    helper_probe p(15);
    FT_ASSERT_EQ(FT_ERR_SYSTEM, p.resolve());
    FT_ASSERT_EQ(0, p.symbol[0]);
    FT_ASSERT_EQ(0, p.location[0]);
    FT_ASSERT_EQ(1, p.lookups);
    FT_ASSERT_EQ(1, p.pipes);
    FT_ASSERT_EQ(1, p.streams);
    FT_ASSERT_EQ(0, p.reads_closed);
    FT_ASSERT_EQ(1, p.writes_closed);
    FT_ASSERT_EQ(1, p.streams_closed);
    FT_ASSERT_EQ(1, p.initialized);
    FT_ASSERT_EQ(0, p.duplicated);
    FT_ASSERT_EQ(0, p.destroyed);
    FT_ASSERT_EQ(0, p.spawned);
    FT_ASSERT_EQ(0, p.waited);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-16
FT_TEST(test_cmp_diagnostic_duplicate_failure)
{
    helper_probe p(16);
    FT_ASSERT_EQ(FT_ERR_SYSTEM, p.resolve());
    FT_ASSERT_EQ(0, p.symbol[0]);
    FT_ASSERT_EQ(0, p.location[0]);
    FT_ASSERT_EQ(1, p.lookups);
    FT_ASSERT_EQ(1, p.pipes);
    FT_ASSERT_EQ(1, p.streams);
    FT_ASSERT_EQ(0, p.reads_closed);
    FT_ASSERT_EQ(1, p.writes_closed);
    FT_ASSERT_EQ(1, p.streams_closed);
    FT_ASSERT_EQ(1, p.initialized);
    FT_ASSERT_EQ(1, p.duplicated);
    FT_ASSERT_EQ(1, p.destroyed);
    FT_ASSERT_EQ(0, p.spawned);
    FT_ASSERT_EQ(0, p.waited);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-17
FT_TEST(test_cmp_diagnostic_missing_helper)
{
    helper_probe p(17);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, p.resolve());
    FT_ASSERT_EQ(0, p.symbol[0]);
    FT_ASSERT_EQ(0, p.location[0]);
    FT_ASSERT_EQ(1, p.lookups);
    FT_ASSERT_EQ(1, p.pipes);
    FT_ASSERT_EQ(1, p.streams);
    FT_ASSERT_EQ(0, p.reads_closed);
    FT_ASSERT_EQ(1, p.writes_closed);
    FT_ASSERT_EQ(1, p.streams_closed);
    FT_ASSERT_EQ(1, p.initialized);
    FT_ASSERT_EQ(1, p.duplicated);
    FT_ASSERT_EQ(1, p.destroyed);
    FT_ASSERT_EQ(1, p.spawned);
    FT_ASSERT_EQ(0, p.waited);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-18
FT_TEST(test_cmp_diagnostic_missing_location)
{
    helper_probe p(18);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, p.resolve());
    FT_ASSERT_EQ(0, p.symbol[0]);
    FT_ASSERT_EQ(0, p.location[0]);
    FT_ASSERT_EQ(1, p.lookups);
    FT_ASSERT_EQ(1, p.pipes);
    FT_ASSERT_EQ(1, p.streams);
    FT_ASSERT_EQ(0, p.reads_closed);
    FT_ASSERT_EQ(1, p.writes_closed);
    FT_ASSERT_EQ(1, p.streams_closed);
    FT_ASSERT_EQ(1, p.initialized);
    FT_ASSERT_EQ(1, p.duplicated);
    FT_ASSERT_EQ(1, p.destroyed);
    FT_ASSERT_EQ(1, p.spawned);
    FT_ASSERT_EQ(1, p.waited);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-19
FT_TEST(test_cmp_diagnostic_long_symbol)
{
    helper_probe p(19);
    FILE *out = std::tmpfile();
    FT_ASSERT(out != ft_nullptr);
    void *frames[] = {&p, &p.symbol[0]};
    cmp_stack_trace_print(out, frames, 2U);
    std::rewind(out);
    char text[512]{};
    const auto length = std::fread(text, 1, sizeof(text) - 1U, out);
    std::fclose(out);
    FT_ASSERT(length > 0U);
    char expected[512]{};
    FT_ASSERT(pf_snprintf(expected, sizeof(expected), "    #0 %p\n    #1 second\n       second.cpp:2\n", frames[0]) > 0);
    FT_ASSERT_EQ(0, std::strcmp(expected, text));
    FT_ASSERT_EQ(2, p.lookups);
    FT_ASSERT_EQ(1, p.pipes);
    FT_ASSERT_EQ(1, p.streams);
    FT_ASSERT_EQ(0, p.reads_closed);
    FT_ASSERT_EQ(1, p.writes_closed);
    FT_ASSERT_EQ(1, p.streams_closed);
    FT_ASSERT_EQ(1, p.initialized);
    FT_ASSERT_EQ(1, p.duplicated);
    FT_ASSERT_EQ(1, p.destroyed);
    FT_ASSERT_EQ(1, p.spawned);
    FT_ASSERT_EQ(1, p.waited);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-20
FT_TEST(test_cmp_diagnostic_interrupted_wait)
{
    helper_probe p(20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, p.resolve());
    FT_ASSERT_EQ(0, std::strcmp("symbol", p.symbol));
    FT_ASSERT_EQ(0, std::strcmp("source.cpp:4", p.location));
    FT_ASSERT_EQ(1, p.lookups);
    FT_ASSERT_EQ(1, p.pipes);
    FT_ASSERT_EQ(1, p.streams);
    FT_ASSERT_EQ(0, p.reads_closed);
    FT_ASSERT_EQ(1, p.writes_closed);
    FT_ASSERT_EQ(1, p.streams_closed);
    FT_ASSERT_EQ(1, p.initialized);
    FT_ASSERT_EQ(1, p.duplicated);
    FT_ASSERT_EQ(1, p.destroyed);
    FT_ASSERT_EQ(1, p.spawned);
    FT_ASSERT_EQ(2, p.waited);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
#endif
