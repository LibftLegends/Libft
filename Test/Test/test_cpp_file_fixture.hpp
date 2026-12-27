#pragma once
#include "../../Modules/CPP_class/class_ofstream.hpp"
#include "../../Modules/CPP_class/file_test_observer.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include <cerrno>

namespace
{
struct file_write_error
{
    static inline thread_local file_write_error *active = ft_nullptr;
    uint32_t calls = 0;
    int32_t descriptor = -1;
    ft_size_t size = 0;
    char bytes[32] = {};

    file_write_error()
    {
        active = this;
        su_set_write_syscall_hook([](int32_t fd, const void *data, ft_size_t count) -> int64_t {
            if (!active)
            {
                int64_t written = 0;
                if (cmp_write(fd, data, count, &written) != FT_ERR_SUCCESS)
                    return (-1);
                return (written);
            }
            ++active->calls;
            active->descriptor = fd;
            active->size = count;
            if (count && count <= sizeof(active->bytes))
                std::memcpy(active->bytes, data, count);
            errno = EIO;
            return (-1);
        });
    }

    ~file_write_error()
    {
        su_reset_write_syscall_hook();
        active = ft_nullptr;
    }
};
}
