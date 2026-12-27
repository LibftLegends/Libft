#include "../test_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Compatebility/compatebility_directory_test_hooks.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <fcntl.h>
#include "test_cmp_directory_fixture.hpp"
#include "test_filesystem_requests.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"

#if defined(_WIN32) || defined(_WIN64)

// CDR-01
FT_TEST(test_cmp_directory_contract_forward_slash)
{
    directory_probe p;
    FT_ASSERT(p.create());
    char path[80] = {};
    char expected[96] = {};
    std::snprintf(path, sizeof(path), "%s/", p.root);
    std::snprintf(expected, sizeof(expected), "%s*", path);
    p.stream = cmp_dir_open(path, &p.status);
    FT_ASSERT(p.stream && p.status == FT_ERR_SUCCESS);
    FT_ASSERT_EQ(1, p.opens);
    FT_ASSERT(std::strcmp(expected, p.pattern) == 0);
    return (1);
}

// CDR-02
FT_TEST(test_cmp_directory_contract_backslash)
{
    directory_probe p;
    FT_ASSERT(p.create());
    char path[80] = {};
    char expected[96] = {};
    std::snprintf(path, sizeof(path), "%s\\", p.root);
    std::snprintf(expected, sizeof(expected), "%s*", path);
    p.stream = cmp_dir_open(path, &p.status);
    FT_ASSERT(p.stream && p.status == FT_ERR_SUCCESS);
    FT_ASSERT_EQ(1, p.opens);
    FT_ASSERT(std::strcmp(expected, p.pattern) == 0);
    return (1);
}

// CDR-03
FT_TEST(test_cmp_directory_contract_zero_open_error)
{
    directory_probe p;
    FT_ASSERT(p.create());
    p.deny_open = FT_TRUE;
    p.failure = 0;
    path_requests requests;
    FT_ASSERT(requests.begin());
    p.stream = cmp_dir_open(p.root, &p.status);
    FT_ASSERT(requests.verify({std::strlen(p.root) + 3U}, 0U));
    FT_ASSERT_EQ(ft_nullptr, p.stream);
    FT_ASSERT_EQ(1, p.opens);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, p.status);
    FT_ASSERT_EQ(0, p.closes);
    return (1);
}

// CDR-04
FT_TEST(test_cmp_directory_contract_stream_failure)
{
    directory_probe p;
    FT_ASSERT(p.create());
    path_requests requests;
    FT_ASSERT(requests.begin(2U));
    p.stream = cmp_dir_open(p.root, &p.status);
    FT_ASSERT(requests.verify({std::strlen(p.root) + 3U, sizeof(file_dir)}, 0U));
    FT_ASSERT_EQ(ft_nullptr, p.stream);
    FT_ASSERT_EQ(1, p.opens);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, p.status);
    FT_ASSERT_EQ(1, p.closes);
    FT_ASSERT(p.released);
    return (1);
}
#elif defined(__linux__)

// CDR-05
FT_TEST(test_cmp_directory_contract_buffer_failure)
{
    directory_probe p;
    FT_ASSERT(p.create());
    path_requests requests;
    FT_ASSERT(requests.begin(2U));
    p.stream = cmp_dir_open(p.root, &p.status);
    FT_ASSERT(requests.verify({sizeof(file_dir), 4096U}, 1U));
    FT_ASSERT_EQ(ft_nullptr, p.stream);
    FT_ASSERT_EQ(1, p.opens);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, p.status);
    FT_ASSERT_EQ(1, p.closes);
    FT_ASSERT(p.released);
    return (1);
}
#endif

// CDR-06
FT_TEST(test_cmp_directory_contract_mutex_failure)
{
    directory_probe p;
    FT_ASSERT(p.create());
    path_requests requests;
    FT_ASSERT(requests.begin());
    pt_mutex_fail_native_allocation_for_test = true;
    p.stream = cmp_dir_open(p.root, &p.status);
    const ft_bool consumed = !pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = false;
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT(requests.verify({std::strlen(p.root) + 3U, sizeof(file_dir)}, 0U));
#elif defined(__linux__)
    FT_ASSERT(requests.verify({sizeof(file_dir), 4096U}, 0U));
#else
    FT_ASSERT(requests.verify({sizeof(file_dir)}, 0U));
#endif
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(ft_nullptr, p.stream);
    FT_ASSERT_EQ(1, p.opens);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, p.status);
    FT_ASSERT_EQ(1, p.closes);
    FT_ASSERT(p.released);
    return (1);
}

// CDR-07
FT_TEST(test_cmp_directory_contract_denied)
{
    directory_probe p;
    FT_ASSERT(p.create());
    p.deny_open = FT_TRUE;
    p.stream = cmp_dir_open(p.root, &p.status);
    FT_ASSERT_EQ(ft_nullptr, p.stream);
    FT_ASSERT_EQ(1, p.opens);
    FT_ASSERT_EQ(0, p.closes);
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, p.status);
#else
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, p.status);
#endif
    return (1);
}

// CDR-08
FT_TEST(test_cmp_directory_contract_read_unset)
{
    directory_probe p;
    file_dir stream{};
    FT_ASSERT_EQ(ft_nullptr, cmp_dir_read(&stream, &p.status));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, p.status);
    FT_ASSERT_EQ(0, p.reads);
    FT_ASSERT_EQ(0, p.closes);
    return (1);
}

// CDR-09
FT_TEST(test_cmp_directory_contract_read_closed)
{
    directory_probe p;
    file_dir stream{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mutex.initialize());
    stream.mutex_initialised = FT_TRUE;
    stream.closed = FT_TRUE;
    FT_ASSERT_EQ(ft_nullptr, cmp_dir_read(&stream, &p.status));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, p.status);
    FT_ASSERT_EQ(0, p.reads);
    FT_ASSERT_EQ(0, p.closes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mutex.destroy());
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CDR-10
FT_TEST(test_cmp_directory_contract_cached)
{
    directory_probe p;
    FT_ASSERT(p.start());
    FT_ASSERT(p.read_name("first.bin"));
    FT_ASSERT_EQ(0, p.reads);
    return (1);
}

// CDR-11
FT_TEST(test_cmp_directory_contract_next_denied)
{
    directory_probe p;
    FT_ASSERT(p.start());
    FT_ASSERT(p.read_name("first.bin"));
    FT_ASSERT_EQ(ft_nullptr, cmp_dir_read(p.stream, &p.status));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, p.status);
    FT_ASSERT_EQ(1, p.reads);
    return (1);
}

// CDR-12
FT_TEST(test_cmp_directory_contract_next_zero)
{
    directory_probe p;
    FT_ASSERT(p.start());
    FT_ASSERT(p.read_name("first.bin"));
    p.failure = 0;
    FT_ASSERT_EQ(ft_nullptr, cmp_dir_read(p.stream, &p.status));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, p.status);
    FT_ASSERT_EQ(1, p.reads);
    return (1);
}
#elif defined(__linux__)

// CDR-13
FT_TEST(test_cmp_directory_contract_batch)
{
    directory_probe p;
    FT_ASSERT(p.start());
    FT_ASSERT(p.read_name("first.bin"));
    FT_ASSERT(p.read_name("second.bin"));
    FT_ASSERT_EQ(1, p.reads);
    return (1);
}

// CDR-14
FT_TEST(test_cmp_directory_contract_retry)
{
    directory_probe p;
    FT_ASSERT(p.start());
    p.deny_read = FT_TRUE;
    FT_ASSERT_EQ(ft_nullptr, cmp_dir_read(p.stream, &p.status));
    FT_ASSERT_EQ(FT_ERR_IO, p.status);
    FT_ASSERT_EQ(1, p.reads);
    p.deny_read = FT_FALSE;
    FT_ASSERT(p.read_name("first.bin"));
    FT_ASSERT_EQ(2, p.reads);
    return (1);
}

// CDR-15
FT_TEST(test_cmp_directory_contract_exhausted)
{
    directory_probe p;
    FT_ASSERT(p.start());
    FT_ASSERT(p.read_name("first.bin"));
    FT_ASSERT(p.read_name("second.bin"));
    FT_ASSERT_EQ(1, p.reads);
    p.status = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(ft_nullptr, cmp_dir_read(p.stream, &p.status));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, p.status);
    FT_ASSERT_EQ(2, p.reads);
    return (1);
}
#else

// CDR-16
FT_TEST(test_cmp_directory_contract_readdir_error)
{
    directory_probe p;
    FT_ASSERT(p.start());
    p.deny_read = FT_TRUE;
    FT_ASSERT_EQ(ft_nullptr, cmp_dir_read(p.stream, &p.status));
    FT_ASSERT_EQ(FT_ERR_IO, p.status);
    FT_ASSERT_EQ(1, p.reads);
    return (1);
}
#endif

// CDR-17
FT_TEST(test_cmp_directory_contract_null_close)
{
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_dir_close(ft_nullptr, &detail));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, detail);
    return (1);
}

// CDR-18
FT_TEST(test_cmp_directory_contract_close_unset)
{
    directory_probe p;
    file_dir stream{};
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cmp_dir_close(&stream, &p.status));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, p.status);
    FT_ASSERT_EQ(0, p.reads);
    FT_ASSERT_EQ(0, p.closes);
    return (1);
}

// CDR-19
FT_TEST(test_cmp_directory_contract_close_closed)
{
    directory_probe p;
    file_dir stream{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mutex.initialize());
    stream.mutex_initialised = FT_TRUE;
    stream.closed = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, cmp_dir_close(&stream, &p.status));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, p.status);
    FT_ASSERT_EQ(0, p.reads);
    FT_ASSERT_EQ(0, p.closes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mutex.destroy());
    return (1);
}

// CDR-20
FT_TEST(test_cmp_directory_contract_optional_exists)
{
    filesystem_fixture p;
    FT_ASSERT(p.create());
    int32_t detail = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_directory_exists(p.root, ft_nullptr, &detail));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detail);
    return (1);
}
