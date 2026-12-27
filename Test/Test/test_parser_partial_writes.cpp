#include "test_parser_backend_fixture.hpp"
#include <cerrno>

namespace
{
struct write_probe
{
    const char *input{};
    int32_t descriptor = -1;
    ft_size_t calls{};
    int32_t mode{};
    ft_bool matched = FT_TRUE;
};
thread_local write_probe observed;

int64_t write_byte(int32_t descriptor, const void *input, ft_size_t count)
{
    if (observed.calls == 0U)
        observed.descriptor = descriptor;
    if (observed.calls >= 3U || observed.descriptor != descriptor
        || count != 3U - observed.calls || input != observed.input + observed.calls)
    {
        observed.matched = FT_FALSE;
        errno = EIO;
        return (-1);
    }
    ++observed.calls;
    if (observed.mode == 2)
    {
        errno = 0;
        return (0);
    }
    if (observed.mode == 3 && observed.calls == 2U)
    {
        errno = EIO;
        return (-1);
    }
    return (1);
}
}

// PF-89-01
FT_TEST(test_parser_write_byte_progress)
{
    parser_fixture::private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    probe_ft_file_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_path(file.path);
    const char bytes[] = "xyz";
    observed = {};
    observed.input = bytes;
    observed.mode = 1;
    su_set_write_syscall_hook(write_byte);
    const auto result = sink.write_all(bytes, 3U);
    su_reset_write_syscall_hook();
    FT_ASSERT(observed.matched && observed.descriptor >= 0);
    FT_ASSERT_EQ(3U, observed.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(1, parser_fixture::io.closes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.write_all(bytes, 3U));
    FT_ASSERT(file.contents() == "xyz");
    return (1);
}

// PF-89-02
FT_TEST(test_parser_write_stalled)
{
    parser_fixture::private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    probe_ft_file_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_path(file.path);
    const char bytes[] = "xyz";
    observed = {};
    observed.input = bytes;
    observed.mode = 2;
    su_set_write_syscall_hook(write_byte);
    const auto result = sink.write_all(bytes, 3U);
    su_reset_write_syscall_hook();
    FT_ASSERT(observed.matched && observed.descriptor >= 0);
    FT_ASSERT_EQ(1U, observed.calls);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(1, parser_fixture::io.closes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.write_all(bytes, 3U));
    FT_ASSERT(file.contents() == "xyz");
    return (1);
}

// PF-89-03
FT_TEST(test_parser_write_failure_after_progress)
{
    parser_fixture::private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    probe_ft_file_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_path(file.path);
    const char bytes[] = "xyz";
    observed = {};
    observed.input = bytes;
    observed.mode = 3;
    su_set_write_syscall_hook(write_byte);
    const auto result = sink.write_all(bytes, 3U);
    su_reset_write_syscall_hook();
    FT_ASSERT(observed.matched && observed.descriptor >= 0);
    FT_ASSERT_EQ(2U, observed.calls);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(1, parser_fixture::io.closes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.write_all(bytes, 3U));
    FT_ASSERT(file.contents() == "xyz");
    return (1);
}
