#ifndef TEST_ENCODING_ALLOCATION_PROBE_HPP
# define TEST_ENCODING_ALLOCATION_PROBE_HPP
# include "../test_internal.hpp"
# include "../../Modules/Encoding/encoding_internal.hpp"
# include "../../Modules/System_utils/test_system_utils_runner.hpp"
# include "../../Modules/Basic/basic.hpp"
# include "test_cma_failure_injection.hpp"
# include <cstring>

struct encoding_probe
{
    test_cma_failure_controller memory{};
    inline static thread_local encoding_probe *current = ft_nullptr;
    decltype(memory.hooks.allocate) original = ft_nullptr;
    ft_size_t request = 0U;

    static void *capture(ft_size_t size, void *context)
    {
        current->request = size;
        return (current->original(size, context));
    }

    ft_bool begin()
    {
        if (test_cma_failure_controller_initialize(memory) != FT_ERR_SUCCESS
            || test_cma_failure_controller_begin(memory) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        current = this;
        original = memory.hooks.allocate;
        memory.hooks.allocate = capture;
        return (cma_set_backend(&memory.hooks) == FT_ERR_SUCCESS);
    }

    ft_bool released(ft_size_t attempts, ft_size_t bytes = 0U) const
    {
        return (memory.allocation_attempts == attempts && request == bytes
            && memory.reallocation_attempts == 0U && memory.aligned_allocation_attempts == 0U
            && memory.allocation_slots == 0U);
    }

    ~encoding_probe()
    {
        if (memory.active)
            (void)test_cma_failure_controller_end(memory);
        current = ft_nullptr;
    }
};

#endif
