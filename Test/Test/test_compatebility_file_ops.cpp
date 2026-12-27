#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include <cerrno>
#include <cstdio>
#include <fcntl.h>
#include <limits>

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

#if defined(_WIN32) || defined(_WIN64)
# include <io.h>
# include <windows.h>
# include <direct.h>
# include <sys/stat.h>
#else
# include <sys/stat.h>
# include <unistd.h>
#endif

static void remove_file_if_present(const char *path)
{
    if (path == ft_nullptr)
        return ;
#if defined(_WIN32) || defined(_WIN64)
    _unlink(path);
#else
    ::unlink(path);
#endif
    return ;
}

FT_TEST(test_cmp_read_rejects_unrepresentable_native_length)
{
#if defined(_WIN32) || defined(_WIN64)
    const int32_t descriptor = cmp_open("NUL");
    constexpr ft_size_t MAX_READ = FT_INT32_MAX;
#else
    const int32_t descriptor = cmp_open("/dev/null");
    constexpr ft_size_t MAX_READ = std::numeric_limits<ssize_t>::max();
#endif
    FT_ASSERT(descriptor >= 0);
    char buffer = 'a';
    int64_t bytes_read = -1;
    int32_t system_error = -1;
    const int32_t status = cmp_read(descriptor, &buffer, MAX_READ + 1U,
        &bytes_read, &system_error);
    const int32_t close_status = cmp_close(descriptor);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, close_status);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, status);
    FT_ASSERT_EQ(0, bytes_read);
    FT_ASSERT_EQ(0, system_error);
    FT_ASSERT_EQ('a', buffer);
    return (1);
}

#if !defined(_WIN32) && !defined(_WIN64)
FT_TEST(test_cmp_open_default_mode_excludes_group_and_other_permissions)
{
    const char *path = "libft_cmp_open_default_mode.tmp";
    remove_file_if_present(path);
    const int32_t descriptor = cmp_open(path, O_WRONLY | O_CREAT | O_EXCL);
    FT_ASSERT(descriptor >= 0);
    struct stat status = {};
    const int32_t stat_status = fstat(descriptor, &status);
    const int32_t close_status = cmp_close(descriptor);
    remove_file_if_present(path);
    FT_ASSERT_EQ(0, stat_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, close_status);
    FT_ASSERT_EQ(0, status.st_mode & (S_IRWXG | S_IRWXO));
    return (1);
}
#endif

static void remove_directory_if_present(const char *path)
{
    if (path == ft_nullptr)
        return ;
#if defined(_WIN32) || defined(_WIN64)
    _rmdir(path);
#else
    ::rmdir(path);
#endif
    return ;
}

static void write_test_file(const char *path)
{
    FILE *file_pointer;

    if (path == ft_nullptr)
        return ;
    file_pointer = std::fopen(path, "w");
    if (file_pointer != ft_nullptr)
    {
        std::fputs("payload", file_pointer);
        std::fclose(file_pointer);
    }
    return ;
}

static void cleanup_compatebility_file_artifacts(void)
{
    remove_file_if_present("cmp_file_copy_permission_source.txt");
    remove_file_if_present("cmp_file_copy_success_source.txt");
    remove_file_if_present("cmp_file_move_cross_device_directory_destination_source.txt");
    remove_file_if_present("cmp_file_move_cross_device_failure_source.txt");
    return ;
}

FT_TEST(test_cmp_file_exists_null_pointer_sets_errno)
{
    int error_code = FT_ERR_SUCCESS;
    int exists_value = 1;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_exists(ft_nullptr,
        &exists_value, &error_code));
    FT_ASSERT_EQ(0, exists_value);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error_code);
    return (1);
}

FT_TEST(test_cmp_file_exists_missing_path_sets_errno)
{
    const char *missing_path = "cmp_file_exists_missing_path.txt";
    int error_code = FT_ERR_SUCCESS;
    int exists_value = 1;

    remove_file_if_present(missing_path);
    FT_ASSERT_EQ(FT_ERR_IO, cmp_file_exists(missing_path, &exists_value,
        &error_code));
    FT_ASSERT_EQ(0, exists_value);
    FT_ASSERT_EQ(FT_ERR_IO, error_code);
    return (1);
}

FT_TEST(test_cmp_file_exists_success_clears_errno)
{
    const char *path = "cmp_file_exists_success.txt";
    int error_code = FT_ERR_INVALID_ARGUMENT;
    int exists_value = 0;

    remove_file_if_present(path);
    write_test_file(path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_exists(path, &exists_value,
        &error_code));
    FT_ASSERT_EQ(1, exists_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error_code);
    remove_file_if_present(path);
    return (1);
}

FT_TEST(test_cmp_file_delete_null_pointer_sets_errno)
{
    int error_code = FT_ERR_SUCCESS;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_delete(ft_nullptr, &error_code));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error_code);
    return (1);
}

FT_TEST(test_cmp_file_delete_permission_error_sets_errno)
{
    const char *directory_path = "cmp_file_delete_permission_dir";
    const char *file_path = "cmp_file_delete_permission_dir/file.txt";
    int error_code = FT_ERR_SUCCESS;

    remove_file_if_present(file_path);
    remove_directory_if_present(directory_path);
    FT_ASSERT_EQ(0,
#if defined(_WIN32) || defined(_WIN64)
        _mkdir(directory_path)
#else
        ::mkdir(directory_path, 0700)
#endif
    );
    write_test_file(file_path);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, cmp_file_delete(directory_path, &error_code));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, error_code);
    cmp_file_delete(file_path, &error_code);
    remove_directory_if_present(directory_path);
    return (1);
}

FT_TEST(test_cmp_file_delete_success_clears_errno)
{
    const char *path = "cmp_file_delete_success.txt";
    int error_code = FT_ERR_INVALID_ARGUMENT;

    remove_file_if_present(path);
    write_test_file(path);
    FT_ASSERT_EQ(0, cmp_file_delete(path, &error_code));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error_code);
    return (1);
}

FT_TEST(test_cmp_file_move_null_pointer_sets_errno)
{
    int error_code = FT_ERR_SUCCESS;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        cmp_file_move(ft_nullptr, "cmp_file_move_null_pointer_destination.txt", &error_code));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error_code);
    return (1);
}

FT_TEST(test_cmp_file_move_missing_source_sets_errno)
{
    const char *source_path = "cmp_file_move_missing_source.txt";
    const char *destination_path = "cmp_file_move_missing_destination.txt";
    int error_code = FT_ERR_SUCCESS;

    remove_file_if_present(source_path);
    remove_file_if_present(destination_path);
    FT_ASSERT_EQ(FT_ERR_IO, cmp_file_move(source_path, destination_path, &error_code));
    FT_ASSERT_EQ(FT_ERR_IO, error_code);
    return (1);
}

FT_TEST(test_cmp_file_move_success_clears_errno)
{
    const char *source_path = "cmp_file_move_success_source.txt";
    const char *destination_path = "cmp_file_move_success_destination.txt";
    int error_code = FT_ERR_INVALID_ARGUMENT;
    int exists_value = 1;
    int exists_error_code = FT_ERR_INVALID_ARGUMENT;

    remove_file_if_present(source_path);
    remove_file_if_present(destination_path);
    write_test_file(source_path);
    FT_ASSERT_EQ(0, cmp_file_move(source_path, destination_path, &error_code));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error_code);

    FT_ASSERT_EQ(FT_ERR_IO, cmp_file_exists(source_path, &exists_value,
        &exists_error_code));
    FT_ASSERT_EQ(0, exists_value);
    FT_ASSERT_EQ(FT_ERR_IO, exists_error_code);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_exists(destination_path, &exists_value,
        &exists_error_code));
    FT_ASSERT_EQ(1, exists_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exists_error_code);

    cmp_file_delete(destination_path, &error_code);
    return (1);
}

FT_TEST(test_cmp_file_copy_null_pointer_sets_errno)
{
    int error_code = FT_ERR_SUCCESS;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_copy(ft_nullptr,
        "cmp_file_copy_null_pointer_destination.txt", &error_code));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error_code);
    return (1);
}

FT_TEST(test_cmp_file_copy_permission_error_sets_errno)
{
    const char *source_path = "cmp_file_copy_permission_source.txt";
    const char *destination_directory = "cmp_file_copy_permission_dir";
    const char *stale_destination_path = "cmp_file_copy_permission_dir/destination.txt";
    int error_code = FT_ERR_SUCCESS;

    cleanup_compatebility_file_artifacts();
    remove_file_if_present(stale_destination_path);
    remove_directory_if_present(destination_directory);
    write_test_file(source_path);
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT_EQ(0, _mkdir(destination_directory));
#else
    FT_ASSERT_EQ(0, ::mkdir(destination_directory, 0700));
#endif
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, cmp_file_copy(source_path,
        destination_directory, &error_code));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, error_code);
    cleanup_compatebility_file_artifacts();
    remove_directory_if_present(destination_directory);
    remove_file_if_present(stale_destination_path);
    return (1);
}

FT_TEST(test_cmp_file_copy_missing_source_sets_errno)
{
    const char *source_path = "cmp_file_copy_missing_source.txt";
    const char *destination_path = "cmp_file_copy_missing_destination.txt";
    int error_code = FT_ERR_SUCCESS;

    remove_file_if_present(source_path);
    remove_file_if_present(destination_path);
    FT_ASSERT_EQ(FT_ERR_IO, cmp_file_copy(source_path, destination_path,
        &error_code));
    FT_ASSERT_EQ(FT_ERR_IO, error_code);
    return (1);
}

FT_TEST(test_cmp_file_copy_success_clears_errno)
{
    const char *source_path = "cmp_file_copy_success_source.txt";
    const char *destination_path = "cmp_file_copy_success_destination.txt";
    int error_code = FT_ERR_INVALID_ARGUMENT;

    cleanup_compatebility_file_artifacts();
    remove_file_if_present(destination_path);
    write_test_file(source_path);
    FT_ASSERT_EQ(0, cmp_file_copy(source_path, destination_path, &error_code));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error_code);
    cmp_file_delete(source_path, &error_code);
    cmp_file_delete(destination_path, &error_code);
    cleanup_compatebility_file_artifacts();
    return (1);
}

FT_TEST(test_cmp_file_create_directory_null_pointer_sets_errno)
{
    int error_code = FT_ERR_SUCCESS;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_create_directory(
        ft_nullptr, 0700, &error_code));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error_code);
    return (1);
}

FT_TEST(test_cmp_file_create_directory_permission_error_sets_errno)
{
    const char *parent_file = "cmp_file_create_directory_permission_parent_file.txt";
    const char *child_directory = "cmp_file_create_directory_permission_parent_file.txt/child";
    int error_code = FT_ERR_SUCCESS;

    remove_directory_if_present(child_directory);
    remove_file_if_present(parent_file);
    write_test_file(parent_file);
    FT_ASSERT_EQ(FT_ERR_IO, cmp_file_create_directory(child_directory, 0700,
        &error_code));
    FT_ASSERT_EQ(FT_ERR_IO, error_code);
    remove_directory_if_present(child_directory);
    remove_file_if_present(parent_file);
    return (1);
}

FT_TEST(test_cmp_file_create_directory_existing_path_sets_errno)
{
    const char *directory_path = "cmp_file_create_directory_existing";
    int error_code = FT_ERR_SUCCESS;

    remove_directory_if_present(directory_path);
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT_EQ(0, _mkdir(directory_path));
#else
    FT_ASSERT_EQ(0, ::mkdir(directory_path, 0700));
#endif
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, cmp_file_create_directory(
        directory_path, 0700, &error_code));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, error_code);
    remove_directory_if_present(directory_path);
    return (1);
}

FT_TEST(test_cmp_file_create_directory_success_clears_errno)
{
    const char *directory_path = "cmp_file_create_directory_success";
    int error_code = FT_ERR_INVALID_ARGUMENT;

    remove_directory_if_present(directory_path);
    FT_ASSERT_EQ(0, cmp_file_create_directory(directory_path, 0700, &error_code));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error_code);
    remove_directory_if_present(directory_path);
    return (1);
}

FT_TEST(test_cmp_file_get_permissions_invalid_argument_sets_errno)
{
    mode_t mode_value = 0;
    int error_code = FT_ERR_SUCCESS;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_get_permissions(ft_nullptr,
        &mode_value, &error_code));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error_code);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_file_get_permissions(
        "cmp_file_get_permissions_invalid.txt", ft_nullptr, &error_code));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error_code);
    return (1);
}

FT_TEST(test_cmp_file_get_permissions_missing_path_sets_errno)
{
    const char *missing_path = "cmp_file_get_permissions_missing.txt";
    mode_t mode_value = 0712;
    int error_code = FT_ERR_SUCCESS;

    remove_file_if_present(missing_path);
    FT_ASSERT_EQ(FT_ERR_IO, cmp_file_get_permissions(missing_path,
        &mode_value, &error_code));
    FT_ASSERT_EQ(0712, mode_value);
    FT_ASSERT_EQ(FT_ERR_IO, error_code);
    return (1);
}

FT_TEST(test_cmp_file_get_permissions_success_clears_errno)
{
    const char *path = "cmp_file_get_permissions_success.txt";
    mode_t mode_value = 0;
    int error_code = FT_ERR_INVALID_ARGUMENT;

    remove_file_if_present(path);
    write_test_file(path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_get_permissions(path, &mode_value,
        &error_code));
#if defined(_WIN32)
    struct _stat native{};
    FT_ASSERT_EQ(0, ::_stat(path, &native));
    FT_ASSERT_EQ(_S_IFREG, mode_value & _S_IFMT);
    FT_ASSERT_EQ(native.st_mode & 0600, mode_value & 0600);
#else
    struct stat native{};
    FT_ASSERT_EQ(0, ::stat(path, &native));
    FT_ASSERT(S_ISREG(mode_value));
    FT_ASSERT_EQ(native.st_mode & 0777U, mode_value & 0777U);
#endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error_code);
    cmp_file_delete(path, &error_code);
    return (1);
}
