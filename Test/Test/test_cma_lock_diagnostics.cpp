#include "../test_internal.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/CMA/cma_lock_diagnostics.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <atomic>

struct s_cma_diagnostic_test_state
{
    std::atomic<ft_bool> starting;
    int32_t result;
};

static void *cma_diagnostic_waiter(void *argument)
{
    s_cma_diagnostic_test_state *state;
    ft_bool lock_acquired;

    state = static_cast<s_cma_diagnostic_test_state *>(argument);
    lock_acquired = FT_FALSE;
    cma_set_lock_diagnostic_thread_name("test-waiter");
    state->starting.store(FT_TRUE);
    state->result = cma_lock_allocator_arena(&lock_acquired);
    if (state->result == FT_ERR_SUCCESS)
        state->result = cma_unlock_allocator(lock_acquired);
    return (ft_nullptr);
}

FT_TEST(test_cma_diagnostics_match_slow_wait_to_overlapping_hold)
{
    cma_lock_diagnostic samples[128];
    s_cma_diagnostic_test_state state = {FT_FALSE, FT_ERR_INVALID_STATE};
    pthread_t waiter;
    ft_bool lock_acquired = FT_FALSE;
    ft_bool matched = FT_FALSE;
    int32_t create_error = FT_ERR_INVALID_STATE;
    int32_t join_error = FT_ERR_INVALID_STATE;
    int32_t unlock_error = FT_ERR_INVALID_STATE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_enable_thread_safety());
    (void)cma_drain_lock_diagnostics(samples, 128U);
    cma_set_lock_diagnostic_thread_name("test-holder");
    cma_set_lock_diagnostics(FT_TRUE);
    const int32_t lock_error = cma_lock_allocator_arena(&lock_acquired);
    if (lock_error == FT_ERR_SUCCESS)
    {
        create_error = pthread_create(&waiter, ft_nullptr,
            cma_diagnostic_waiter, &state);
        if (create_error == 0)
        {
            while (state.starting.load() == FT_FALSE)
                (void)pt_thread_sleep(1);
            (void)pt_thread_sleep(40);
        }
        unlock_error = cma_unlock_allocator(lock_acquired);
    }
    if (create_error == 0)
        join_error = pt_thread_join(waiter, ft_nullptr);
    cma_set_lock_diagnostics(FT_FALSE);
    cma_set_lock_diagnostic_thread_name(nullptr);
    const ft_size_t count = cma_drain_lock_diagnostics(samples, 128U);
    ft_size_t index = 0U;

    while (index < count)
    {
        const cma_lock_diagnostic &sample = samples[index];
        if (sample.wait_nanoseconds >= 4000000U
            && sample.owner_hold_nanoseconds >= 4000000U
            && sample.waiting_thread != sample.owner_thread
            && ft_strcmp(sample.waiting_name, "test-waiter") == 0
            && ft_strcmp(sample.owner_name, "test-holder") == 0)
            matched = FT_TRUE;
        index += 1U;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lock_error);
    FT_ASSERT_EQ(0, create_error);
    FT_ASSERT_EQ(0, join_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unlock_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.result);
    FT_ASSERT_EQ(FT_TRUE, matched);
    FT_ASSERT_EQ(0U, cma_drain_lock_diagnostics(samples, 128U));
    return (1);
}
