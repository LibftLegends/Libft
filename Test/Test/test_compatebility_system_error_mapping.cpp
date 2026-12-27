#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cerrno>
#include <cinttypes>
#include <cstdio>
#include <thread>

FT_TEST(test_cmp_system_error_mapping_preserves_success_and_fallback)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_map_system_error_to_ft(0));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, cmp_map_system_error_to_ft(EACCES));
    FT_ASSERT_EQ(29000 + ERRNO_OFFSET, cmp_map_system_error_to_ft(29000));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, cmp_map_system_error_to_ft(FT_INT32_MAX));
    return (1);
}

FT_TEST(test_cmp_service_pid_line_preserves_output_and_truncation)
{
    char expected[32];
    char output[32];
    const int32_t expected_count = std::snprintf(expected, sizeof(expected), "%" PRIu64 "\n",
        cmp_get_process_id());
    FT_ASSERT(expected_count > 1);
    const ft_size_t expected_length = static_cast<ft_size_t>(expected_count);
    ft_size_t actual_length = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_service_format_pid_line(output, expected_length + 1U, &actual_length));
    FT_ASSERT_EQ(expected_length, actual_length);
    FT_ASSERT_EQ(0, ft_strcmp(output, expected));

    actual_length = 99U;
    output[expected_length] = '?';
    FT_ASSERT_EQ(FT_ERR_IO, cmp_service_format_pid_line(output, expected_length, &actual_length));
    FT_ASSERT_EQ(99U, actual_length);
    FT_ASSERT_EQ(0, ft_memcmp(output, expected, expected_length - 1U));
    FT_ASSERT_EQ('\0', output[expected_length - 1U]);
    FT_ASSERT_EQ('?', output[expected_length]);
    FT_ASSERT_EQ(FT_ERR_IO, cmp_service_format_pid_line(output, 1, ft_nullptr));
    FT_ASSERT_EQ('\0', output[0]);
    // CSV-S01
    output[0] = '!';
    actual_length = 117U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_service_format_pid_line(output, 0, &actual_length));
    FT_ASSERT_EQ('!', output[0]);
    FT_ASSERT_EQ(117U, actual_length);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_service_format_pid_line(ft_nullptr, 32, &actual_length));
    return (1);
}

#if defined(_WIN32) || defined(_WIN64)
FT_TEST(test_cmp_windows_system_error_mapping_converts_each_range)
{
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cmp_map_system_error_to_ft(ERROR_PATH_NOT_FOUND));
    FT_ASSERT_EQ(FT_ERR_INVALID_PATH, cmp_map_system_error_to_ft(ERROR_INVALID_NAME));
    FT_ASSERT_EQ(FT_ERR_FULL, cmp_map_system_error_to_ft(ERROR_NO_SYSTEM_RESOURCES));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cmp_map_system_error_to_ft(WSAEWOULDBLOCK));
    FT_ASSERT_EQ(FT_ERR_IO, cmp_map_system_error_to_ft(WSAEDISCON));
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_AGAIN, cmp_map_system_error_to_ft(WSATRY_AGAIN));
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_NO_NAME, cmp_map_system_error_to_ft(WSANO_DATA));
    return (1);
}

FT_TEST(test_cmp_windows_system_error_messages_survive_another_threads_lookup)
{
    const char *original = cmp_system_strerror(ERROR_FILE_NOT_FOUND + ERRNO_OFFSET);
    FT_ASSERT(original != ft_nullptr);
    const ft_size_t length = ft_strlen_size_t(original);
    char saved[512];
    FT_ASSERT(length < sizeof(saved));
    (void)ft_memcpy(saved, original, length + 1U);
    ft_bool different_message = FT_FALSE;
    std::thread worker([&]()
    {
        const char *other = cmp_system_strerror(ERROR_ACCESS_DENIED + ERRNO_OFFSET);
        different_message = other != ft_nullptr && ft_strcmp(saved, other) != 0;
        return ;
    });
    worker.join();
    FT_ASSERT_EQ(FT_TRUE, different_message);
    FT_ASSERT_EQ(0, ft_strcmp(saved, original));
    return (1);
}
#else
FT_TEST(test_cmp_posix_system_error_mapping_preserves_aliases_and_fallback)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cmp_map_system_error_to_ft(EAGAIN));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cmp_map_system_error_to_ft(EWOULDBLOCK));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, cmp_map_system_error_to_ft(ENOTDIR));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, cmp_map_system_error_to_ft(EADDRINUSE));
    FT_ASSERT_EQ(FT_ERR_SOCKET_CONNECT_FAILED, cmp_map_system_error_to_ft(ECONNREFUSED));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_map_system_error_to_ft(ENOMEM));
    FT_ASSERT_EQ(5000 + ERRNO_OFFSET, cmp_map_system_error_to_ft(5000));
    return (1);
}
#endif
