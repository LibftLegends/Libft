#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include <fcntl.h>
#include <limits>

namespace
{
struct write_probe : filesystem_fixture
{
    inline static thread_local write_probe *active = ft_nullptr;
    int32_t descriptor = -1;
    int32_t calls = 0;
    int64_t count = 97;
    ft_bool fail = FT_FALSE;
    ft_bool valid = FT_TRUE;

    static int64_t step(int32_t fd, const void *buffer, ft_size_t size)
    {
        ++active->calls;
        active->valid = active->valid && fd == active->descriptor && fd >= 0
            && size == 5U && buffer && std::memcmp(buffer, "hello", 5U) == 0;
        if (!active->valid || active->fail)
        {
            errno = EBADF;
            return (-1);
        }
        int64_t bytes = 0;
        if (cmp_write(fd, buffer, size, &bytes) != FT_ERR_SUCCESS)
            return (-1);
        return (bytes);
    }

    ft_bool prepare()
    {
        if (!create())
            return (FT_FALSE);
        descriptor = cmp_open(leaf, O_CREAT | O_EXCL | O_WRONLY);
        return (descriptor >= 0);
    }

    int32_t write_to(int32_t fd, const char *buffer, ft_size_t size, int64_t *out)
    {
        active = this;
        su_set_write_syscall_hook(step);
        const int32_t status = cmp_su_write(fd, buffer, size, out);
        su_reset_write_syscall_hook();
        active = ft_nullptr;
        return (status);
    }

    ~write_probe()
    {
        if (descriptor >= 0)
            cmp_close(descriptor);
    }
};
}

// CTI-24
FT_TEST(test_cmp_terminal_contract_write_null)
{
    write_probe p;
    FT_ASSERT(p.prepare());
    const int32_t status = p.write_to(p.descriptor, ft_nullptr, 1U, &p.count);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(0, p.count);
    FT_ASSERT_EQ(0, p.calls);
    FT_ASSERT(p.exact(""));
    return (1);
}

// CTI-25
FT_TEST(test_cmp_terminal_contract_write_range)
{
    write_probe p;
    FT_ASSERT(p.prepare());
    const int32_t status = p.write_to(p.descriptor, "x", std::numeric_limits<ft_size_t>::max(), &p.count);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, status);
    FT_ASSERT_EQ(0, p.count);
    FT_ASSERT_EQ(0, p.calls);
    FT_ASSERT(p.exact(""));
    return (1);
}

// CTI-26
FT_TEST(test_cmp_terminal_contract_write_bad_descriptor)
{
    write_probe p;
    FT_ASSERT(p.prepare());
    const int32_t status = p.write_to(-1, "x", 1U, &p.count);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(0, p.count);
    FT_ASSERT_EQ(0, p.calls);
    FT_ASSERT(p.exact(""));
    return (1);
}

// CTI-30
FT_TEST(test_cmp_terminal_contract_write_empty)
{
    write_probe p;
    FT_ASSERT(p.prepare());
    const int32_t status = p.write_to(p.descriptor, ft_nullptr, 0U, &p.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, p.count);
    FT_ASSERT_EQ(0, p.calls);
    FT_ASSERT(p.exact(""));
    return (1);
}

// CTI-27
FT_TEST(test_cmp_terminal_contract_write_failure)
{
    write_probe p;
    FT_ASSERT(p.prepare());
    p.fail = FT_TRUE;
    const int32_t status = p.write_to(p.descriptor, "hello", 5U, &p.count);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EBADF), status);
    FT_ASSERT_EQ(0, p.count);
    FT_ASSERT(p.valid && p.calls == 1);
    FT_ASSERT(p.exact(""));
    return (1);
}

// CTI-28
FT_TEST(test_cmp_terminal_contract_write_success)
{
    write_probe p;
    FT_ASSERT(p.prepare());
    const int32_t status = p.write_to(p.descriptor, "hello", 5U, &p.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(p.valid && p.calls == 1);
    FT_ASSERT(p.exact("hello"));
    FT_ASSERT_EQ(5, p.count);
    return (1);
}

// CTI-29
FT_TEST(test_cmp_terminal_contract_write_optional)
{
    write_probe p;
    FT_ASSERT(p.prepare());
    const int32_t status = p.write_to(p.descriptor, "hello", 5U, ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(p.valid && p.calls == 1);
    FT_ASSERT(p.exact("hello"));
    return (1);
}
