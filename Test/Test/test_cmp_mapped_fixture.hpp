#ifndef TEST_CMP_MAPPED_FIXTURE_HPP
#define TEST_CMP_MAPPED_FIXTURE_HPP
#include "../test_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/Compatebility/compatebility_mapped_test_hooks.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <fcntl.h>
#include <limits>
#if defined(_WIN32) || defined(_WIN64)
# include <io.h>
#endif

namespace
{
constexpr char MAPPED_BYTES[] = {'A', '\0', 'b', '\0', 'x'};

struct mapped_probe : filesystem_fixture
{
    inline static thread_local mapped_probe *active = ft_nullptr;
    cmp_mapped_native_calls saved = g_cmp_mapped_native;
    int32_t descriptor = -1;
    char events[48] = {};
    ft_size_t used = 0;
    char fail = 0;
    ft_bool valid = FT_TRUE;
    void *view = ft_nullptr;
    ft_size_t length = 0;
    int32_t result = FT_ERR_SUCCESS;
    ft_bool raise = FT_FALSE;
    int32_t callbacks = 0;
    ft_bool transferred = FT_FALSE;

    // o open, s size, k seek, t truncate, m mapping, v view, f flush,
    // u unmap, c close input, h close mapping, b callback.
    static ft_bool note(char operation)
    {
        mapped_probe &p = *active;
        if (p.used + 1U < sizeof(p.events))
            p.events[p.used++] = operation;
        else
            p.valid = FT_FALSE;
        if (p.fail != operation)
            return (FT_FALSE);
        p.fail = 0;
        return (FT_TRUE);
    }

    ft_bool trace(const char *expected) const
    {
        if (!valid || fail != 0 || std::strcmp(events, expected) != 0)
        {
            char message[160] = {};
            std::snprintf(message, sizeof(message), "native calls %s, expected %s, valid %d",
                events, expected, valid);
            ft_test_fail(message, __FILE__, __LINE__);
            return (FT_FALSE);
        }
        return (FT_TRUE);
    }

    static void observe_flush(const void *address, ft_size_t size)
    {
        mapped_probe &p = *active;
        p.transferred = address == p.view && size == p.length && size == sizeof(MAPPED_BYTES)
            && std::memcmp(address, MAPPED_BYTES, size) == 0;
    }

#if defined(_WIN32) || defined(_WIN64)
    HANDLE input = INVALID_HANDLE_VALUE;
    HANDLE mapping = ft_nullptr;

    static HANDLE WINAPI open_file(LPCSTR path, DWORD access, DWORD sharing,
        LPSECURITY_ATTRIBUTES security, DWORD disposition, DWORD flags, HANDLE prototype)
    {
        note('o');
        active->input = CreateFileA(path, access, sharing, security, disposition, flags, prototype);
        return (active->input);
    }

    static BOOL WINAPI file_size(HANDLE file, PLARGE_INTEGER size)
    {
        active->valid = active->valid && file == active->input;
        if (note('s'))
            return (FALSE);
        return (GetFileSizeEx(file, size));
    }

    static BOOL WINAPI seek(HANDLE file, LARGE_INTEGER offset, PLARGE_INTEGER position, DWORD origin)
    {
        active->valid = active->valid && file == cmp_retrieve_handle(active->descriptor)
            && origin == FILE_BEGIN;
        if (note('k'))
            return (FALSE);
        return (SetFilePointerEx(file, offset, position, origin));
    }

    static BOOL WINAPI resize(HANDLE file)
    {
        note('t');
        active->valid = active->valid && file == cmp_retrieve_handle(active->descriptor);
        return (SetEndOfFile(file));
    }

    static HANDLE WINAPI make_mapping(HANDLE file, LPSECURITY_ATTRIBUTES security, DWORD access,
        DWORD high, DWORD low, LPCSTR name)
    {
        if (note('m'))
            return (ft_nullptr);
        active->mapping = CreateFileMappingA(file, security, access, high, low, name);
        return (active->mapping);
    }

    static LPVOID WINAPI map_view(HANDLE mapping, DWORD access, DWORD high, DWORD low, SIZE_T size)
    {
        active->valid = active->valid && mapping && mapping == active->mapping;
        if (note('v'))
            return (ft_nullptr);
        active->length = size;
        active->view = MapViewOfFile(mapping, access, high, low, size);
        return (active->view);
    }

    static BOOL WINAPI flush(LPCVOID address, SIZE_T size)
    {
        observe_flush(address, size);
        if (note('f'))
            return (FALSE);
        return (FlushViewOfFile(address, size));
    }

    static BOOL WINAPI release(LPCVOID address)
    {
        active->valid = active->valid && address == active->view;
        if (note('u') || !active->valid)
            return (FALSE);
        const BOOL status = UnmapViewOfFile(address);
        if (status)
            active->view = ft_nullptr;
        return (status);
    }

    static BOOL WINAPI close_handle(HANDLE handle)
    {
        mapped_probe &p = *active;
        if (handle == p.input && handle != INVALID_HANDLE_VALUE)
        {
            note('c');
            p.input = INVALID_HANDLE_VALUE;
        }
        else if (handle == p.mapping && handle)
        {
            note('h');
            p.mapping = ft_nullptr;
        }
        else
        {
            p.valid = FT_FALSE;
            return (FALSE);
        }
        const BOOL closed = CloseHandle(handle);
        p.valid = p.valid && closed;
        return (closed);
    }
#else
    int32_t input = -1;

    static int open_file(const char *path, int flags, ...)
    {
        note('o');
        active->input = ::open(path, flags);
        return (active->input);
    }

    static int file_size(int fd, struct stat *info) noexcept
    {
        active->valid = active->valid && fd == active->input;
        if (note('s'))
            return (-1);
        return (::fstat(fd, info));
    }

    static int resize(int fd, off_t size) noexcept
    {
        note('t');
        active->valid = active->valid && fd == active->descriptor;
        return (::ftruncate(fd, size));
    }

    static void *map_view(void *address, size_t size, int protection, int flags, int fd, off_t offset) noexcept
    {
        active->valid = active->valid && fd >= 0
            && (fd == active->input || fd == active->descriptor);
        if (note('v'))
            return (MAP_FAILED);
        void *mapped = ::mmap(address, size, protection, flags, fd, offset);
        if (mapped != MAP_FAILED)
        {
            active->view = mapped;
            active->length = size;
        }
        return (mapped);
    }

    static int flush(void *address, size_t size, int flags) noexcept
    {
        observe_flush(address, size);
        if (note('f'))
            return (-1);
        return (::msync(address, size, flags));
    }

    static int release(void *address, size_t size) noexcept
    {
        active->valid = active->valid && address == active->view && size == active->length;
        if (note('u') || !active->valid)
            return (-1);
        const int status = ::munmap(address, size);
        if (status == 0)
            active->view = ft_nullptr;
        return (status);
    }

    static int close_file(int fd)
    {
        note('c');
        if (fd < 0 || fd != active->input)
        {
            active->valid = FT_FALSE;
            return (-1);
        }
        active->input = -1;
        const int status = ::close(fd);
        active->valid = active->valid && status == 0;
        return (status);
    }
#endif

    mapped_probe()
    {
        active = this;
#if defined(_WIN32) || defined(_WIN64)
        g_cmp_mapped_native.call_CreateFileA = open_file;
        g_cmp_mapped_native.call_GetFileSizeEx = file_size;
        g_cmp_mapped_native.call_SetFilePointerEx = seek;
        g_cmp_mapped_native.call_SetEndOfFile = resize;
        g_cmp_mapped_native.call_CreateFileMappingA = make_mapping;
        g_cmp_mapped_native.call_MapViewOfFile = map_view;
        g_cmp_mapped_native.call_FlushViewOfFile = flush;
        g_cmp_mapped_native.call_UnmapViewOfFile = release;
        g_cmp_mapped_native.call_CloseHandle = close_handle;
#else
        g_cmp_mapped_native.call_open = open_file;
        g_cmp_mapped_native.call_fstat = file_size;
        g_cmp_mapped_native.call_ftruncate = resize;
        g_cmp_mapped_native.call_mmap = map_view;
        g_cmp_mapped_native.call_msync = flush;
        g_cmp_mapped_native.call_munmap = release;
        g_cmp_mapped_native.call_close = close_file;
#endif
    }

    ft_bool release_remaining()
    {
        if (!view)
            return (FT_FALSE);
#if defined(_WIN32) || defined(_WIN64)
        if (!UnmapViewOfFile(view))
            return (FT_FALSE);
#else
        if (::munmap(view, length) != 0)
            return (FT_FALSE);
#endif
        view = ft_nullptr;
        return (FT_TRUE);
    }

    ~mapped_probe()
    {
        g_cmp_mapped_native = saved;
        active = ft_nullptr;
        if (view)
            (void)release_remaining();
#if defined(_WIN32) || defined(_WIN64)
        if (mapping)
            CloseHandle(mapping);
        if (input != INVALID_HANDLE_VALUE)
            CloseHandle(input);
#else
        if (input >= 0)
            ::close(input);
#endif
        if (descriptor >= 0)
            cmp_close(descriptor);
    }

    ft_bool writer(int32_t flags = O_RDWR)
    {
        if (!create() || !seed(leaf))
            return (FT_FALSE);
        descriptor = cmp_open(leaf, flags);
        return (descriptor >= 0);
    }

    ft_bool close_writer(ft_size_t expected)
    {
        ft_size_t actual = 0;
        const int32_t status = cmp_file_descriptor_size(descriptor, &actual);
        const int32_t closed = cmp_close(descriptor);
        descriptor = -1;
        return (status == FT_ERR_SUCCESS && actual == expected && closed == FT_ERR_SUCCESS);
    }

    ft_bool binary_file(ft_size_t size = sizeof(MAPPED_BYTES))
    {
        if (!create())
            return (FT_FALSE);
        FILE *file = std::fopen(leaf, "wb");
        if (!file)
            return (FT_FALSE);
        const ft_size_t written = std::fwrite(MAPPED_BYTES, 1U, size, file);
        return (std::fclose(file) == 0 && written == size);
    }
};
}
#endif
