#include "../test_internal.hpp"
#include "test_cmp_directory_fixture.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <atomic>
#include <cstdio>
#include <ctime>
#include <fcntl.h>

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/File/open_dir.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_cmp_dir_read_mutex_lock_failure)
{
    directory_probe p;
    FT_ASSERT(p.start());
    pt_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    file_dirent *entry = cmp_dir_read(p.stream, &p.status);
    pt_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(ft_nullptr, entry);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, p.status);
    FT_ASSERT_EQ(0, p.reads);
    FT_ASSERT(p.read_name("first.bin"));
    const int32_t result = cmp_dir_close(p.stream, &p.status);
    p.stream = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT(p.released);
    return (1);
}

FT_TEST(test_cmp_dir_close_mutex_lock_failure)
{
    int32_t error_code = FT_ERR_SUCCESS;
    file_dir *directory_stream = cmp_dir_open(".", &error_code);

    if (directory_stream == ft_nullptr)
        return (0);
    pt_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    int32_t close_result = cmp_dir_close(directory_stream, &error_code);
    pt_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, close_result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_dir_close(directory_stream, &error_code));
    return (1);
}

#if defined(_WIN32) || defined(_WIN64)
FT_TEST(test_cmp_file_read_does_not_acquire_project_mutex)
{
    const char *file_path = "test_cmp_file_mutex_failure.bin";
    std::FILE *file_handle = std::fopen(file_path, "w+b");

    if (file_handle == ft_nullptr)
        return (0);
    std::fwrite("data", 1, 4, file_handle);
    std::fclose(file_handle);
    int32_t descriptor = cmp_open(file_path);

    if (descriptor < 0)
    {
        std::remove(file_path);
        return (0);
    }
    pt_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    char buffer[4];
    int64_t bytes_read = 0;
    int32_t read_error = cmp_read(descriptor, buffer, sizeof(buffer),
        &bytes_read);
    pt_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_error);
    FT_ASSERT_EQ(sizeof(buffer), bytes_read);
    FT_ASSERT_EQ(0, ft_memcmp(buffer, "data", sizeof(buffer)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_close(descriptor));
    std::remove(file_path);
    return (1);
}
#endif

#if !defined(_WIN32) && !defined(_WIN64) && !defined(_POSIX_VERSION)
FT_TEST(test_cmp_localtime_mutex_lock_failure)
{
    std::time_t current_time = 0;
    std::tm output;

    pt_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    int32_t localtime_error = cmp_localtime(&current_time, &output);
    pt_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, localtime_error);
    return (1);
}
#endif
#if defined(_WIN32) || defined(_WIN64)
FT_TEST(test_cmp_open_mutex_lock_failure)
{
    pt_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    int32_t descriptor = cmp_open("test_cmp_open_mutex_failure.bin");
    pt_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(-1, descriptor);
    return (1);
}

FT_TEST(test_cmp_write_does_not_acquire_project_mutex)
{
    const char *file_path = "test_cmp_write_mutex_failure.bin";
    std::FILE *file_handle = std::fopen(file_path, "w+b");

    if (file_handle == ft_nullptr)
        return (0);
    std::fclose(file_handle);
    int32_t descriptor = cmp_open(file_path, O_RDWR);
    if (descriptor < 0)
    {
        std::remove(file_path);
        return (0);
    }
    pt_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    const char buffer[] = "data";
    int64_t bytes_written = 0;
    const int32_t write_error = cmp_write(descriptor, buffer, sizeof(buffer),
        &bytes_written);
    pt_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, write_error);
    FT_ASSERT_EQ(sizeof(buffer), bytes_written);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_close(descriptor));
    std::remove(file_path);
    return (1);
}

FT_TEST(test_cmp_close_does_not_acquire_project_mutex)
{
    const char *file_path = "test_cmp_close_mutex_failure.bin";
    std::FILE *file_handle = std::fopen(file_path, "w+b");

    if (file_handle == ft_nullptr)
        return (0);
    std::fclose(file_handle);
    int32_t descriptor = cmp_open(file_path);
    if (descriptor < 0)
    {
        std::remove(file_path);
        return (0);
    }
    pt_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    int32_t close_error = cmp_close(descriptor);
    pt_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, close_error);
    std::remove(file_path);
    return (1);
}
#endif
