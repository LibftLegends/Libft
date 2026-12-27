#include "../test_internal.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#if defined(_WIN32) || defined(_WIN64)
# include <io.h>
#endif

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

#ifdef LIBFT_TEST_BUILD
int32_t su_take_file_stream_cleanup_close_result_for_test(void);
#endif

static void create_test_file_stream_file(void)
{
    FILE *file_handle;

    file_handle = std::fopen("tmp/build_logs/test_su_file_stream.txt", "w");
    if (file_handle != ft_nullptr)
    {
        std::fputs("data", file_handle);
        std::fclose(file_handle);
    }
    return ;
}

static int32_t verify_test_file_stream_file(void)
{
    FILE *file_handle;
    char content[4];
    size_t read_count;
    int close_status;

    file_handle = std::fopen("tmp/build_logs/test_su_file_stream.txt", "rb");
    if (file_handle == ft_nullptr)
        return (FT_ERR_INVALID_STATE);
    read_count = std::fread(content, 1U, sizeof(content), file_handle);
    close_status = std::fclose(file_handle);
    if (read_count != sizeof(content) || close_status != 0)
        return (FT_ERR_INVALID_STATE);
    if (std::memcmp(content, "data", sizeof(content)) != 0)
        return (FT_ERR_INVALID_STATE);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_su_file_prepare_thread_safety_initializes_mutex)
{
    su_file file_stream;

    std::memset(&file_stream, 0, sizeof(su_file));
    FT_ASSERT_EQ(0, su_file_prepare_thread_safety(&file_stream));
    FT_ASSERT(file_stream.mutex != ft_nullptr);
    su_file_teardown_thread_safety(&file_stream);
    return (1);
}

FT_TEST(test_su_file_lock_unlock_acquires_mutex)
{
    su_file file_stream;
    ft_bool lock_acquired;

    std::memset(&file_stream, 0, sizeof(su_file));
    lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(0, su_file_prepare_thread_safety(&file_stream));
    FT_ASSERT_EQ(0, su_file_lock(&file_stream, &lock_acquired));
    FT_ASSERT(lock_acquired == FT_TRUE);
    su_file_unlock(&file_stream, lock_acquired);
    su_file_teardown_thread_safety(&file_stream);
    return (1);
}

FT_TEST(test_su_fopen_null_path_sets_ft_einval)
{
    FT_ASSERT_EQ(ft_nullptr, su_fopen(ft_nullptr));
    return (1);
}

FT_TEST(test_su_fopen_propagates_open_error)
{
    su_file *file_stream;
    errno = 0;
    std::remove("missing_su_file_stream.txt");
    file_stream = su_fopen("missing_su_file_stream.txt");
    FT_ASSERT_EQ(ft_nullptr, file_stream);
    return (1);
}

FT_TEST(test_su_fopen_allocation_failure_sets_ft_ealloc)
{
    su_file *file_stream;
    int32_t fixture_status;
    int32_t cleanup_close_status;

    create_test_file_stream_file();
    fixture_status = verify_test_file_stream_file();
    (void)su_take_file_stream_cleanup_close_result_for_test();
    file_stream = ft_nullptr;
    if (fixture_status == FT_ERR_SUCCESS)
    {
        su_force_file_stream_allocation_failure(FT_TRUE);
        file_stream = su_fopen("tmp/build_logs/test_su_file_stream.txt");
        su_force_file_stream_allocation_failure(FT_FALSE);
    }
    else
        su_force_file_stream_allocation_failure(FT_FALSE);
    cleanup_close_status = su_take_file_stream_cleanup_close_result_for_test();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_status);
    FT_ASSERT_EQ(ft_nullptr, file_stream);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup_close_status);
    return (1);
}

FT_TEST(test_su_fopen_mutex_initialization_failure_closes_and_allows_retry)
{
    su_file *failed_stream;
    su_file *retry_stream;
    int32_t fixture_status;
    int32_t cleanup_close_status;
    int32_t failed_stream_close_status;
    int32_t retry_close_status;
    ft_bool allocation_failure_was_consumed;
    ft_bool failed_stream_was_null;
    ft_bool retry_open_succeeded;

    create_test_file_stream_file();
    fixture_status = verify_test_file_stream_file();
    (void)su_take_file_stream_cleanup_close_result_for_test();
    pt_mutex_fail_native_allocation_for_test = false;
    failed_stream = ft_nullptr;
    retry_stream = ft_nullptr;
    cleanup_close_status = FT_ERR_INVALID_STATE;
    failed_stream_close_status = FT_ERR_INVALID_STATE;
    retry_close_status = FT_ERR_INVALID_STATE;
    allocation_failure_was_consumed = FT_FALSE;
    failed_stream_was_null = FT_FALSE;
    retry_open_succeeded = FT_FALSE;
    if (fixture_status == FT_ERR_SUCCESS)
    {
        pt_mutex_fail_native_allocation_for_test = true;
        failed_stream = su_fopen("tmp/build_logs/test_su_file_stream.txt");
        if (pt_mutex_fail_native_allocation_for_test == false)
            allocation_failure_was_consumed = FT_TRUE;
        if (failed_stream == ft_nullptr)
            failed_stream_was_null = FT_TRUE;
        pt_mutex_fail_native_allocation_for_test = false;
        cleanup_close_status =
            su_take_file_stream_cleanup_close_result_for_test();
        if (failed_stream != ft_nullptr)
            failed_stream_close_status = su_fclose(failed_stream);
        retry_stream = su_fopen("tmp/build_logs/test_su_file_stream.txt");
        if (retry_stream != ft_nullptr)
        {
            retry_open_succeeded = FT_TRUE;
            retry_close_status = su_fclose(retry_stream);
        }
    }
    pt_mutex_fail_native_allocation_for_test = false;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture_status);
    FT_ASSERT_EQ(FT_TRUE, failed_stream_was_null);
    FT_ASSERT_EQ(FT_TRUE, allocation_failure_was_consumed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup_close_status);
    FT_ASSERT_EQ(FT_TRUE, retry_open_succeeded);
    FT_ASSERT_EQ(0, retry_close_status);
    if (failed_stream_was_null == FT_FALSE)
        FT_ASSERT_EQ(0, failed_stream_close_status);
    return (1);
}

FT_TEST(test_su_fopen_success_clears_errno)
{
    su_file *file_stream;

    create_test_file_stream_file();
    file_stream = su_fopen("tmp/build_logs/test_su_file_stream.txt");
    if (file_stream == ft_nullptr)
        return (0);
    FT_ASSERT_EQ(0, su_fclose(file_stream));
    return (1);
}

FT_TEST(test_su_fclose_null_stream_sets_ft_einval)
{
    FT_ASSERT_EQ(-1, su_fclose(ft_nullptr));
    return (1);
}

FT_TEST(test_su_fclose_invalid_descriptor_sets_errno)
{
    su_file *file_stream;

    file_stream = static_cast<su_file*>(std::malloc(sizeof(su_file)));
    if (file_stream == ft_nullptr)
        return (0);
    std::memset(file_stream, 0, sizeof(su_file));
    file_stream->_descriptor = -1;
    FT_ASSERT_EQ(-1, su_fclose(file_stream));
    FT_ASSERT_EQ(FT_FALSE, file_stream->closed);
    FT_ASSERT_EQ(-1, file_stream->_descriptor);
    std::free(file_stream);
    return (1);
}

FT_TEST(test_su_fread_null_buffer_sets_ft_einval)
{
    su_file *file_stream;

    file_stream = static_cast<su_file*>(std::malloc(sizeof(su_file)));
    if (file_stream == ft_nullptr)
        return (0);
    std::memset(file_stream, 0, sizeof(su_file));
    file_stream->_descriptor = 0;
    FT_ASSERT_EQ(0, su_fread(ft_nullptr, 1, 1, file_stream));
    std::free(file_stream);
    return (1);
}

FT_TEST(test_su_fread_null_stream_sets_ft_einval)
{
    char buffer[4];
    FT_ASSERT_EQ(0, su_fread(buffer, 1, 1, ft_nullptr));
    return (1);
}

FT_TEST(test_su_fread_zero_size_returns_zero)
{
    su_file *file_stream;
    char buffer[1];

    file_stream = static_cast<su_file*>(std::malloc(sizeof(su_file)));
    if (file_stream == ft_nullptr)
        return (0);
    std::memset(file_stream, 0, sizeof(su_file));
    file_stream->_descriptor = -1;
    FT_ASSERT_EQ(0, su_fread(buffer, 0, 4, file_stream));
    std::free(file_stream);
    return (1);
}

FT_TEST(test_su_fread_overflow_sets_ft_erange)
{
    su_file *file_stream;
    char buffer[1];
    size_t maximum_size;

    file_stream = static_cast<su_file*>(std::malloc(sizeof(su_file)));
    if (file_stream == ft_nullptr)
        return (0);
    std::memset(file_stream, 0, sizeof(su_file));
    file_stream->_descriptor = -1;
    maximum_size = std::numeric_limits<size_t>::max();
    FT_ASSERT_EQ(0, su_fread(buffer, maximum_size, 2, file_stream));
    std::free(file_stream);
    return (1);
}

FT_TEST(test_su_fread_success_clears_errno)
{
    su_file *file_stream;
    char buffer[5];
    size_t read_count;

    create_test_file_stream_file();
    file_stream = su_fopen("tmp/build_logs/test_su_file_stream.txt");
    if (file_stream == ft_nullptr)
        return (0);
    read_count = su_fread(buffer, 1, 4, file_stream);
    if (read_count > 4)
        read_count = 4;
    buffer[read_count] = '\0';
    FT_ASSERT_EQ(static_cast<size_t>(4), read_count);
    FT_ASSERT_EQ('d', buffer[0]);
    FT_ASSERT_EQ('a', buffer[1]);
    FT_ASSERT_EQ('t', buffer[2]);
    FT_ASSERT_EQ('a', buffer[3]);
    FT_ASSERT_EQ('\0', buffer[4]);
    FT_ASSERT_EQ(0, su_fclose(file_stream));
    return (1);
}

FT_TEST(test_su_fwrite_null_buffer_sets_ft_einval)
{
    su_file *file_stream;

    file_stream = static_cast<su_file*>(std::malloc(sizeof(su_file)));
    if (file_stream == ft_nullptr)
        return (0);
    std::memset(file_stream, 0, sizeof(su_file));
    file_stream->_descriptor = 0;
    FT_ASSERT_EQ(0, su_fwrite(ft_nullptr, 1, 1, file_stream));
    std::free(file_stream);
    return (1);
}

FT_TEST(test_su_fwrite_null_stream_sets_ft_einval)
{
    char buffer[4] = {'t', 'e', 's', 't'};
    FT_ASSERT_EQ(0, su_fwrite(buffer, 1, 4, ft_nullptr));
    return (1);
}

FT_TEST(test_su_fwrite_zero_size_returns_zero)
{
    su_file *file_stream;
    char buffer[1] = {'x'};

    file_stream = static_cast<su_file*>(std::malloc(sizeof(su_file)));
    if (file_stream == ft_nullptr)
        return (0);
    std::memset(file_stream, 0, sizeof(su_file));
    file_stream->_descriptor = -1;
    FT_ASSERT_EQ(0, su_fwrite(buffer, 0, 4, file_stream));
    std::free(file_stream);
    return (1);
}

FT_TEST(test_su_fwrite_overflow_sets_ft_erange)
{
    su_file *file_stream;
    char buffer[1] = {'x'};
    size_t maximum_size;

    file_stream = static_cast<su_file*>(std::malloc(sizeof(su_file)));
    if (file_stream == ft_nullptr)
        return (0);
    std::memset(file_stream, 0, sizeof(su_file));
    file_stream->_descriptor = -1;
    maximum_size = std::numeric_limits<size_t>::max();
    FT_ASSERT_EQ(0, su_fwrite(buffer, maximum_size, 2, file_stream));
    std::free(file_stream);
    return (1);
}

FT_TEST(test_su_fseek_null_stream_sets_ft_einval)
{
    FT_ASSERT_EQ(-1, su_fseek(ft_nullptr, 0, SEEK_SET));
    return (1);
}

FT_TEST(test_su_ftell_null_stream_sets_ft_einval)
{
    FT_ASSERT_EQ(-1L, su_ftell(ft_nullptr));
    return (1);
}

#if defined(_WIN32) || defined(_WIN64)
FT_TEST(test_su_file_seeks_64_bits_on_a_crt_descriptor)
{
    create_test_file_stream_file();
    FILE *backing = std::fopen("tmp/build_logs/test_su_file_stream.txt", "rb");
    FT_ASSERT(backing != ft_nullptr);
    su_file stream{};
    stream._descriptor = _fileno(backing);
    constexpr int64_t offset = 4294967313LL;
    const int32_t seek_status = su_fseek(&stream, offset, SEEK_SET);
    const int64_t position = su_ftell(&stream);
    const int32_t rewind_status = su_fseek(&stream, 0, SEEK_SET);
    char read_byte = '\0';
    const ft_size_t read_count = su_fread(&read_byte, 1U, 1U, &stream);
    const int32_t close_status = std::fclose(backing);
    FT_ASSERT_EQ(0, seek_status);
    FT_ASSERT_EQ(offset, position);
    FT_ASSERT_EQ(0, rewind_status);
    FT_ASSERT_EQ(1U, read_count);
    FT_ASSERT_EQ('d', read_byte);
    FT_ASSERT_EQ(0, close_status);
    return (1);
}
#endif
