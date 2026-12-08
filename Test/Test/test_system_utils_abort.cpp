#include "../test_internal.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <thread>

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_su_internal_take_abort_reason_round_trip)
{
    const char  *captured_reason;

    su_internal_set_abort_reason("unit test abort");
    captured_reason = su_internal_take_abort_reason();
    if (captured_reason == ft_nullptr)
        return (0);
    if (ft_strcmp(captured_reason, "unit test abort") != 0)
        return (0);
    captured_reason = su_internal_take_abort_reason();
    if (captured_reason != ft_nullptr)
        return (0);
    return (1);
}

FT_TEST(test_su_internal_set_abort_reason_overwrites_previous)
{
    const char  *captured_reason;

    su_internal_set_abort_reason("first reason");
    su_internal_set_abort_reason("second reason");
    captured_reason = su_internal_take_abort_reason();
    if (captured_reason == ft_nullptr)
        return (0);
    if (ft_strcmp(captured_reason, "second reason") != 0)
        return (0);
    return (1);
}

FT_TEST(test_su_internal_abort_reason_is_isolated_by_thread)
{
    const char *main_reason = "main thread reason";
    const char *worker_reason = "worker thread reason";
    const char *worker_initial = ft_nullptr;
    const char *worker_observed = ft_nullptr;

    su_internal_set_abort_reason(main_reason);
    std::thread worker([&]() {
        worker_initial = su_internal_take_abort_reason();
        su_internal_set_abort_reason(worker_reason);
        worker_observed = su_internal_take_abort_reason();
    });
    worker.join();
    const char *main_observed = su_internal_take_abort_reason();

    FT_ASSERT_EQ(ft_nullptr, worker_initial);
    FT_ASSERT(worker_observed == worker_reason);
    FT_ASSERT(main_observed == main_reason);
    FT_ASSERT_EQ(ft_nullptr, su_internal_take_abort_reason());
    return (1);
}
