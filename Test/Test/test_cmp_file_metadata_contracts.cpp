#include "../test_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Compatebility/compatebility_file_ops_test_hooks.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <fcntl.h>

namespace
{
struct metadata_probe : filesystem_fixture
{
    inline static thread_local metadata_probe *active = ft_nullptr;
    cmp_file_native_calls saved = g_cmp_file_native;
    int32_t types = 0;
    int32_t details = 0;
    int32_t setters = 0;
    int32_t failure = -1;
    ft_bool synthetic = FT_FALSE;
    ft_bool invalid_type = FT_FALSE;
    ft_bool valid = FT_TRUE;
#if defined(_WIN32)
    int32_t observed = 0;
#else
    mode_t observed = 0;
#endif

#if defined(_WIN32)
    static DWORD WINAPI attributes(const char *path)
    {
        ++active->types;
        if (active->invalid_type)
        {
            SetLastError(ERROR_ACCESS_DENIED);
            return (INVALID_FILE_ATTRIBUTES);
        }
        if (active->synthetic)
            return (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT);
        return (GetFileAttributesA(path));
    }

    static int lookup(const char *path, struct _stat64 *info)
#else
    static int classify(const char *path, struct stat *info) noexcept
    {
        ++active->types;
        if (active->invalid_type)
        {
            errno = EACCES;
            return (-1);
        }
        return (::lstat(path, info));
    }

    static int lookup(const char *path, struct stat *info) noexcept
#endif
    {
        ++active->details;
        if (active->failure >= 0)
        {
            errno = active->failure;
            return (-1);
        }
        if (active->synthetic)
        {
            info->st_size = 482;
            info->st_mtime = 1540000001;
            return (0);
        }
#if defined(_WIN32)
        return (::_stat64(path, info));
#else
        return (::stat(path, info));
#endif
    }

#if defined(_WIN32)
    static int set_mode(const char *path, int mode)
#else
    static int set_mode(const char *path, mode_t mode) noexcept
#endif
    {
        ++active->setters;
        active->valid = active->valid && std::strcmp(path, active->leaf) == 0;
        active->observed = mode;
        if (active->failure < 0)
            return (0);
        errno = active->failure;
        return (-1);
    }

    metadata_probe()
    {
        active = this;
#if defined(_WIN32)
        g_cmp_file_native.call_GetFileAttributesA = attributes;
        g_cmp_file_native.call__stat64 = lookup;
        g_cmp_file_native.call__chmod = set_mode;
#else
        g_cmp_file_native.call_lstat = classify;
        g_cmp_file_native.call_stat = lookup;
        g_cmp_file_native.call_chmod = set_mode;
#endif
    }

    ~metadata_probe()
    {
        g_cmp_file_native = saved;
        active = ft_nullptr;
    }
};
}

// CFMETA-01
FT_TEST(test_cmp_metadata_null_type)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_get_type(p.leaf, ft_nullptr, &detail));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, detail);
    FT_ASSERT_EQ(0, p.types);
    return (1);
}

// CFMETA-02
FT_TEST(test_cmp_metadata_type_failure)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.invalid_type = FT_TRUE;
    file_type type = FILE_TYPE_DIRECTORY;
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, cmp_file_get_type(p.leaf, &type, &detail));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, detail);
    FT_ASSERT_EQ(FILE_TYPE_UNKNOWN, type);
    FT_ASSERT_EQ(1, p.types);
    return (1);
}

#if defined(_WIN32)

// CFMETA-03
FT_TEST(test_cmp_metadata_directory_reparse)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    p.synthetic = FT_TRUE;
    file_type type = FILE_TYPE_DIRECTORY;
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_get_type(p.leaf, &type, &detail));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detail);
    FT_ASSERT_EQ(FILE_TYPE_SYMLINK, type);
    FT_ASSERT_EQ(1, p.types);
    return (1);
}

// CFMETA-05
FT_TEST(test_cmp_metadata_details_error_5)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.failure = EACCES;
    cmp_file_metadata result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_read_metadata(p.leaf, result));
    FT_ASSERT_EQ(FILE_TYPE_REGULAR, result.type);
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, result.details_error);
    FT_ASSERT_EQ(1, p.types);
    FT_ASSERT_EQ(1, p.details);
    return (1);
}

// CFMETA-06
FT_TEST(test_cmp_metadata_details_error_6)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.failure = 0;
    cmp_file_metadata result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_read_metadata(p.leaf, result));
    FT_ASSERT_EQ(FILE_TYPE_REGULAR, result.type);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result.details_error);
    FT_ASSERT_EQ(1, p.types);
    FT_ASSERT_EQ(1, p.details);
    return (1);
}

#else

// CFMETA-04
FT_TEST(test_cmp_metadata_fifo)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT_EQ(0, ::mkfifo(p.leaf, 0600));
    file_type type = FILE_TYPE_DIRECTORY;
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_get_type(p.leaf, &type, &detail));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detail);
    FT_ASSERT_EQ(FILE_TYPE_UNKNOWN, type);
    FT_ASSERT_EQ(1, p.types);
    return (1);
}

// CFMETA-07
FT_TEST(test_cmp_metadata_lstat_failure)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.invalid_type = FT_TRUE;
    cmp_file_metadata result{};
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, cmp_file_read_metadata(p.leaf, result));
    FT_ASSERT_EQ(1, p.types);
    FT_ASSERT_EQ(0, p.details);
    return (1);
}

// CFMETA-08
FT_TEST(test_cmp_metadata_link_target)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.peer));
    FT_ASSERT_EQ(0, ::chmod(p.peer, 0640));
    FT_ASSERT_EQ(0, ::symlink("second", p.leaf));
    cmp_file_metadata result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_read_metadata(p.leaf, result));
    FT_ASSERT_EQ(FILE_TYPE_SYMLINK, result.type);
    FT_ASSERT_EQ(1, p.types);
    FT_ASSERT_EQ(1, p.details);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.details_error);
    FT_ASSERT_EQ(std::strlen("old data with a longer tail"), result.size);
    FT_ASSERT(S_ISREG(result.permissions));
    FT_ASSERT_EQ(0640U, result.permissions & 0777U);
    return (1);
}

// CFMETA-09
FT_TEST(test_cmp_metadata_link_failure)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.peer));
    FT_ASSERT_EQ(0, ::chmod(p.peer, 0640));
    FT_ASSERT_EQ(0, ::symlink("second", p.leaf));
    p.failure = EACCES;
    cmp_file_metadata result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_read_metadata(p.leaf, result));
    FT_ASSERT_EQ(FILE_TYPE_SYMLINK, result.type);
    FT_ASSERT_EQ(1, p.types);
    FT_ASSERT_EQ(1, p.details);
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, result.details_error);
    return (1);
}

#endif

// CFMETA-10
FT_TEST(test_cmp_metadata_single_query)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.synthetic = FT_TRUE;
    ft_size_t size = 94U;
    t_time time = 18;
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_get_size_and_mtime(p.leaf, &size, &time, &detail));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detail);
    FT_ASSERT_EQ(482U, size);
    FT_ASSERT_EQ(1540000001, time);
    FT_ASSERT_EQ(1, p.details);
    return (1);
}

// CFMETA-11
FT_TEST(test_cmp_metadata_query_failure)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.failure = EACCES;
    ft_size_t size = 94U;
    t_time time = 18;
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, cmp_file_get_size_and_mtime(p.leaf, &size, &time, &detail));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, detail);
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(0, time);
    FT_ASSERT_EQ(1, p.details);
    return (1);
}

// CFMETA-12
FT_TEST(test_cmp_metadata_invalid_owner)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_set_permissions(p.leaf, 8, 4, 0, &detail));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, detail);
    FT_ASSERT_EQ(0, p.setters);
    return (1);
}

// CFMETA-13
FT_TEST(test_cmp_metadata_invalid_group)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_set_permissions(p.leaf, 6, -1, 0, &detail));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, detail);
    FT_ASSERT_EQ(0, p.setters);
    return (1);
}

// CFMETA-14
FT_TEST(test_cmp_metadata_invalid_other)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_set_permissions(p.leaf, 6, 4, 8, &detail));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, detail);
    FT_ASSERT_EQ(0, p.setters);
    return (1);
}

#if defined(_WIN32)

// CFMETA-15
FT_TEST(test_cmp_metadata_chmod_combined)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_set_permissions(p.leaf, 0, 4, 2, &detail));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detail);
    FT_ASSERT_EQ(1, p.setters);
    FT_ASSERT(p.valid);
    FT_ASSERT_EQ(_S_IREAD | _S_IWRITE, p.observed);
    return (1);
}

// CFMETA-17
FT_TEST(test_cmp_metadata_chmod_zero_errno)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.failure = 0;
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_set_permissions(p.leaf, 4, 0, 0, &detail));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, detail);
    FT_ASSERT_EQ(1, p.setters);
    FT_ASSERT(p.valid);
    FT_ASSERT_EQ(_S_IREAD, p.observed);
    return (1);
}

#else

// CFMETA-16
FT_TEST(test_cmp_metadata_chmod_distinct)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_set_permissions(p.leaf, 7, 5, 2, &detail));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detail);
    FT_ASSERT_EQ(1, p.setters);
    FT_ASSERT(p.valid);
    FT_ASSERT_EQ(0752, p.observed);
    return (1);
}

#endif

// CFMETA-18
FT_TEST(test_cmp_metadata_chmod_denied)
{
    metadata_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    p.failure = EACCES;
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, cmp_file_set_permissions(p.leaf, 6, 4, 0, &detail));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, detail);
    FT_ASSERT_EQ(1, p.setters);
    FT_ASSERT(p.valid);
    return (1);
}
