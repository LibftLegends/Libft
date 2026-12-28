#include "file_internal.hpp"
#include "../../Memory/CMA/CMA.hpp"
#include "../../System/Compatebility/compatebility_internal.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/Errno/errno.hpp"
#include <cstdio>
#ifdef LIBFT_TEST_BUILD
# include "file_stdio_test_hooks.hpp"
#endif
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

#ifdef LIBFT_TEST_BUILD
thread_local ft_size_t (*file_read_all_read_for_test)(char *, ft_size_t, FILE *) = ft_nullptr;
thread_local int32_t (*file_read_all_close_for_test)(FILE *) = ft_nullptr;
#endif

void file_observability_emit(const char *operation, const char *path,
    ft_observability_trace_phase phase, int32_t error_code,
    ft_size_t bytes_read, ft_size_t bytes_written)
{
    ft_observability_trace_event event;
    ft_bool success;

    event.module = FT_OBSERVABILITY_MODULE_FILE;
    event.phase = phase;
    event.operation = operation;
    event.resource = path;
    event.error_code = error_code;
    event.bytes_read = bytes_read;
    event.bytes_written = bytes_written;
    (void)observability_trace_emit(&event);
    if (phase == FT_OBSERVABILITY_TRACE_FINISH)
    {
        success = FT_FALSE;
        if (error_code == FT_ERR_SUCCESS)
            success = FT_TRUE;
        (void)observability_record_operation(FT_OBSERVABILITY_MODULE_FILE,
            success, bytes_read, bytes_written);
    }
    return ;
}

static int32_t file_write_buffer(FILE *file_stream, const char *data,
    ft_size_t size)
{
    ft_size_t written_total;
    size_t written_now;

    if (file_stream == ft_nullptr || (data == ft_nullptr && size > 0))
        return (FT_ERR_INVALID_POINTER);
    auto write_bytes = std::fwrite;
#ifdef LIBFT_TEST_BUILD
    write_bytes = g_file_stdio.write;
#endif
    written_total = 0;
    while (written_total < size)
    {
        written_now = write_bytes(data + written_total, 1,
                size - written_total, file_stream);
        if (written_now == 0)
            return (FT_ERR_IO);
        written_total = written_total + written_now;
    }
    return (FT_ERR_SUCCESS);
}

int32_t file_read_all(const char *path, ft_string &output)
{
    FILE *file_stream;
    int64_t file_size_long;
    ft_size_t file_size;
    char *content_pointer;
    size_t read_count;
    int32_t error_code;

    if (path == ft_nullptr)
    {
        file_observability_emit("read_all", path, FT_OBSERVABILITY_TRACE_FINISH,
            FT_ERR_INVALID_ARGUMENT, 0, 0);
        return (FT_ERR_INVALID_ARGUMENT);
    }
    file_observability_emit("read_all", path, FT_OBSERVABILITY_TRACE_START,
        FT_ERR_SUCCESS, 0, 0);
    file_stream = ft_fopen(path, "rb");
    if (file_stream == ft_nullptr)
    {
        file_observability_emit("read_all", path, FT_OBSERVABILITY_TRACE_FINISH,
            FT_ERR_FILE_OPEN_FAILED, 0, 0);
        return (FT_ERR_FILE_OPEN_FAILED);
    }
    error_code = FT_ERR_SUCCESS;
    file_size_long = 0;
    file_size = 0;
    content_pointer = ft_nullptr;
    auto seek_stream = std::fseek;
    auto tell_stream = std::ftell;
#ifdef LIBFT_TEST_BUILD
    seek_stream = g_file_stdio.seek;
    tell_stream = g_file_stdio.tell;
#endif
    if (seek_stream(file_stream, 0, SEEK_END) != 0)
        error_code = FT_ERR_IO;
    if (error_code == FT_ERR_SUCCESS)
    {
        file_size_long = tell_stream(file_stream);
        if (file_size_long < 0)
            error_code = FT_ERR_IO;
    }
    if (error_code == FT_ERR_SUCCESS && seek_stream(file_stream, 0, SEEK_SET) != 0)
        error_code = FT_ERR_IO;
    if (error_code == FT_ERR_SUCCESS)
    {
        file_size = static_cast<ft_size_t>(file_size_long);
        content_pointer = static_cast<char *>(cma_malloc(file_size + 1));
        if (content_pointer == ft_nullptr)
            error_code = FT_ERR_NO_MEMORY;
    }
    if (error_code == FT_ERR_SUCCESS)
    {
#ifdef LIBFT_TEST_BUILD
        if (file_read_all_read_for_test != ft_nullptr)
            read_count = file_read_all_read_for_test(content_pointer, file_size, file_stream);
        else
#endif
            read_count = std::fread(content_pointer, 1, file_size, file_stream);
        if (read_count != file_size)
            error_code = FT_ERR_IO;
        else
            content_pointer[file_size] = '\0';
    }
    int32_t close_status;
#ifdef LIBFT_TEST_BUILD
    if (file_read_all_close_for_test != ft_nullptr)
        close_status = file_read_all_close_for_test(file_stream);
    else
#endif
        close_status = ft_fclose(file_stream);
    if (close_status != FT_ERR_SUCCESS && error_code == FT_ERR_SUCCESS)
        error_code = FT_ERR_IO;
    if (error_code == FT_ERR_SUCCESS)
    {
        char *previous_buffer;

        error_code = ft_string_take_owned_buffer(output, content_pointer, file_size, &previous_buffer);
        if (error_code == FT_ERR_SUCCESS)
            content_pointer = previous_buffer;
    }
    if (error_code != FT_ERR_SUCCESS)
        file_size = 0;
    file_observability_emit("read_all", path, FT_OBSERVABILITY_TRACE_FINISH,
        error_code, file_size, 0);
    // The trace resource may point into the output's previous contents.
    cma_free(content_pointer);
    return (error_code);
}

int32_t file_write_all(const char *path, const char *data, ft_size_t size)
{
    FILE *file_stream;
    int32_t error_code;
    int32_t close_error;
    ft_size_t bytes_written;

    if (path == ft_nullptr || (data == ft_nullptr && size > 0))
    {
        file_observability_emit("write_all", path, FT_OBSERVABILITY_TRACE_FINISH,
            FT_ERR_INVALID_POINTER, 0, 0);
        return (FT_ERR_INVALID_POINTER);
    }
    file_observability_emit("write_all", path, FT_OBSERVABILITY_TRACE_START,
        FT_ERR_SUCCESS, 0, 0);
    file_stream = ft_fopen(path, "wb");
    if (file_stream == ft_nullptr)
    {
        file_observability_emit("write_all", path, FT_OBSERVABILITY_TRACE_FINISH,
            FT_ERR_FILE_OPEN_FAILED, 0, 0);
        return (FT_ERR_FILE_OPEN_FAILED);
    }
    error_code = file_write_buffer(file_stream, data, size);
    close_error = ft_fclose(file_stream);
    if (error_code == FT_ERR_SUCCESS)
        error_code = close_error;
    bytes_written = 0;
    if (error_code == FT_ERR_SUCCESS)
        bytes_written = size;
    file_observability_emit("write_all", path, FT_OBSERVABILITY_TRACE_FINISH,
        error_code, 0, bytes_written);
    return (error_code);
}

int32_t file_write_all_to_descriptor(int32_t file_descriptor,
    const char *data, ft_size_t size)
{
    ft_size_t total_written;
    int64_t bytes_written;
    int32_t error_code;

    if (file_descriptor < 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (data == ft_nullptr && size > 0)
        return (FT_ERR_INVALID_POINTER);
    total_written = 0;
    while (total_written < size)
    {
        bytes_written = 0;
#ifdef LIBFT_TEST_BUILD
        if (file_replace_test_hooks::write)
            error_code = file_replace_test_hooks::write(file_descriptor, data + total_written,
                size - total_written, &bytes_written);
        else
#endif
            error_code = cmp_write(file_descriptor, data + total_written,
                size - total_written, &bytes_written);
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
        if (bytes_written <= 0)
            return (FT_ERR_IO);
        total_written += static_cast<ft_size_t>(bytes_written);
    }
    return (FT_ERR_SUCCESS);
}

int32_t file_write_all_atomic(const char *path, const char *data, ft_size_t size)
{
    if (path == ft_nullptr || (data == ft_nullptr && size > 0))
    {
        file_observability_emit("write_all_atomic", path,
            FT_OBSERVABILITY_TRACE_FINISH, FT_ERR_INVALID_POINTER, 0, 0);
        return (FT_ERR_INVALID_POINTER);
    }
    file_observability_emit("write_all_atomic", path,
        FT_OBSERVABILITY_TRACE_START, FT_ERR_SUCCESS, 0, 0);
    const int32_t error_code = file_replace_contents(path, data, size, FT_FALSE);
    ft_size_t bytes_written = 0;
    if (error_code == FT_ERR_SUCCESS)
        bytes_written = size;
    file_observability_emit("write_all_atomic", path,
        FT_OBSERVABILITY_TRACE_FINISH, error_code, 0, bytes_written);
    return (error_code);
}

int32_t file_write_all_atomic_stream(const char *path, ft_size_t size,
    file_replace_write_callback write_contents, void *context)
{
    if (path == ft_nullptr || write_contents == ft_nullptr)
    {
        file_observability_emit("write_all_atomic", path,
            FT_OBSERVABILITY_TRACE_FINISH, FT_ERR_INVALID_POINTER, 0, 0);
        return (FT_ERR_INVALID_POINTER);
    }
    file_observability_emit("write_all_atomic", path,
        FT_OBSERVABILITY_TRACE_START, FT_ERR_SUCCESS, 0, 0);
    const int32_t error_code = file_replace_stream(path, FT_FALSE, write_contents, context);
    ft_size_t bytes_written = 0U;
    if (error_code == FT_ERR_SUCCESS)
        bytes_written = size;
    file_observability_emit("write_all_atomic", path,
        FT_OBSERVABILITY_TRACE_FINISH, error_code, 0, bytes_written);
    return (error_code);
}
