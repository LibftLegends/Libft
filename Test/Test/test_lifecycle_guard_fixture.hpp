#ifndef TEST_LIFECYCLE_GUARD_FIXTURE_HPP
#define TEST_LIFECYCLE_GUARD_FIXTURE_HPP

#include "../test_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

// Keep the fixture in the test's stack frame across the Windows signal jump.
// Only the operation under test runs inside the abort callback.
template <typename Operation>
static int32_t test_guard_abort(Operation operation)
{
    static thread_local Operation *current_operation = ft_nullptr;

    current_operation = &operation;
    const int32_t result = test_expect_sigabrt_signal([]()
    {
        (*current_operation)();
        return ;
    });
    current_operation = ft_nullptr;
    return (result);
}

template <typename Owner>
static int32_t test_guard_destroy(Owner &owner)
{
    if (owner.initialize() != FT_ERR_SUCCESS)
        return (0);
    if (owner.destroy() != FT_ERR_SUCCESS)
        return (0);
    return (1);
}

#endif
