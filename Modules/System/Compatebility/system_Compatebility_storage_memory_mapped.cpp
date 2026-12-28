#include "compatebility_internal.hpp"

#include <cstddef>
#include <limits>
#include <memory>
#if !defined(_WIN32) && !defined(_WIN64)
# include <cerrno>
# include <fcntl.h>
# include <sys/mman.h>
# include <sys/stat.h>
# include <unistd.h>
#endif

#ifdef LIBFT_TEST_BUILD
# include "compatebility_mapped_test_hooks.hpp"
# define CMP_MAPPED_CALL(name) g_cmp_mapped_native.call_##name
#else
# define CMP_MAPPED_CALL(name) ::name
#endif

int32_t cmp_storage_write_memory_mapped_descriptor(int32_t descriptor,
    const char *buffer, ft_size_t length)
{
    if (descriptor < 0 || (buffer == ft_nullptr && length != 0))
        return (FT_ERR_INVALID_ARGUMENT);
    if (length > SIZE_MAX)
        return (FT_ERR_OUT_OF_RANGE);
#if defined(_WIN32) || defined(_WIN64)
    if (length > static_cast<ft_size_t>(std::numeric_limits<int64_t>::max()))
        return (FT_ERR_OUT_OF_RANGE);
    const HANDLE file = cmp_retrieve_handle(descriptor);
    if (file == INVALID_HANDLE_VALUE)
        return (FT_ERR_INVALID_HANDLE);
    LARGE_INTEGER size;
    size.QuadPart = static_cast<int64_t>(length);
    if (CMP_MAPPED_CALL(SetFilePointerEx)(file, size, ft_nullptr, FILE_BEGIN) == FALSE || CMP_MAPPED_CALL(SetEndOfFile)(file) == FALSE)
        return (FT_ERR_IO);
    if (length == 0)
        return (FT_ERR_SUCCESS);
    const HANDLE mapping = CMP_MAPPED_CALL(CreateFileMappingA)(file, ft_nullptr, PAGE_READWRITE, 0, 0, ft_nullptr);
    if (mapping == ft_nullptr)
        return (FT_ERR_IO);
    const size_t native_length = static_cast<size_t>(length);
    void *view = CMP_MAPPED_CALL(MapViewOfFile)(mapping, FILE_MAP_WRITE, 0, 0, native_length);
    int32_t error_code = FT_ERR_IO;
    if (view != ft_nullptr)
    {
        ft_memcpy(view, buffer, length);
        const ft_bool flushed = CMP_MAPPED_CALL(FlushViewOfFile)(view, native_length) != FALSE;
        const ft_bool unmapped = CMP_MAPPED_CALL(UnmapViewOfFile)(view) != FALSE;
        if (flushed == FT_TRUE && unmapped == FT_TRUE)
            error_code = FT_ERR_SUCCESS;
    }
    CMP_MAPPED_CALL(CloseHandle)(mapping);
    return (error_code);
#else
    if (length > static_cast<ft_size_t>(std::numeric_limits<off_t>::max()))
        return (FT_ERR_OUT_OF_RANGE);
    if (CMP_MAPPED_CALL(ftruncate)(descriptor, static_cast<off_t>(length)) != 0)
        return (FT_ERR_IO);
    if (length == 0)
        return (FT_ERR_SUCCESS);
    const size_t native_length = ft_platform_cast<std::size_t>(length);
    void *view = CMP_MAPPED_CALL(mmap)(ft_nullptr, native_length, PROT_WRITE, MAP_SHARED, descriptor, 0);
    if (view == MAP_FAILED)
        return (FT_ERR_IO);
    ft_memcpy(view, buffer, length);
    const int32_t sync_result = CMP_MAPPED_CALL(msync)(view, native_length, MS_SYNC);
    const int32_t unmap_result = CMP_MAPPED_CALL(munmap)(view, native_length);
    if (sync_result != 0 || unmap_result != 0)
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
#endif
}

int32_t cmp_storage_read_memory_mapped_file(const char *location,
    cmp_storage_read_mapped_callback read_mapping, void *context)
{
    if (location == ft_nullptr || read_mapping == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
#if defined(_WIN32) || defined(_WIN64)
    const HANDLE file = CMP_MAPPED_CALL(CreateFileA)(location, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
        ft_nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, ft_nullptr);
    if (file == INVALID_HANDLE_VALUE)
    {
        const DWORD error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND)
            return (FT_ERR_NOT_FOUND);
        return (FT_ERR_INVALID_OPERATION);
    }
    LARGE_INTEGER size;
    if (CMP_MAPPED_CALL(GetFileSizeEx)(file, &size) == FALSE || size.QuadPart < 0)
    {
        CMP_MAPPED_CALL(CloseHandle)(file);
        return (FT_ERR_INVALID_OPERATION);
    }
    if (static_cast<ft_size_t>(size.QuadPart) > SIZE_MAX)
    {
        CMP_MAPPED_CALL(CloseHandle)(file);
        return (FT_ERR_OUT_OF_RANGE);
    }
    if (size.QuadPart == 0)
    {
        CMP_MAPPED_CALL(CloseHandle)(file);
        return (FT_ERR_EMPTY);
    }
    const HANDLE mapping = CMP_MAPPED_CALL(CreateFileMappingA)(file, ft_nullptr, PAGE_READONLY, 0, 0, ft_nullptr);
    CMP_MAPPED_CALL(CloseHandle)(file);
    if (mapping == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    const ft_size_t length = static_cast<ft_size_t>(size.QuadPart);
    void *view = CMP_MAPPED_CALL(MapViewOfFile)(mapping, FILE_MAP_READ,
        0, 0, static_cast<size_t>(length));
    CMP_MAPPED_CALL(CloseHandle)(mapping);
    if (view == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    auto release = [](void *address) noexcept
    {
        (void)CMP_MAPPED_CALL(UnmapViewOfFile)(address);
    };
#else
    const int32_t descriptor = CMP_MAPPED_CALL(open)(location, O_RDONLY);
    if (descriptor < 0)
    {
        if (errno == ENOENT)
            return (FT_ERR_NOT_FOUND);
        return (FT_ERR_INVALID_OPERATION);
    }
    struct stat status;
    if (CMP_MAPPED_CALL(fstat)(descriptor, &status) != 0 || status.st_size < 0)
    {
        CMP_MAPPED_CALL(close)(descriptor);
        return (FT_ERR_INVALID_OPERATION);
    }
    if (static_cast<ft_size_t>(status.st_size) > SIZE_MAX)
    {
        CMP_MAPPED_CALL(close)(descriptor);
        return (FT_ERR_OUT_OF_RANGE);
    }
    if (status.st_size == 0)
    {
        CMP_MAPPED_CALL(close)(descriptor);
        return (FT_ERR_EMPTY);
    }
    const size_t length = static_cast<size_t>(status.st_size);
    void *view = CMP_MAPPED_CALL(mmap)(ft_nullptr, length, PROT_READ, MAP_SHARED, descriptor, 0);
    CMP_MAPPED_CALL(close)(descriptor);
    if (view == MAP_FAILED)
        return (FT_ERR_INVALID_OPERATION);
    auto release = [length](void *address) noexcept
    {
        (void)CMP_MAPPED_CALL(munmap)(address, length);
    };
#endif
    std::unique_ptr<void, decltype(release)> mapped_view(view, release);
    return (read_mapping(static_cast<const char *>(mapped_view.get()), length, context));
}
