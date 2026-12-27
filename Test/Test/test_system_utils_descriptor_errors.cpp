#include "../test_internal.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/Basic/limits.hpp"
#include <cstdio>
#include <fcntl.h>
#include <cstdint>
#include <limits>
#if defined(_WIN32) || defined(_WIN64)
# include <process.h>
#else
# include <unistd.h>
#endif

namespace
{
struct descriptor_fixture
{
    char path[96] = {};
    int32_t descriptor = -1;
    ft_bool owned = FT_FALSE;

    ft_bool prepare(void)
    {
#if defined(_WIN32) || defined(_WIN64)
        const int32_t pid = _getpid();
#else
        const int32_t pid = getpid();
#endif
        std::snprintf(path, sizeof(path), "libft_io_error_%d.tmp", pid);
        descriptor = su_open(path, O_CREAT | O_EXCL | O_RDWR, 0600);
        if (descriptor < 0)
            return (FT_FALSE);
        owned = FT_TRUE;
        return (su_write(descriptor, "abc", 3U) == 3
            && su_lseek(descriptor, 0, SEEK_SET) == 0);
    }

    ft_bool unchanged(void)
    {
        char bytes[4] = {};
        return (su_lseek(descriptor, 0, SEEK_CUR) == 0
            && su_read(descriptor, bytes, 4U) == 3
            && ft_strcmp(bytes, "abc") == 0);
    }

    int32_t release(void)
    {
        const int32_t saved = descriptor;
        descriptor = -1;
        return (su_close(saved));
    }

    ~descriptor_fixture()
    {
        if (descriptor >= 0)
            (void)release();
        if (owned)
            (void)std::remove(path);
    }
};
}

// IO-M01
FT_TEST(test_system_utils_descriptor_read_null_error)
{
    descriptor_fixture fixture;
    FT_ASSERT(fixture.prepare());
    char sentinel = '!';
    FT_ASSERT_EQ(-1, su_read_with_error(fixture.descriptor, &sentinel,
        1U, ft_nullptr));
    FT_ASSERT_EQ('!', sentinel);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// IO-M02
FT_TEST(test_system_utils_descriptor_read_null_buffer)
{
    descriptor_fixture fixture;
    FT_ASSERT(fixture.prepare());
    int32_t error = FT_ERR_INVALID_STATE;
    FT_ASSERT_EQ(-1, su_read_with_error(fixture.descriptor, ft_nullptr,
        1U, &error));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// IO-M23
FT_TEST(test_system_utils_descriptor_read_above_limit)
{
    descriptor_fixture fixture;
    FT_ASSERT(fixture.prepare());
    int32_t error = FT_ERR_INVALID_STATE;
    char sentinel[] = "!!!";
#if defined(_WIN32) || defined(_WIN64)
    const ft_size_t limit = static_cast<ft_size_t>(FT_INT32_MAX);
#else
    const ft_size_t limit = static_cast<ft_size_t>(std::numeric_limits<ssize_t>::max());
#endif
    FT_ASSERT_EQ(-1, su_read_with_error(fixture.descriptor, sentinel, limit + 1U, &error));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, error);
    FT_ASSERT_EQ(0, ft_strcmp(sentinel, "!!!"));
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// IO-M03
FT_TEST(test_system_utils_descriptor_write_readonly)
{
    descriptor_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, fixture.release());
    fixture.descriptor = su_open(fixture.path, O_RDONLY);
    FT_ASSERT(fixture.descriptor >= 0);
    int32_t error = FT_ERR_INVALID_STATE;
    FT_ASSERT_EQ(-1, su_write_with_error(fixture.descriptor, "X",
        1U, &error));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, error);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// IO-M04
FT_TEST(test_system_utils_descriptor_write_null_error)
{
    descriptor_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(-1, su_write_with_error(fixture.descriptor, "X",
        1U, ft_nullptr));
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// IO-M24
FT_TEST(test_system_utils_descriptor_write_null_buffer)
{
    descriptor_fixture fixture;
    FT_ASSERT(fixture.prepare());
    int32_t error = FT_ERR_INVALID_STATE;
    FT_ASSERT_EQ(-1, su_write_with_error(fixture.descriptor, ft_nullptr,
        1U, &error));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT(fixture.unchanged());
    return (1);
}
#if SIZE_MAX > INT64_MAX

// IO-M25
FT_TEST(test_system_utils_descriptor_write_above_limit)
{
    descriptor_fixture fixture;
    FT_ASSERT(fixture.prepare());
    int32_t error = FT_ERR_INVALID_STATE;
    FT_ASSERT_EQ(-1, su_write_with_error(fixture.descriptor, "X",
        static_cast<ft_size_t>(INT64_MAX) + 1U, &error));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, error);
    FT_ASSERT(fixture.unchanged());
    return (1);
}
#endif

// IO-M30
FT_TEST(test_system_utils_descriptor_write_zero)
{
    descriptor_fixture fixture;
    FT_ASSERT(fixture.prepare());
    int32_t error = FT_ERR_INVALID_STATE;
    FT_ASSERT_EQ(0, su_write_with_error(fixture.descriptor, "X",
        0U, &error));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// IO-M05
FT_TEST(test_system_utils_descriptor_open_null_error)
{
    descriptor_fixture fixture;
    FT_ASSERT(fixture.prepare());
    int32_t descriptor = 42;
    const int32_t result = su_open_with_error(fixture.path, O_WRONLY | O_TRUNC,
        0600, &descriptor, ft_nullptr);
    if (descriptor >= 0 && result == FT_ERR_SUCCESS)
        (void)su_close(descriptor);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(-1, descriptor);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// IO-M27
FT_TEST(test_system_utils_descriptor_open_null)
{
    int32_t descriptor = 42;
    int32_t error = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, su_open_with_error(ft_nullptr, O_RDONLY,
        0, &descriptor, &error));
    FT_ASSERT_EQ(-1, descriptor);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    return (1);
}

// IO-M28
FT_TEST(test_system_utils_descriptor_open_empty)
{
    int32_t descriptor = 42;
    int32_t error = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_INVALID_PATH, su_open_with_error("", O_RDONLY,
        0, &descriptor, &error));
    FT_ASSERT_EQ(-1, descriptor);
    FT_ASSERT_EQ(FT_ERR_INVALID_PATH, error);
    return (1);
}

// IO-M29
FT_TEST(test_system_utils_descriptor_open_success)
{
    descriptor_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(0, fixture.release());
    int32_t error = FT_ERR_INVALID_STATE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_open_with_error(fixture.path, O_RDONLY,
        0, &fixture.descriptor, &error));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error);
    FT_ASSERT(fixture.descriptor >= 0);
    FT_ASSERT(fixture.unchanged());
    FT_ASSERT_EQ(0, fixture.release());
    return (1);
}

// IO-S04
FT_TEST(test_system_utils_descriptor_repeated_close)
{
    descriptor_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const int32_t saved = fixture.descriptor;
    FT_ASSERT_EQ(0, fixture.release());
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, su_close(saved));
    return (1);
}
