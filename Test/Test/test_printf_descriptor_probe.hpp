#ifndef TEST_PRINTF_DESCRIPTOR_PROBE_HPP
# define TEST_PRINTF_DESCRIPTOR_PROBE_HPP
#include "../test_internal.hpp"
#include "../../Modules/Printf/printf_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include <cstring>
#include <cerrno>

#include "test_cma_failure_injection.hpp"

struct descriptor_probe
{
    inline static thread_local descriptor_probe *current = ft_nullptr;
    char data[600] = {};
    char rejected[64] = {};
    ft_size_t used = 0U;
    ft_size_t rejected_length = 0U;
    uint32_t calls = 0U;
    uint32_t fail_on = 0U;

    static int64_t capture(int32_t, const void *bytes, ft_size_t size)
    {
        descriptor_probe &probe = *current;
        ++probe.calls;
        if (probe.calls == probe.fail_on || size > sizeof(probe.data) - probe.used)
        {
            probe.rejected_length = size;
            if (size <= sizeof(probe.rejected))
                std::memcpy(probe.rejected, bytes, size);
            errno = EIO;
            return (-1);
        }
        std::memcpy(probe.data + probe.used, bytes, size);
        probe.used += size;
        return (static_cast<int64_t>(size));
    }

    descriptor_probe()
    {
        current = this;
        su_set_write_syscall_hook(capture);
    }

    ~descriptor_probe()
    {
        su_set_write_syscall_hook(ft_nullptr);
        current = ft_nullptr;
    }

    ft_bool matches(const char *text, ft_size_t length) const
    {
        return (used == length && std::memcmp(data, text, length) == 0);
    }
};

struct printf_allocator
{
    test_cma_failure_controller memory{};

    ft_bool begin()
    {
        return (test_cma_failure_controller_initialize(memory) == FT_ERR_SUCCESS
            && test_cma_failure_controller_begin(memory) == FT_ERR_SUCCESS);
    }

    ~printf_allocator()
    {
        if (memory.active)
            (void)test_cma_failure_controller_end(memory);
    }
};

#endif
