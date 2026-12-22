#include "../test_internal.hpp"
#include "test_scma_shared.hpp"
#include "../../Modules/SCMA/scma_internal.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#include <atomic>

struct s_scma_transition_state
{
    std::atomic<int32_t> ready;
    std::atomic<int32_t> release;
    std::atomic<int32_t> lock_result;
    std::atomic<int32_t> unlock_result;
};

static void *scma_transition_worker(void *argument)
{
    s_scma_transition_state *state;

    state = static_cast<s_scma_transition_state *>(argument);
    state->lock_result.store(scma_mutex_lock());
    if (state->lock_result.load() != FT_ERR_SUCCESS)
        return (ft_nullptr);
    state->ready.store(1);
    while (state->release.load() == 0)
        (void)pt_thread_sleep(1);
    state->unlock_result.store(scma_mutex_unlock());
    return (ft_nullptr);
}

static void *scma_disable_transition_worker(void *argument)
{
    int32_t *result = static_cast<int32_t *>(argument);

    *result = scma_disable_thread_safety_timed(2000U);
    return (ft_nullptr);
}

FT_TEST(test_scma_timed_transition_finishes_when_active_operation_releases)
{
    pthread_t transition_thread;
    ft_bool saw_transition = FT_FALSE;
    int32_t disable_error = FT_ERR_INVALID_STATE;
    int32_t join_error = FT_ERR_INVALID_STATE;
    uint32_t wait_count = 0U;

    scma_test_reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_enable_thread_safety_timed(1000U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_mutex_lock());
    const int32_t create_error = pthread_create(&transition_thread, ft_nullptr,
        scma_disable_transition_worker, &disable_error);
    if (create_error == 0)
    {
        while (wait_count < 1000U
            && scma_allocator_transition_pending_for_test() == FT_FALSE)
        {
            (void)pt_thread_sleep(1);
            wait_count++;
        }
        saw_transition = scma_allocator_transition_pending_for_test();
    }
    const int32_t unlock_error = scma_mutex_unlock();
    if (create_error == 0)
        join_error = pt_thread_join(transition_thread, ft_nullptr);
    const ft_bool enabled_after_transition = scma_is_thread_safe_enabled();
    const int32_t enable_error = scma_enable_thread_safety_timed(1000U);

    FT_ASSERT_EQ(0, create_error);
    FT_ASSERT_EQ(FT_TRUE, saw_transition);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unlock_error);
    FT_ASSERT_EQ(0, join_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, disable_error);
    FT_ASSERT_EQ(FT_FALSE, enabled_after_transition);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, enable_error);
    return (1);
}

FT_TEST(test_scma_timed_transition_returns_timeout_for_active_operation)
{
    s_scma_transition_state state;
    pthread_t worker_thread;
    int32_t wait_count;
    int32_t create_result;
    int32_t join_result;
    int32_t test_failed;
    const char *failure_expression;
    int32_t failure_line;
    ft_bool worker_created;

    scma_test_reset();
    state.ready.store(0);
    state.release.store(0);
    state.lock_result.store(FT_ERR_INVALID_STATE);
    state.unlock_result.store(FT_ERR_INVALID_STATE);
    test_failed = 0;
    failure_expression = ft_nullptr;
    failure_line = 0;
    worker_created = FT_FALSE;
    if (scma_enable_thread_safety_timed(100) != FT_ERR_SUCCESS)
    {
        test_failed = 1;
        failure_expression = "scma_enable_thread_safety_timed(100) == FT_ERR_SUCCESS";
        failure_line = __LINE__;
        goto cleanup;
    }
    create_result = pt_thread_create(&worker_thread, ft_nullptr,
        scma_transition_worker, &state);
    if (create_result != 0)
    {
        test_failed = 1;
        failure_expression = "create_result == 0";
        failure_line = __LINE__;
        goto cleanup;
    }
    worker_created = FT_TRUE;
    wait_count = 0;
    while (state.ready.load() == 0 && wait_count < 1000)
    {
        (void)pt_thread_sleep(1);
        wait_count++;
    }
    if (state.ready.load() != 1)
    {
        test_failed = 1;
        failure_expression = "state.ready.load() == 1";
        failure_line = __LINE__;
        goto cleanup;
    }
    if (state.lock_result.load() != FT_ERR_SUCCESS)
    {
        test_failed = 1;
        failure_expression = "state.lock_result.load() == FT_ERR_SUCCESS";
        failure_line = __LINE__;
        goto cleanup;
    }
    if (scma_disable_thread_safety_timed(5) != FT_ERR_TIMEOUT)
    {
        test_failed = 1;
        failure_expression = "scma_disable_thread_safety_timed(5) == FT_ERR_TIMEOUT";
        failure_line = __LINE__;
        goto cleanup;
    }
    if (scma_is_thread_safe_enabled() != FT_TRUE)
    {
        test_failed = 1;
        failure_expression = "scma_is_thread_safe_enabled() == FT_TRUE";
        failure_line = __LINE__;
        goto cleanup;
    }
cleanup:
    state.release.store(1);
    if (worker_created == FT_TRUE)
    {
        join_result = pt_thread_join(worker_thread, ft_nullptr);
        if (join_result != 0 && test_failed == 0)
        {
            test_failed = 1;
            failure_expression = "join_result == 0";
            failure_line = __LINE__;
        }
        if (join_result == 0 && state.unlock_result.load() != FT_ERR_SUCCESS
            && test_failed == 0)
        {
            test_failed = 1;
            failure_expression = "state.unlock_result.load() == FT_ERR_SUCCESS";
            failure_line = __LINE__;
        }
    }
    if (scma_disable_thread_safety_timed(100) != FT_ERR_SUCCESS
        && test_failed == 0)
    {
        test_failed = 1;
        failure_expression = "scma_disable_thread_safety_timed(100) == FT_ERR_SUCCESS";
        failure_line = __LINE__;
    }
    if (scma_is_thread_safe_enabled() != FT_FALSE && test_failed == 0)
    {
        test_failed = 1;
        failure_expression = "scma_is_thread_safe_enabled() == FT_FALSE";
        failure_line = __LINE__;
    }
    if (scma_enable_thread_safety_timed(100) != FT_ERR_SUCCESS
        && test_failed == 0)
    {
        test_failed = 1;
        failure_expression = "scma_enable_thread_safety_timed(100) == FT_ERR_SUCCESS";
        failure_line = __LINE__;
    }
    if (test_failed != 0)
    {
        ft_test_fail(failure_expression, __FILE__, failure_line);
        return (0);
    }
    return (1);
}

// SCMA-59d
FT_TEST(test_scma_try_disable_active_worker)
{
    s_scma_transition_state state;
    pthread_t worker;
    int32_t status = FT_ERR_INVALID_STATE;
    int32_t joined = FT_ERR_INVALID_STATE;

    scma_test_reset();
    const ft_bool initial = scma_is_thread_safe_enabled();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_enable_thread_safety_timed(1000U));
    state.ready.store(0);
    state.release.store(0);
    state.lock_result.store(FT_ERR_INVALID_STATE);
    state.unlock_result.store(FT_ERR_INVALID_STATE);
    const int32_t created = pthread_create(&worker, ft_nullptr,
        scma_transition_worker, &state);
    if (created == 0)
    {
        uint32_t attempts = 0;
        while (!state.ready.load() && attempts++ < 1000U)
            (void)pt_thread_sleep(1);
        if (state.ready.load())
            status = scma_try_set_thread_safety(FT_FALSE);
        state.release.store(1);
        joined = pthread_join(worker, ft_nullptr);
    }
    const ft_bool enabled = scma_is_thread_safe_enabled();
    const ft_bool pending = scma_allocator_transition_pending_for_test();
    const int32_t restored = scma_try_set_thread_safety(initial);
    FT_ASSERT_EQ(0, created);
    FT_ASSERT_EQ(0, joined);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.lock_result.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.unlock_result.load());
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, status);
    FT_ASSERT(enabled);
    FT_ASSERT(!pending);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    return (1);
}
