#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/GetNextLine/gnl_stream.hpp"
#include "../../Modules/File/file_stdio_test_hooks.hpp"
#include <cerrno>
#include <cstdio>
#include <unistd.h>

namespace
{
struct stream_file;
thread_local stream_file *active_file;

struct stream_file
{
    char path[1024]{};
    int32_t descriptor = -1;
    FILE *handle = ft_nullptr;
    int32_t closes = 0;
    int32_t close_status = EOF;
    ft_bool fail_close = FT_FALSE;
    stream_file *previous = active_file;
    file_stdio_test_hooks saved = g_file_stdio;

    static int32_t record_close(FILE *file) noexcept
    {
        stream_file *item = active_file;
        while (item != ft_nullptr && item->handle != file)
            item = item->previous;
        if (item == ft_nullptr)
            return (std::fclose(file));
        ++item->closes;
        item->close_status = std::fclose(file);
        item->handle = ft_nullptr;
        if (item->fail_close)
        {
            errno = EIO;
            return (EOF);
        }
        return (item->close_status);
    }

    stream_file()
    {
        active_file = this;
        g_file_stdio.close = record_close;
    }

    ~stream_file()
    {
        active_file = previous;
        g_file_stdio = saved;
        if (handle != ft_nullptr)
            (void)std::fclose(handle);
        if (path[0] != 0)
            (void)unlink(path);
    }

    int32_t prepare(char value)
    {
        descriptor = test_create_temp_file_from_template(path, sizeof(path), "streamXXXXXX");
        if (descriptor < 0)
            return (0);
        if (write(descriptor, &value, 1) == 1 && lseek(descriptor, 0, SEEK_SET) == 0)
            handle = fdopen(descriptor, "rb");
        if (handle == ft_nullptr)
        {
            (void)close(descriptor);
            return (0);
        }
        return (1);
    }

    int32_t check_closed() const
    {
        errno = 0;
        const auto position = lseek(descriptor, 0, SEEK_CUR);
        const int32_t error = errno;
        FT_ASSERT_EQ(-1, position);
        FT_ASSERT_EQ(EBADF, error);
        FT_ASSERT_EQ(1, closes);
        FT_ASSERT_EQ(0, close_status);
        FT_ASSERT(handle == ft_nullptr);
        return (1);
    }

    int32_t check_open(char expected) const
    {
        FT_ASSERT_EQ(0, closes);
        FT_ASSERT(handle != ft_nullptr);
        FT_ASSERT_EQ(0, std::fseek(handle, 0, SEEK_SET));
        FT_ASSERT_EQ(expected, std::fgetc(handle));
        FT_ASSERT_EQ(0, std::fseek(handle, 0, SEEK_SET));
        return (1);
    }
};

static int32_t read_character(gnl_stream &stream, char expected)
{
    char output = 0;
    FT_ASSERT_EQ(1, stream.read(&output, 1));
    FT_ASSERT_EQ(expected, output);
    return (1);
}

static int64_t count_calls(void *context, char *, ft_size_t) noexcept
{
    ++*static_cast<int32_t *>(context);
    return (0);
}

static int32_t empty_stream(gnl_stream &stream)
{
    FT_ASSERT(stream._file_handle == ft_nullptr);
    FT_ASSERT(stream._read_callback == ft_nullptr);
    FT_ASSERT(stream._user_data == ft_nullptr);
    FT_ASSERT_EQ(-1, stream._file_descriptor);
    FT_ASSERT_EQ(FT_FALSE, stream._close_on_reset);
    return (1);
}

thread_local gnl_stream *guard_target;

static void read_destroyed_target()
{
    char output = 0;
    (void)guard_target->read(&output, 1);
}
}

// GNL-FOWN-M01
FT_TEST(test_gnl_stream_file_borrowed_alias_to_fd)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_fd(first.descriptor));
    FT_ASSERT_EQ(1, read_character(stream, 'A'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, first.check_open('A'));
    return (1);
}

// GNL-FOWN-M02
FT_TEST(test_gnl_stream_file_same_pointer_upgrade)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_TRUE));
    FT_ASSERT_EQ(1, read_character(stream, 'A'));
    stream.reset();
    FT_ASSERT_EQ(1, first.check_closed());
    return (1);
}

// GNL-FOWN-M03
FT_TEST(test_gnl_stream_file_owned_to_owned)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    stream_file second;
    FT_ASSERT_EQ(1, second.prepare('B'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(second.handle, FT_TRUE));
    FT_ASSERT_EQ(1, first.check_closed());
    FT_ASSERT_EQ(1, read_character(stream, 'B'));
    stream.reset();
    FT_ASSERT_EQ(1, second.check_closed());
    FT_ASSERT_EQ(1, first.check_closed());
    return (1);
}

// GNL-FOWN-M04
FT_TEST(test_gnl_stream_file_owned_to_borrowed)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    stream_file second;
    FT_ASSERT_EQ(1, second.prepare('B'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(second.handle, FT_FALSE));
    FT_ASSERT_EQ(1, first.check_closed());
    FT_ASSERT_EQ(1, read_character(stream, 'B'));
    stream.reset();
    FT_ASSERT_EQ(1, second.check_open('B'));
    FT_ASSERT_EQ(1, first.check_closed());
    return (1);
}

// GNL-FOWN-M05
FT_TEST(test_gnl_stream_file_borrowed_to_owned)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    stream_file second;
    FT_ASSERT_EQ(1, second.prepare('B'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(second.handle, FT_TRUE));
    FT_ASSERT_EQ(1, first.check_open('A'));
    FT_ASSERT_EQ(1, read_character(stream, 'B'));
    stream.reset();
    FT_ASSERT_EQ(1, second.check_closed());
    FT_ASSERT_EQ(1, first.check_open('A'));
    return (1);
}

// GNL-FOWN-M06
FT_TEST(test_gnl_stream_file_borrowed_to_borrowed)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    stream_file second;
    FT_ASSERT_EQ(1, second.prepare('B'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(second.handle, FT_FALSE));
    FT_ASSERT_EQ(1, first.check_open('A'));
    FT_ASSERT_EQ(1, read_character(stream, 'B'));
    stream.reset();
    FT_ASSERT_EQ(1, second.check_open('B'));
    FT_ASSERT_EQ(1, first.check_open('A'));
    return (1);
}

// GNL-FOWN-M07
FT_TEST(test_gnl_stream_file_destroy_owned)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, first.check_closed());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    FT_ASSERT_EQ(1, empty_stream(stream));
    return (1);
}

// FND-09r1
FT_TEST(test_gnl_stream_file_destructor_owned)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    {
        gnl_stream stream;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_TRUE));
    }
    FT_ASSERT_EQ(1, first.check_closed());
    return (1);
}

// GNL-FOWN-M08
FT_TEST(test_gnl_stream_file_destroy_borrowed)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, first.check_open('A'));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    FT_ASSERT_EQ(1, empty_stream(stream));
    return (1);
}

// FND-09r2
FT_TEST(test_gnl_stream_file_destructor_borrowed)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    {
        gnl_stream stream;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_FALSE));
    }
    FT_ASSERT_EQ(1, first.check_open('A'));
    return (1);
}

// GNL-FOWN-M09
FT_TEST(test_gnl_stream_file_owned_null_replacement)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream.init_from_file(ft_nullptr, FT_FALSE));
    FT_ASSERT(stream._file_handle == first.handle);
    FT_ASSERT_EQ(FT_TRUE, stream._close_on_reset);
    FT_ASSERT_EQ(1, read_character(stream, 'A'));
    stream.reset();
    FT_ASSERT_EQ(1, first.check_closed());
    return (1);
}

// GNL-FOWN-M10
FT_TEST(test_gnl_stream_file_owned_replacement_lock_failure)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    stream_file second;
    FT_ASSERT_EQ(1, second.prepare('B'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    const auto saved = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = stream.init_from_file(second.handle, FT_TRUE);
    pt_recursive_mutex_lock_override_error_code.store(saved);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(stream._file_handle == first.handle);
    FT_ASSERT_EQ(FT_TRUE, stream._close_on_reset);
    FT_ASSERT_EQ(1, read_character(stream, 'A'));
    stream.reset();
    FT_ASSERT_EQ(1, first.check_closed());
    FT_ASSERT_EQ(1, second.check_open('B'));
    return (1);
}

// GNL-FOWN-M11
FT_TEST(test_gnl_stream_file_owned_reset_lock_failure)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    const auto saved = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    stream.reset();
    pt_recursive_mutex_lock_override_error_code.store(saved);
    FT_ASSERT(stream._file_handle == first.handle);
    FT_ASSERT_EQ(FT_TRUE, stream._close_on_reset);
    FT_ASSERT_EQ(1, read_character(stream, 'A'));
    stream.reset();
    FT_ASSERT_EQ(1, first.check_closed());
    return (1);
}

// FND-09m2a
FT_TEST(test_gnl_stream_file_replace_borrowed_with_descriptor)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    stream_file second;
    FT_ASSERT_EQ(1, second.prepare('B'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_fd(second.descriptor));
    FT_ASSERT_EQ(1, read_character(stream, 'B'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, first.check_open('A'));
    FT_ASSERT_EQ(1, second.check_open('B'));
    return (1);
}

// FND-09m2b
FT_TEST(test_gnl_stream_file_reset_borrowed)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_FALSE));
    stream.reset();
    FT_ASSERT_EQ(1, empty_stream(stream));
    FT_ASSERT_EQ(1, first.check_open('A'));
    return (1);
}

// FND-09m3a
FT_TEST(test_gnl_stream_file_replace_callback_with_fd)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    int32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(count_calls, &calls));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_fd(first.descriptor));
    FT_ASSERT_EQ(1, read_character(stream, 'A'));
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, first.check_open('A'));
    return (1);
}

// FND-09m3b
FT_TEST(test_gnl_stream_file_replace_callback_with_file)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    int32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(count_calls, &calls));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_FALSE));
    FT_ASSERT_EQ(1, read_character(stream, 'A'));
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, first.check_open('A'));
    return (1);
}

// FND-09n1
FT_TEST(test_gnl_stream_file_reset_descriptor)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_fd(first.descriptor));
    stream.reset();
    char output = 0;
    FT_ASSERT_EQ(-1, stream.read(&output, 1));
    FT_ASSERT_EQ(1, empty_stream(stream));
    FT_ASSERT_EQ(1, first.check_open('A'));
    return (1);
}

// FND-09k1
FT_TEST(test_gnl_stream_file_move_fd)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    stream_file second;
    FT_ASSERT_EQ(1, second.prepare('B'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_fd(first.descriptor));
    gnl_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(stream));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream._initialised_state);
    FT_ASSERT_EQ(1, empty_stream(stream));
    FT_ASSERT_EQ(1, read_character(target, 'A'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(second.handle, FT_FALSE));
    FT_ASSERT_EQ(1, read_character(stream, 'B'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(1, first.check_open('A'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, second.check_open('B'));
    return (1);
}

// FND-09k2
FT_TEST(test_gnl_stream_file_move_owned)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    stream_file second;
    FT_ASSERT_EQ(1, second.prepare('B'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_TRUE));
    gnl_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(stream));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream._initialised_state);
    FT_ASSERT_EQ(1, empty_stream(stream));
    FT_ASSERT_EQ(1, read_character(target, 'A'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(second.handle, FT_FALSE));
    FT_ASSERT_EQ(1, read_character(stream, 'B'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(1, first.check_closed());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, second.check_open('B'));
    return (1);
}

// FND-09k3
FT_TEST(test_gnl_stream_file_move_borrowed)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    stream_file second;
    FT_ASSERT_EQ(1, second.prepare('B'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_FALSE));
    gnl_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(stream));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream._initialised_state);
    FT_ASSERT_EQ(1, empty_stream(stream));
    FT_ASSERT_EQ(1, read_character(target, 'A'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(second.handle, FT_FALSE));
    FT_ASSERT_EQ(1, read_character(stream, 'B'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(1, first.check_open('A'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, second.check_open('B'));
    return (1);
}

// FND-09k5
FT_TEST(test_gnl_stream_file_move_replaces_target)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    stream_file second;
    FT_ASSERT_EQ(1, second.prepare('B'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_TRUE));
    gnl_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.init_from_file(second.handle, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(stream));
    FT_ASSERT_EQ(1, second.check_closed());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream._initialised_state);
    FT_ASSERT_EQ(1, empty_stream(stream));
    FT_ASSERT_EQ(1, read_character(target, 'A'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(1, first.check_closed());
    return (1);
}

// FND-09l1
FT_TEST(test_gnl_stream_file_self_move)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.move(stream));
    FT_ASSERT(stream._file_handle == first.handle);
    FT_ASSERT_EQ(FT_TRUE, stream._close_on_reset);
    FT_ASSERT_EQ(1, read_character(stream, 'A'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, first.check_closed());
    return (1);
}

// GNL-STREAM-MOVE-DST-INIT-01
FT_TEST(test_gnl_stream_file_destroyed_source_releases_target)
{
    stream_file second;
    FT_ASSERT_EQ(1, second.prepare('B'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    gnl_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.init_from_file(second.handle, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(stream));
    FT_ASSERT_EQ(1, second.check_closed());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(1, empty_stream(target));
    guard_target = &target;
    const auto aborted = test_expect_sigabrt_signal(read_destroyed_target);
    guard_target = ft_nullptr;
    FT_ASSERT_EQ(1, aborted);
    return (1);
}

// GNL-FOWN-P01
FT_TEST(test_gnl_stream_file_destroy_close_failure)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_TRUE));
    first.fail_close = FT_TRUE;
    const auto status = stream.destroy();
    FT_ASSERT_EQ(1, first.check_closed());
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    FT_ASSERT_EQ(1, empty_stream(stream));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, first.closes);
    return (1);
}

// FND-09l5
FT_TEST(test_gnl_stream_file_move_target_close_failure)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    stream_file second;
    FT_ASSERT_EQ(1, second.prepare('B'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_TRUE));
    gnl_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.init_from_file(second.handle, FT_TRUE));
    second.fail_close = FT_TRUE;
    const auto result = target.move(stream);
    second.fail_close = FT_FALSE;
    FT_ASSERT_EQ(1, second.check_closed());
    FT_ASSERT_EQ(static_cast<uint32_t>(FT_ERR_IO), result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(1, empty_stream(target));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream._initialised_state);
    FT_ASSERT(stream._file_handle == first.handle);
    FT_ASSERT_EQ(FT_TRUE, stream._close_on_reset);
    FT_ASSERT_EQ(1, read_character(stream, 'A'));
    stream.reset();
    FT_ASSERT_EQ(1, first.check_closed());
    return (1);
}

// GNR-09
FT_TEST(test_gnl_stream_file_descriptor_eof)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_fd(first.descriptor));
    FT_ASSERT_EQ(1, read_character(stream, 'A'));
    char output = 'z';
    FT_ASSERT_EQ(0, stream.read(&output, 1));
    FT_ASSERT_EQ('z', output);
    FT_ASSERT_EQ(0, std::ferror(first.handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, first.check_open('A'));
    return (1);
}

// GNR-10
FT_TEST(test_gnl_stream_file_borrowed_eof)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_FALSE));
    FT_ASSERT_EQ(1, read_character(stream, 'A'));
    char output = 'z';
    FT_ASSERT_EQ(0, stream.read(&output, 1));
    FT_ASSERT_EQ('z', output);
    FT_ASSERT_EQ(0, std::ferror(first.handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, first.check_open('A'));
    return (1);
}

namespace
{
thread_local FILE *failed_file;
thread_local int32_t error_checks;
static std::size_t reject_read(void *, std::size_t, std::size_t, FILE *file) noexcept
{
    failed_file = file;
    return (0);
}

static int32_t report_read_error(FILE *file) noexcept
{
    if (failed_file == file)
        ++error_checks;
    return (1);
}
}

// GNR-11
FT_TEST(test_gnl_stream_file_borrowed_read_error)
{
    stream_file first;
    FT_ASSERT_EQ(1, first.prepare('A'));
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(first.handle, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    failed_file = ft_nullptr;
    error_checks = 0;
    const auto saved_read = g_gnl_stream_read;
    const auto saved_error = g_gnl_stream_error;
    g_gnl_stream_read = reject_read;
    g_gnl_stream_error = report_read_error;
    char output = 'z';
    const auto result = stream.read(&output, 1);
    g_gnl_stream_error = saved_error;
    g_gnl_stream_read = saved_read;
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT_EQ('z', output);
    FT_ASSERT(failed_file == first.handle);
    failed_file = ft_nullptr;
    FT_ASSERT_EQ(1, error_checks);
    FT_ASSERT_EQ(FT_FALSE, stream._mutex->lockState());
    FT_ASSERT_EQ(1, read_character(stream, 'A'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(1, first.check_open('A'));
    return (1);
}
