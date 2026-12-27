#include "../test_internal.hpp"
#include "test_isolated_case.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Threading/concurrency.hpp"
#include "../../Modules/Template/promise.hpp"
#include "../../Modules/Threading/cancellation.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"

FT_TEST(test_pthread_async_returns_terminated_for_precancelled_token)
{
    ft_cancellation_source source;
    ft_promise<int32_t> promise;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_cancel());
    FT_ASSERT_EQ(FT_ERR_TERMINATED, pt_async(promise, source.get_token(), []()
        { return (42); }));
    FT_ASSERT_EQ(FT_TRUE, promise.is_ready());
    FT_ASSERT_EQ(0, promise.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    return (1);
}

FT_TEST(test_pthread_async_runs_when_token_is_active)
{
    FT_ASSERT_EQ(0, run_isolated_case(18, isolated_submission));
    return (1);
}
