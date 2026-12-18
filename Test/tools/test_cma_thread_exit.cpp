#include "../test_internal.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

static void *exit_with_allocator_operation(void *argument)
{
    int32_t *status = static_cast<int32_t *>(argument);
    ft_bool acquired = FT_FALSE;

    *status = cma_lock_allocator(&acquired);
    if (*status == FT_ERR_SUCCESS && !acquired)
        *status = FT_ERR_INVALID_STATE;
    // The operation key destructor must release both the guard and the lock.
    return (ft_nullptr);
}

// CMT-L06
FT_TEST(test_cma_thread_exit_releases_allocator_operation)
{
    pthread_t worker;
    int32_t status = FT_ERR_INVALID_STATE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_enable_thread_safety_timed(1000U));
    FT_ASSERT_EQ(0, pthread_create(&worker, ft_nullptr,
        exit_with_allocator_operation, &status));
    FT_ASSERT_EQ(0, pthread_join(worker, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, g_cma_metadata_access_depth);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_disable_thread_safety_timed(1000U));
    FT_ASSERT_EQ(FT_FALSE, cma_is_thread_safe_enabled());
    FT_ASSERT_EQ(FT_FALSE, cma_allocator_transition_pending_for_test());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_enable_thread_safety_timed(1000U));
    return (1);
}
