#include "../test_internal.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstdio>
#include <cerrno>
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include <fcntl.h>

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static void cleanup_system_utils_additional_file(const char *path)
{
    if (path == ft_nullptr)
        return ;
    std::remove(path);
    return ;
}

static int create_system_utils_additional_file(const char *path)
{
    FILE *file_stream;

    file_stream = std::fopen(path, "w");
    if (file_stream == ft_nullptr)
        return (-1);
    std::fputs("system_utils\n", file_stream);
    std::fclose(file_stream);
    return (0);
}

FT_TEST(test_su_open_null_path_returns_negative)
{
    errno = 0;
    const int32_t descriptor = su_open(ft_nullptr);
    const int32_t error = cmp_get_last_open_error();
    FT_ASSERT_EQ(-1, descriptor);
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT_EQ(ERROR_INVALID_PARAMETER, error);
#else
    FT_ASSERT_EQ(EINVAL, error);
#endif
    return (1);
}

FT_TEST(test_su_open_with_flags_null_path_returns_negative)
{
    errno = 0;
    const int32_t descriptor = su_open(ft_nullptr, O_RDONLY);
    const int32_t error = cmp_get_last_open_error();
    FT_ASSERT_EQ(-1, descriptor);
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT_EQ(ERROR_INVALID_PARAMETER, error);
#else
    FT_ASSERT_EQ(EINVAL, error);
#endif
    return (1);
}

FT_TEST(test_su_open_with_mode_null_path_returns_negative)
{
    errno = 0;
    const int32_t descriptor = su_open(ft_nullptr, O_RDONLY, 0644);
    const int32_t error = cmp_get_last_open_error();
    FT_ASSERT_EQ(-1, descriptor);
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT_EQ(ERROR_INVALID_PARAMETER, error);
#else
    FT_ASSERT_EQ(EINVAL, error);
#endif
    return (1);
}

FT_TEST(test_su_close_invalid_descriptor_returns_negative)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, su_close(-1));
    return (1);
}

FT_TEST(test_su_write_zero_count_returns_zero)
{
    const char *buffer_data;

    buffer_data = "abc";
    FT_ASSERT_EQ(0, su_write(-1, buffer_data, 0));
    return (1);
}

FT_TEST(test_su_fopen_null_path_returns_null)
{
    FT_ASSERT_EQ(ft_nullptr, su_fopen(ft_nullptr));
    return (1);
}

FT_TEST(test_su_fopen_flags_null_path_returns_null)
{
    FT_ASSERT_EQ(ft_nullptr, su_fopen(ft_nullptr, O_RDONLY));
    return (1);
}

FT_TEST(test_su_fopen_mode_null_path_returns_null)
{
    FT_ASSERT_EQ(ft_nullptr, su_fopen(ft_nullptr, O_RDONLY, 0644));
    return (1);
}

FT_TEST(test_su_fclose_null_stream_returns_negative)
{
    FT_ASSERT_EQ(-1, su_fclose(ft_nullptr));
    return (1);
}

FT_TEST(test_su_fread_null_buffer_returns_zero)
{
    FT_ASSERT_EQ(0, su_fread(ft_nullptr, 1, 1, ft_nullptr));
    return (1);
}

FT_TEST(test_su_fread_null_stream_returns_zero)
{
    char buffer_data[4];

    FT_ASSERT_EQ(0, su_fread(buffer_data, 1, 1, ft_nullptr));
    return (1);
}

FT_TEST(test_su_fwrite_null_buffer_returns_zero)
{
    FT_ASSERT_EQ(0, su_fwrite(ft_nullptr, 1, 1, ft_nullptr));
    return (1);
}

FT_TEST(test_su_fwrite_null_stream_returns_zero)
{
    char buffer_data[4];

    buffer_data[0] = 'a';
    buffer_data[1] = 'b';
    buffer_data[2] = 'c';
    buffer_data[3] = '\0';
    FT_ASSERT_EQ(0, su_fwrite(buffer_data, 1, 3, ft_nullptr));
    return (1);
}

FT_TEST(test_su_fseek_null_stream_returns_negative)
{
    FT_ASSERT_EQ(-1, su_fseek(ft_nullptr, 0, SEEK_SET));
    return (1);
}

FT_TEST(test_su_ftell_null_stream_returns_negative)
{
    FT_ASSERT_EQ(-1L, su_ftell(ft_nullptr));
    return (1);
}

FT_TEST(test_su_copy_file_null_source_returns_negative)
{
    FT_ASSERT_EQ(-1, su_copy_file(ft_nullptr, "target.txt"));
    return (1);
}

FT_TEST(test_su_copy_file_null_destination_returns_negative)
{
    FT_ASSERT_EQ(-1, su_copy_file("source.txt", ft_nullptr));
    return (1);
}

FT_TEST(test_su_copy_directory_null_source_returns_negative)
{
    FT_ASSERT_EQ(-1, su_copy_directory_recursive(ft_nullptr, "destination"));
    return (1);
}

FT_TEST(test_su_copy_directory_null_destination_returns_negative)
{
    FT_ASSERT_EQ(-1, su_copy_directory_recursive("source", ft_nullptr));
    return (1);
}

FT_TEST(test_su_inspect_permissions_null_path_returns_negative)
{
    mode_t permissions;

    permissions = 0;
    FT_ASSERT_EQ(-1, su_inspect_permissions(ft_nullptr, &permissions));
    return (1);
}

FT_TEST(test_su_inspect_permissions_null_output_returns_negative)
{
    FT_ASSERT_EQ(-1, su_inspect_permissions("any_path", ft_nullptr));
    return (1);
}

FT_TEST(test_su_chmod_null_path_returns_negative)
{
    FT_ASSERT_EQ(-1, su_chmod(ft_nullptr, 6, 4, 4));
    return (1);
}

FT_TEST(test_su_chmod_invalid_owner_permissions_returns_negative)
{
    FT_ASSERT_EQ(-1, su_chmod("any_path", -1, 4, 4));
    return (1);
}

FT_TEST(test_su_chmod_invalid_group_permissions_returns_negative)
{
    FT_ASSERT_EQ(-1, su_chmod("any_path", 6, 9, 4));
    return (1);
}

FT_TEST(test_su_chmod_invalid_other_permissions_returns_negative)
{
    FT_ASSERT_EQ(-1, su_chmod("any_path", 6, 4, 10));
    return (1);
}

FT_TEST(test_su_get_home_directory_returns_value)
{
    char *home_directory;

    home_directory = su_get_home_directory();
    FT_ASSERT(home_directory == ft_nullptr || home_directory[0] != '\0');
    return (1);
}

FT_TEST(test_su_chmod_valid_file_returns_zero)
{
    const char *path;

    path = "system_utils_additional_permissions.txt";
    cleanup_system_utils_additional_file(path);
    FT_ASSERT_EQ(0, create_system_utils_additional_file(path));
    FT_ASSERT_EQ(0, su_chmod(path, 6, 4, 4));
    cleanup_system_utils_additional_file(path);
    return (1);
}

FT_TEST(test_system_utils_test_runner_capacity_grows)
{
    int32_t initial_count;
    int32_t initial_capacity;
    int32_t required_capacity;

    initial_count = ft_test_runner_registered_count();
    initial_capacity = ft_test_runner_registered_capacity();
    required_capacity = initial_capacity + 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        ft_test_runner_reserve_capacity(required_capacity));
    FT_ASSERT(ft_test_runner_registered_capacity() >= required_capacity);
    FT_ASSERT_EQ(initial_count, ft_test_runner_registered_count());
    return (1);
}
