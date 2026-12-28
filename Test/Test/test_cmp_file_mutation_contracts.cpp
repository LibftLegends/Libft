#include "../test_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Compatebility/compatebility_file_ops_test_hooks.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <fcntl.h>
#include "test_filesystem_requests.hpp"

namespace
{
struct mutation_probe : filesystem_fixture
{
    inline static thread_local mutation_probe *active = ft_nullptr;
    cmp_file_native_calls saved = g_cmp_file_native;
    int32_t moves = 0;
    int32_t copies = 0;
    int32_t deletes = 0;
    int32_t rollbacks = 0;
    int32_t queries = 0;
    int32_t flushes = 0;
    int32_t descriptor = -1;
    ft_bool valid = FT_TRUE;
    ft_bool copy_success = FT_FALSE;
#if defined(_WIN32)
    int32_t delays = 0;
    ULONGLONG elapsed = 0U;
    DWORD native_duration = 0U;
    DWORD oversleep = 0U;
    DWORD last_delay = 0U;
    DWORD target_attributes = INVALID_FILE_ATTRIBUTES;
    int32_t succeed_on = 0;
    int32_t directories = 0;
    DWORD failure = ERROR_NOT_SAME_DEVICE;
    DWORD expected_flags = MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH;
    HANDLE handle = INVALID_HANDLE_VALUE;
    const char *from = ft_nullptr;
    const char *to = ft_nullptr;

    static DWORD WINAPI attributes(const char *path)
    {
        ++active->queries;
        if (active->target_attributes != INVALID_FILE_ATTRIBUTES)
            return (active->target_attributes);
        return (GetFileAttributesA(path));
    }

    static BOOL WINAPI create_directory(const char *, LPSECURITY_ATTRIBUTES)
    {
        ++active->directories;
        return (FALSE);
    }

    static BOOL WINAPI move(const char *source, const char *target, DWORD flags)
    {
        mutation_probe &p = *active;
        if (++p.moves == 1)
        {
            p.from = source;
            p.to = target;
        }
        p.valid = p.valid && source == p.from && target == p.to
            && flags == p.expected_flags;
        p.elapsed += p.native_duration;
        if (p.moves == p.succeed_on)
        {
            if (p.failure == ERROR_SHARING_VIOLATION)
                return (MoveFileExA(source, target, flags));
            return (TRUE);
        }
        SetLastError(p.failure);
        return (FALSE);
    }

    static ULONGLONG WINAPI ticks()
    {
        return (active->elapsed);
    }

    static VOID WINAPI delay(DWORD duration)
    {
        mutation_probe &p = *active;
        ++p.delays;
        DWORD expected = 128U;
        if (p.delays <= 7)
            expected = 1U << (p.delays - 1);
        p.valid = p.valid && p.moves == p.delays && duration > 0U
            && (duration == expected || (duration < expected && p.elapsed + duration == 10000U));
        p.last_delay = duration;
        p.elapsed += duration + p.oversleep;
        return ;
    }

    static BOOL WINAPI copy(const char *source, const char *target, BOOL exclusive)
    {
        ++active->copies;
        if (active->copy_success)
            return (CopyFileA(source, target, exclusive));
        SetLastError(ERROR_DISK_FULL);
        return (FALSE);
    }

    static BOOL WINAPI erase(const char *path)
    {
        mutation_probe &p = *active;
        if (std::filesystem::path(path) == p.peer)
        {
            ++p.rollbacks;
            return (DeleteFileA(path));
        }
        ++p.deletes;
        p.valid = p.valid && std::filesystem::path(path) == p.leaf;
        SetLastError(ERROR_ACCESS_DENIED);
        return (FALSE);
    }

    static BOOL WINAPI flush(HANDLE file)
    {
        ++active->flushes;
        DWORD flags = 0;
        active->valid = active->valid && GetHandleInformation(file, &flags);
        if (active->handle != INVALID_HANDLE_VALUE)
            active->valid = active->valid && active->handle == file;
        SetLastError(ERROR_DISK_FULL);
        return (FALSE);
    }

    static void release(void *pointer, void *data)
    {
        path_requests::active->memory.hooks.deallocate(pointer, data);
        SetLastError(ERROR_INVALID_PARAMETER);
        return ;
    }

    static ft_bool observe_free(path_requests &trace)
    {
        if (!trace.begin())
            return (FT_FALSE);
        cma_backend_hooks hooks = trace.memory.hooks;
        hooks.allocate = path_requests::allocate;
        hooks.reallocate = path_requests::resize;
        hooks.deallocate = release;
        return (cma_set_backend(&hooks) == FT_ERR_SUCCESS);
    }
#else
    ft_bool fail_query = FT_FALSE;
    ft_bool throw_copy = FT_FALSE;
    ft_bool fail_close = FT_FALSE;
    int32_t synced = -1;
    int32_t closes = 0;

    static int move(const char *source, const char *target) noexcept
    {
        ++active->moves;
        active->valid = active->valid && !std::strcmp(source, active->leaf)
            && !std::strcmp(target, active->peer);
        errno = EXDEV;
        return (-1);
    }

    static bool directory(const std::filesystem::path &path, std::error_code &error)
    {
        ++active->queries;
        if (active->fail_query)
        {
            error = std::make_error_code(std::errc::permission_denied);
            return (false);
        }
        return (std::filesystem::is_directory(path, error));
    }

    static bool copy(const std::filesystem::path &source, const std::filesystem::path &target,
        std::filesystem::copy_options options, std::error_code &error)
    {
        ++active->copies;
        if (active->throw_copy)
            throw std::bad_alloc();
        if (active->copy_success)
            return (std::filesystem::copy_file(source, target, options, error));
        error = std::make_error_code(std::errc::no_space_on_device);
        return (false);
    }

    static int erase(const char *path) noexcept
    {
        ++active->deletes;
        active->valid = active->valid && !std::strcmp(path, active->leaf);
        errno = EACCES;
        return (-1);
    }

    static bool rollback(const std::filesystem::path &path, std::error_code &error)
    {
        ++active->rollbacks;
        active->valid = active->valid && path == active->peer;
        return (std::filesystem::remove(path, error));
    }

    static int flush(int fd)
    {
        mutation_probe &p = *active;
        ++p.flushes;
        p.synced = fd;
        struct stat info{};
        if (fstat(fd, &info) != 0)
            p.valid = FT_FALSE;
        if (p.descriptor >= 0)
            p.valid = p.valid && p.descriptor == fd && S_ISREG(info.st_mode);
        else
            p.valid = p.valid && S_ISDIR(info.st_mode);
        if (p.fail_close)
            return (0);
        errno = ENOSPC;
        return (-1);
    }

    static int32_t close_directory(int32_t fd)
    {
        mutation_probe &p = *active;
        ++p.closes;
        const int32_t status = cmp_close(fd);
        p.valid = p.valid && fd == p.synced && status == FT_ERR_SUCCESS;
        errno = EBADF;
        if (p.fail_close)
            return (FT_ERR_INVALID_HANDLE);
        return (status);
    }
#endif

    mutation_probe()
    {
        active = this;
#if defined(_WIN32)
        g_cmp_file_native.call_GetFileAttributesA = attributes;
        g_cmp_file_native.call_MoveFileExA = move;
        g_cmp_file_native.call_CopyFileA = copy;
        g_cmp_file_native.call_DeleteFileA = erase;
        g_cmp_file_native.call_CreateDirectoryA = create_directory;
        g_cmp_file_native.call_GetTickCount64 = ticks;
        g_cmp_file_native.call_Sleep = delay;
        g_cmp_file_native.call_FlushFileBuffers = flush;
#else
        g_cmp_file_native.call_rename = move;
        g_cmp_file_native.is_directory = directory;
        g_cmp_file_native.copy_file = copy;
        g_cmp_file_native.call_unlink = erase;
        g_cmp_file_native.remove = rollback;
        g_cmp_file_native.call_fsync = flush;
        g_cmp_file_native.call_cmp_close = close_directory;
#endif
    }

    ~mutation_probe()
    {
        g_cmp_file_native = saved;
        active = ft_nullptr;
        if (descriptor >= 0)
            (void)cmp_close(descriptor);
    }
};
}

#if defined(_WIN32)

// CFM-01
FT_TEST(test_cmp_mutation_delete_translation)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    path_requests trace;
    FT_ASSERT(trace.begin(1U));
    int32_t detail = FT_ERR_INTERNAL;
    const int32_t result = cmp_file_delete(p.leaf, &detail);
    FT_ASSERT(trace.verify({std::strlen(p.leaf) + 1U}, 0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(0, p.moves + p.copies + p.queries + p.deletes + p.directories);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

// CFM-03
FT_TEST(test_cmp_mutation_move_translation)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    path_requests trace;
    FT_ASSERT(trace.begin(2U));
    int32_t detail = FT_ERR_INTERNAL;
    const int32_t result = cmp_file_move(p.leaf, p.peer, &detail);
    FT_ASSERT(trace.verify({std::strlen(p.leaf) + 1U, std::strlen(p.peer) + 1U}, 1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(0, p.moves + p.copies + p.queries + p.deletes + p.directories);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

// CFM-04
FT_TEST(test_cmp_mutation_copy_translation)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    path_requests trace;
    FT_ASSERT(trace.begin(2U));
    int32_t detail = FT_ERR_INTERNAL;
    const int32_t result = cmp_file_copy(p.leaf, p.peer, &detail);
    FT_ASSERT(trace.verify({std::strlen(p.leaf) + 1U, std::strlen(p.peer) + 1U}, 1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(0, p.moves + p.copies + p.queries + p.deletes + p.directories);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

// CFM-05
FT_TEST(test_cmp_mutation_mkdir_translation)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    path_requests trace;
    FT_ASSERT(trace.begin(1U));
    int32_t detail = FT_ERR_INTERNAL;
    const int32_t result = cmp_file_create_directory(p.leaf, 0700, &detail);
    FT_ASSERT(trace.verify({std::strlen(p.leaf) + 1U}, 0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(0, p.moves + p.copies + p.queries + p.deletes + p.directories);
    FT_ASSERT(!std::filesystem::exists(p.leaf));
    return (1);
}

// CFM-02
FT_TEST(test_cmp_mutation_delete_error)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    path_requests trace;
    FT_ASSERT(p.observe_free(trace));
    int32_t detail = FT_ERR_INTERNAL;
    const int32_t result = cmp_file_delete(p.leaf, &detail);
    FT_ASSERT(trace.verify({std::strlen(p.leaf) + 1U}, 0U));
    FT_ASSERT_EQ(1, p.queries);
    FT_ASSERT_EQ(1, p.deletes);
    FT_ASSERT(p.valid);
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

// CFM-06
FT_TEST(test_cmp_mutation_atomic_retry)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(p.peer, "dst", 3U));
    p.failure = ERROR_SHARING_VIOLATION;
    p.succeed_on = 2;
    path_requests trace;
    FT_ASSERT(trace.begin());
    const int32_t result = cmp_file_replace_atomic(p.leaf, p.peer);
    FT_ASSERT(trace.verify({std::strlen(p.leaf) + 1U, std::strlen(p.peer) + 1U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(2, p.moves);
    FT_ASSERT_EQ(1, p.delays);
    FT_ASSERT(p.valid && !p.copies && !p.deletes);
    FT_ASSERT(!std::filesystem::exists(p.leaf));
    ft_string dst;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dst.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(p.peer, dst));
    FT_ASSERT(dst == "old data with a longer tail");
    return (1);
}

// CFM-07
FT_TEST(test_cmp_mutation_atomic_exhaust)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(p.peer, "dst", 3U));
    p.failure = ERROR_LOCK_VIOLATION;
    path_requests trace;
    FT_ASSERT(trace.begin());
    const int32_t result = cmp_file_replace_atomic(p.leaf, p.peer);
    FT_ASSERT(trace.verify({std::strlen(p.leaf) + 1U, std::strlen(p.peer) + 1U}, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, result);
    FT_ASSERT_EQ(85, p.moves);
    FT_ASSERT_EQ(85, p.delays);
    FT_ASSERT_EQ(10000U, p.elapsed);
    FT_ASSERT_EQ(17U, p.last_delay);
    FT_ASSERT(p.valid && !p.copies && !p.deletes);
    FT_ASSERT(p.exact("old data with a longer tail"));
    ft_string dst;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dst.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(p.peer, dst));
    FT_ASSERT(dst == "dst");
    return (1);
}

// CFM-08
FT_TEST(test_cmp_mutation_atomic_terminal)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(p.peer, "dst", 3U));
    p.failure = ERROR_DISK_FULL;
    path_requests trace;
    FT_ASSERT(trace.begin());
    const int32_t result = cmp_file_replace_atomic(p.leaf, p.peer);
    FT_ASSERT(trace.verify({std::strlen(p.leaf) + 1U, std::strlen(p.peer) + 1U}, 0U));
    FT_ASSERT_EQ(FT_ERR_DISK_FULL, result);
    FT_ASSERT_EQ(1, p.moves);
    FT_ASSERT_EQ(0, p.delays);
    FT_ASSERT(p.valid && !p.copies && !p.deletes);
    FT_ASSERT(p.exact("old data with a longer tail"));
    ft_string dst;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dst.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(p.peer, dst));
    FT_ASSERT(dst == "dst");
    return (1);
}

FT_TEST(test_cmp_mutation_move_recovers_after_nine_seconds)
{
    mutation_probe p;
    int32_t detail = FT_ERR_INTERNAL;

    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.expected_flags |= MOVEFILE_COPY_ALLOWED;
    p.failure = ERROR_ACCESS_DENIED;
    p.succeed_on = 78;
    const int32_t result = cmp_file_move(p.leaf, p.peer, &detail);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(78, p.moves);
    FT_ASSERT_EQ(77, p.delays);
    FT_ASSERT_EQ(9087U, p.elapsed);
    FT_ASSERT_EQ(77, p.queries);
    FT_ASSERT(p.valid && !p.copies && !p.deletes);
    return (1);
}

FT_TEST(test_cmp_mutation_move_access_denied_expires)
{
    mutation_probe p;
    int32_t detail = FT_ERR_INTERNAL;

    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.expected_flags |= MOVEFILE_COPY_ALLOWED;
    p.failure = ERROR_ACCESS_DENIED;
    const int32_t result = cmp_file_move(p.leaf, p.peer, &detail);
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(85, p.moves);
    FT_ASSERT_EQ(85, p.delays);
    FT_ASSERT_EQ(10000U, p.elapsed);
    FT_ASSERT_EQ(85, p.queries);
    FT_ASSERT(p.valid && !p.copies && !p.deletes);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

FT_TEST(test_cmp_mutation_move_slow_call_at_deadline)
{
    mutation_probe p;
    int32_t detail = FT_ERR_INTERNAL;

    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.expected_flags |= MOVEFILE_COPY_ALLOWED;
    p.failure = ERROR_ACCESS_DENIED;
    p.native_duration = 10000U;
    const int32_t result = cmp_file_move(p.leaf, p.peer, &detail);
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(1, p.moves);
    FT_ASSERT_EQ(0, p.delays);
    FT_ASSERT_EQ(10000U, p.elapsed);
    FT_ASSERT_EQ(1, p.queries);
    FT_ASSERT(p.valid && !p.copies && !p.deletes);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

FT_TEST(test_cmp_mutation_move_slow_call_past_deadline)
{
    mutation_probe p;
    int32_t detail = FT_ERR_INTERNAL;

    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.expected_flags |= MOVEFILE_COPY_ALLOWED;
    p.failure = ERROR_ACCESS_DENIED;
    p.native_duration = 10001U;
    const int32_t result = cmp_file_move(p.leaf, p.peer, &detail);
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(1, p.moves);
    FT_ASSERT_EQ(0, p.delays);
    FT_ASSERT_EQ(10001U, p.elapsed);
    FT_ASSERT_EQ(1, p.queries);
    FT_ASSERT(p.valid && !p.copies && !p.deletes);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

FT_TEST(test_cmp_mutation_move_last_millisecond)
{
    mutation_probe p;
    int32_t detail = FT_ERR_INTERNAL;

    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.expected_flags |= MOVEFILE_COPY_ALLOWED;
    p.failure = ERROR_ACCESS_DENIED;
    p.native_duration = 9999U;
    const int32_t result = cmp_file_move(p.leaf, p.peer, &detail);
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(1, p.moves);
    FT_ASSERT_EQ(1, p.delays);
    FT_ASSERT_EQ(10000U, p.elapsed);
    FT_ASSERT_EQ(1, p.queries);
    FT_ASSERT(p.valid && !p.copies && !p.deletes);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

FT_TEST(test_cmp_mutation_move_scheduler_oversleep)
{
    mutation_probe p;
    int32_t detail = FT_ERR_INTERNAL;

    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.expected_flags |= MOVEFILE_COPY_ALLOWED;
    p.failure = ERROR_ACCESS_DENIED;
    p.oversleep = 10000U;
    const int32_t result = cmp_file_move(p.leaf, p.peer, &detail);
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(1, p.moves);
    FT_ASSERT_EQ(1, p.delays);
    FT_ASSERT_EQ(10001U, p.elapsed);
    FT_ASSERT_EQ(1, p.queries);
    FT_ASSERT(p.valid && !p.copies && !p.deletes);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

FT_TEST(test_cmp_mutation_move_in_flight_success)
{
    mutation_probe p;
    int32_t detail = FT_ERR_INTERNAL;

    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.expected_flags |= MOVEFILE_COPY_ALLOWED;
    p.failure = ERROR_ACCESS_DENIED;
    p.native_duration = 6000U;
    p.succeed_on = 2;
    const int32_t result = cmp_file_move(p.leaf, p.peer, &detail);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(2, p.moves);
    FT_ASSERT_EQ(1, p.delays);
    FT_ASSERT_EQ(12001U, p.elapsed);
    FT_ASSERT_EQ(1, p.queries);
    FT_ASSERT(p.valid && !p.copies && !p.deletes);
    return (1);
}

FT_TEST(test_cmp_mutation_move_directory_destination)
{
    mutation_probe p;
    int32_t detail = FT_ERR_INTERNAL;

    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.expected_flags |= MOVEFILE_COPY_ALLOWED;
    p.failure = ERROR_ACCESS_DENIED;
    p.target_attributes = FILE_ATTRIBUTE_DIRECTORY;
    const int32_t result = cmp_file_move(p.leaf, p.peer, &detail);
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(1, p.moves);
    FT_ASSERT_EQ(0, p.delays);
    FT_ASSERT_EQ(0U, p.elapsed);
    FT_ASSERT_EQ(1, p.queries);
    FT_ASSERT(p.valid && !p.copies && !p.deletes);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

FT_TEST(test_cmp_mutation_move_readonly_destination)
{
    mutation_probe p;
    int32_t detail = FT_ERR_INTERNAL;

    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.expected_flags |= MOVEFILE_COPY_ALLOWED;
    p.failure = ERROR_ACCESS_DENIED;
    p.target_attributes = FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_ARCHIVE;
    const int32_t result = cmp_file_move(p.leaf, p.peer, &detail);
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(1, p.moves);
    FT_ASSERT_EQ(0, p.delays);
    FT_ASSERT_EQ(0U, p.elapsed);
    FT_ASSERT_EQ(1, p.queries);
    FT_ASSERT(p.valid && !p.copies && !p.deletes);
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

// CFM-13
FT_TEST(test_cmp_mutation_fallback_copy_error)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.expected_flags |= MOVEFILE_COPY_ALLOWED;
    path_requests trace;
    FT_ASSERT(p.observe_free(trace));
    int32_t detail = FT_ERR_INTERNAL;
    const int32_t result = cmp_file_move(p.leaf, p.peer, &detail);
    const ft_size_t source = std::strlen(p.leaf) + 1U;
    const ft_size_t target = std::strlen(p.peer) + 1U;
    FT_ASSERT(trace.verify({source, target, source, target}, 0U));
    FT_ASSERT_EQ(FT_ERR_DISK_FULL, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT(p.valid && p.moves == 1 && p.copies == 1 && p.deletes == 0);
    FT_ASSERT(!std::filesystem::exists(p.peer));
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

// CFM-16
FT_TEST(test_cmp_mutation_untracked)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, cmp_file_sync(-1, &detail));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, detail);
    FT_ASSERT_EQ(0, p.flushes);
    return (1);
}

#endif

// CFM-09
FT_TEST(test_cmp_mutation_atomic_cross_device)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(p.peer, "dst", 3U));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, cmp_file_replace_atomic(p.leaf, p.peer));
    FT_ASSERT(p.valid && p.moves == 1 && p.copies == 0 && p.deletes == 0);
    FT_ASSERT(p.exact("old data with a longer tail"));
    ft_string dst;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dst.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(p.peer, dst));
    FT_ASSERT(dst == "dst");
    return (1);
}

// CFM-10
FT_TEST(test_cmp_mutation_remove_nonempty)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    FT_ASSERT_EQ(FT_ERR_IO, cmp_file_remove_directory(p.root));
    FT_ASSERT(std::filesystem::is_directory(p.root));
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

// CFM-14
FT_TEST(test_cmp_mutation_fallback_rollback)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    FT_ASSERT(!std::filesystem::exists(p.peer));
    p.copy_success = FT_TRUE;
    #if defined(_WIN32)
    p.expected_flags |= MOVEFILE_COPY_ALLOWED;
    #endif
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, cmp_file_move(p.leaf, p.peer, &detail));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, detail);
    FT_ASSERT(p.valid && p.moves == 1 && p.copies == 1);
    FT_ASSERT_EQ(1, p.deletes);
    FT_ASSERT_EQ(1, p.rollbacks);
    FT_ASSERT(!std::filesystem::exists(p.peer));
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

#if defined(_WIN32)

// CFM-17
FT_TEST(test_cmp_mutation_win_flush)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.descriptor = cmp_open(p.leaf, O_RDWR);
    FT_ASSERT(p.descriptor >= 0);
    p.handle = cmp_retrieve_handle(p.descriptor);
    FT_ASSERT(p.handle != INVALID_HANDLE_VALUE);
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_DISK_FULL, cmp_file_sync(p.descriptor, &detail));
    FT_ASSERT_EQ(FT_ERR_DISK_FULL, detail);
    FT_ASSERT(p.valid && p.flushes == 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all_to_descriptor(p.descriptor, "X", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_close(p.descriptor));
    p.descriptor = -1;
    FT_ASSERT(p.exact("Xld data with a longer tail"));
    return (1);
}

#else

// CFM-18
FT_TEST(test_cmp_mutation_posix_flush)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.descriptor = cmp_open(p.leaf, O_RDWR);
    FT_ASSERT(p.descriptor >= 0);
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_DISK_FULL, cmp_file_sync(p.descriptor, &detail));
    FT_ASSERT_EQ(FT_ERR_DISK_FULL, detail);
    FT_ASSERT(p.valid && p.flushes == 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all_to_descriptor(p.descriptor, "X", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_close(p.descriptor));
    p.descriptor = -1;
    FT_ASSERT(p.exact("Xld data with a longer tail"));
    return (1);
}

// CFM-11
FT_TEST(test_cmp_mutation_fallback_query)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(p.peer, "dst", 3U));
    p.fail_query = FT_TRUE;
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, cmp_file_move(p.leaf, p.peer, &detail));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, detail);
    FT_ASSERT(p.valid && p.moves == 1 && p.queries == 1);
    FT_ASSERT_EQ(0, p.copies);
    FT_ASSERT(!p.deletes && !p.rollbacks);
    FT_ASSERT(p.exact("old data with a longer tail"));
    ft_string dst;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dst.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(p.peer, dst));
    FT_ASSERT(dst == "dst");
    return (1);
}

// CFM-12
FT_TEST(test_cmp_mutation_fallback_copy)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(p.peer, "dst", 3U));
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_DISK_FULL, cmp_file_move(p.leaf, p.peer, &detail));
    FT_ASSERT_EQ(FT_ERR_DISK_FULL, detail);
    FT_ASSERT(p.valid && p.moves == 1 && p.queries == 1);
    FT_ASSERT_EQ(1, p.copies);
    FT_ASSERT(!p.deletes && !p.rollbacks);
    FT_ASSERT(p.exact("old data with a longer tail"));
    ft_string dst;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dst.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(p.peer, dst));
    FT_ASSERT(dst == "dst");
    return (1);
}

// CFM-15
FT_TEST(test_cmp_mutation_fallback_throw)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(p.peer, "dst", 3U));
    p.throw_copy = FT_TRUE;
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_file_move(p.leaf, p.peer, &detail));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, detail);
    FT_ASSERT(p.valid && p.moves == 1 && p.queries == 1);
    FT_ASSERT_EQ(1, p.copies);
    FT_ASSERT(!p.deletes && !p.rollbacks);
    FT_ASSERT(p.exact("old data with a longer tail"));
    ft_string dst;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dst.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(p.peer, dst));
    FT_ASSERT(dst == "dst");
    return (1);
}

// CFM-19
FT_TEST(test_cmp_mutation_directory_sync)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_DISK_FULL, cmp_file_sync_directory(p.root, &detail));
    FT_ASSERT_EQ(FT_ERR_DISK_FULL, detail);
    FT_ASSERT(p.valid && p.flushes == 1 && p.closes == 1);
    FT_ASSERT_EQ(-1, fcntl(p.synced, F_GETFD));
    FT_ASSERT_EQ(EBADF, errno);
    return (1);
}

// CFM-20
FT_TEST(test_cmp_mutation_directory_close)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    p.fail_close = FT_TRUE;
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, cmp_file_sync_directory(p.root, &detail));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, detail);
    FT_ASSERT(p.valid && p.flushes == 1 && p.closes == 1);
    FT_ASSERT_EQ(-1, fcntl(p.synced, F_GETFD));
    FT_ASSERT_EQ(EBADF, errno);
    return (1);
}
#endif

#if defined(_WIN32)

// CFM-EXTRA-01
FT_TEST(test_cmp_mutation_missing_lookup)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    int32_t found = 1;
    path_requests trace;
    FT_ASSERT(p.observe_free(trace));
    int32_t detail = FT_ERR_INTERNAL;
    const int32_t result = cmp_file_exists(p.leaf, &found, &detail);
    FT_ASSERT(trace.verify({std::strlen(p.leaf) + 1U}, 0U));
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT_EQ(0, found);
    FT_ASSERT_EQ(1, p.queries);
    return (1);
}

// CFM-EXTRA-02
FT_TEST(test_cmp_mutation_mkdir_existing)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(std::filesystem::create_directory(p.leaf));
    g_cmp_file_native.call_CreateDirectoryA = CreateDirectoryA;
    path_requests trace;
    FT_ASSERT(p.observe_free(trace));
    int32_t detail = FT_ERR_INTERNAL;
    const int32_t result = cmp_file_create_directory(p.leaf, 0700, &detail);
    FT_ASSERT(trace.verify({std::strlen(p.leaf) + 1U}, 0U));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, result);
    FT_ASSERT_EQ(result, detail);
    FT_ASSERT(std::filesystem::is_directory(p.leaf));
    return (1);
}

// FAR-19
FT_TEST(test_cmp_mutation_safe_flush_rollback)
{
    mutation_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    g_cmp_file_native.call_DeleteFileA = DeleteFileA;
    FT_ASSERT_EQ(FT_ERR_DISK_FULL, file_replace_safe(p.leaf, "new", 3U));
    FT_ASSERT(p.valid && p.flushes == 1 && p.moves == 0);
    FT_ASSERT(p.exact("old data with a longer tail"));
    std::filesystem::directory_iterator entry(p.root);
    FT_ASSERT(entry != std::filesystem::directory_iterator());
    FT_ASSERT(entry->path() == p.leaf);
    ++entry;
    FT_ASSERT(entry == std::filesystem::directory_iterator());
    return (1);
}
#endif
