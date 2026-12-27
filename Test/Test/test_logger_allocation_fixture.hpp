#pragma once
#include "test_cma_failure_injection.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Logger/logger_internal.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"

namespace
{
struct logger_allocations
{
    test_cma_failure_controller control{};

    int32_t begin()
    {
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }

    int32_t deny(ft_size_t ordinal = 1U)
    {
        return (test_cma_failure_controller_fail_on_call(control,
            TEST_CMA_FAILURE_ALLOCATE, control.allocation_attempts + ordinal));
    }

    ~logger_allocations()
    {
        if (control.active)
            (void)test_cma_failure_controller_end(control);
    }
};
}
