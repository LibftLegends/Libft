#ifndef TEST_CMP_DIRECTORY_FIXTURE_HPP
#define TEST_CMP_DIRECTORY_FIXTURE_HPP
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/Compatebility/compatebility_directory_test_hooks.hpp"
#include <cerrno>

namespace
{
struct directory_probe : filesystem_fixture
{
    cmp_directory_native_calls saved = g_cmp_directory_native;
    inline static thread_local directory_probe *active = ft_nullptr;
    file_dir *stream = ft_nullptr;
    int32_t status = FT_ERR_INTERNAL;
    int32_t opens = 0;
    int32_t reads = 0;
    int32_t closes = 0;
    ft_bool released = FT_FALSE;
    ft_bool deny_open = FT_FALSE;
    ft_bool deny_read = FT_FALSE;
#if defined(_WIN32) || defined(_WIN64)
    HANDLE handle = INVALID_HANDLE_VALUE;
    DWORD failure = ERROR_ACCESS_DENIED;
    char pattern[128] = {};

    static HANDLE WINAPI first(LPCSTR path, LPWIN32_FIND_DATAA data)
    {
        directory_probe &p = *active;
        ++p.opens;
        std::snprintf(p.pattern, sizeof(p.pattern), "%s", path);
        if (p.deny_open)
        {
            SetLastError(p.failure);
            return (INVALID_HANDLE_VALUE);
        }
        p.handle = FindFirstFileA(path, data);
        if (p.handle != INVALID_HANDLE_VALUE)
            std::strcpy(data->cFileName, "first.bin");
        return (p.handle);
    }

    static BOOL WINAPI next(HANDLE, LPWIN32_FIND_DATAA)
    {
        ++active->reads;
        SetLastError(active->failure);
        return (FALSE);
    }

    static BOOL WINAPI finish(HANDLE handle)
    {
        ++active->closes;
        const BOOL result = FindClose(handle);
        active->released = handle == active->handle && result != FALSE;
        return (result);
    }
#elif defined(__linux__)
    int32_t handle = -1;

    static int32_t first(const char *path, int32_t flags, mode_t mode)
    {
        ++active->opens;
        if (active->deny_open)
        {
            errno = EACCES;
            return (-1);
        }
        active->handle = cmp_open(path, flags, mode);
        return (active->handle);
    }

    static int64_t next(int32_t descriptor, void *target, ft_size_t size)
    {
        ++active->reads;
        struct dirent64 entries[2] = {};
        if (active->deny_read || descriptor != active->handle || size < sizeof(entries))
        {
            errno = EIO;
            return (-1);
        }
        if (active->sent)
            return (0);
        active->sent = FT_TRUE;
        entries[0].d_ino = 1U;
        entries[0].d_reclen = sizeof(entries[0]);
        entries[0].d_type = DT_REG;
        std::strcpy(entries[0].d_name, "first.bin");
        entries[1] = entries[0];
        entries[1].d_ino = 2U;
        std::strcpy(entries[1].d_name, "second.bin");
        std::memcpy(target, entries, sizeof(entries));
        return (sizeof(entries));
    }

    ft_bool sent = FT_FALSE;
    static int32_t finish(int32_t descriptor)
    {
        ++active->closes;
        const int32_t result = cmp_close(descriptor);
        active->released = descriptor == active->handle && result == 0;
        return (result);
    }
#else
    DIR *handle = ft_nullptr;
    struct dirent entry = {};

    static DIR *first(const char *path)
    {
        ++active->opens;
        if (active->deny_open)
        {
            errno = EACCES;
            return (ft_nullptr);
        }
        active->handle = opendir(path);
        return (active->handle);
    }

    static struct dirent *next(DIR *)
    {
        ++active->reads;
        if (active->deny_read)
        {
            errno = EIO;
            return (ft_nullptr);
        }
        std::strcpy(active->entry.d_name, "first.bin");
        return (&active->entry);
    }

    static int32_t finish(DIR *handle)
    {
        ++active->closes;
        const ft_bool matches = handle == active->handle;
        const int32_t result = closedir(handle);
        active->released = matches && result == 0;
        return (result);
    }
#endif

    directory_probe()
    {
        active = this;
#if defined(_WIN32) || defined(_WIN64)
        g_cmp_directory_native.call_FindFirstFileA = first;
        g_cmp_directory_native.call_FindNextFileA = next;
        g_cmp_directory_native.call_FindClose = finish;
#elif defined(__linux__)
        g_cmp_directory_native.call_cmp_open = first;
        g_cmp_directory_native.refill = next;
        g_cmp_directory_native.call_cmp_close = finish;
#else
        g_cmp_directory_native.call_opendir = first;
        g_cmp_directory_native.call_readdir = next;
        g_cmp_directory_native.call_closedir = finish;
#endif
    }

    ~directory_probe()
    {
        if (stream)
            cmp_dir_close(stream, &status);
        g_cmp_directory_native = saved;
        active = ft_nullptr;
    }

    ft_bool start()
    {
        if (!create())
            return (FT_FALSE);
        stream = cmp_dir_open(root, &status);
        return (stream && status == FT_ERR_SUCCESS && opens == 1);
    }

    ft_bool read_name(const char *expected)
    {
        status = FT_ERR_INTERNAL;
        file_dirent *current = cmp_dir_read(stream, &status);
        return (current && status == FT_ERR_SUCCESS && std::strcmp(current->d_name, expected) == 0);
    }
};
}
#endif
