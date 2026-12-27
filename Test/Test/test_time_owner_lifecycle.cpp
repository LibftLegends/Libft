#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/Time/time_timer.hpp"
#include "../../Modules/Time/time_fps.hpp"
#include "test_cma_failure_injection.hpp"

// TIME-OWN-30
FT_TEST(test_time_owner_timer_copy_live)
{
    time_timer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto start = std::chrono::steady_clock::time_point(std::chrono::milliseconds(945));
    source._duration_ms = 61;
    source._start_time = start;
    source._running = FT_FALSE;
    time_timer destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    destination._duration_ms = 11;
    destination._running = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(61, source._duration_ms);
    FT_ASSERT(source._start_time == start);
    FT_ASSERT_EQ(FT_FALSE, source._running);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(61, destination._duration_ms);
    FT_ASSERT(destination._start_time == start);
    FT_ASSERT_EQ(FT_FALSE, destination._running);
    return (1);
}

// TIME-OWN-31
FT_TEST(test_time_owner_timer_copy_self)
{
    time_timer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto start = std::chrono::steady_clock::time_point(std::chrono::milliseconds(945));
    source._duration_ms = 61;
    source._start_time = start;
    source._running = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(61, source._duration_ms);
    FT_ASSERT(source._start_time == start);
    FT_ASSERT_EQ(FT_FALSE, source._running);
    return (1);
}

// TIME-OWN-32
FT_TEST(test_time_owner_timer_move_self)
{
    time_timer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto start = std::chrono::steady_clock::time_point(std::chrono::milliseconds(945));
    source._duration_ms = 61;
    source._start_time = start;
    source._running = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(61, source._duration_ms);
    FT_ASSERT(source._start_time == start);
    FT_ASSERT_EQ(FT_FALSE, source._running);
    return (1);
}

template <typename Owner>
static int32_t check_owner_release()
{
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    ft_bool tracked = FT_FALSE;
    int32_t status;
    {
        Owner owner;
        status = owner.initialize();
        if (status == FT_ERR_SUCCESS)
            status = owner.enable_thread_safety();
        tracked = control.allocation_slots == 1U
            && control.allocations[0].memory_pointer == owner._mutex;
    }
    const auto remaining = control.allocation_slots;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_TRUE, tracked);
    FT_ASSERT_EQ(0U, remaining);
    return (1);
}

template <typename Owner>
static int32_t check_owner_retry(ft_bool native)
{
    Owner owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    if (!native)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
            control, TEST_CMA_FAILURE_ALLOCATE));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const auto saved = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = native;
    const auto status = owner.enable_thread_safety();
    const ft_bool pending = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = saved;
    const auto attempts = control.allocation_attempts;
    const auto live = control.allocation_slots;
    const auto state = owner._initialised_state;
    const ft_bool empty = owner._mutex == ft_nullptr;
    const auto retry = owner.enable_thread_safety();
    const ft_bool tracked = control.allocation_slots == 1U
        && control.allocations[0].memory_pointer == owner._mutex;
    const auto released = owner.destroy();
    const auto remaining = control.allocation_slots;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_FALSE, pending);
    FT_ASSERT_EQ(1U, attempts);
    if (!native)
        FT_ASSERT_EQ(sizeof(pt_recursive_mutex), control.denied_size);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_TRUE, empty);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(FT_TRUE, tracked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
    FT_ASSERT_EQ(0U, remaining);
    return (1);
}

// TIME-OWN-33
FT_TEST(test_time_owner_timer_scope_release)
{
    FT_ASSERT_EQ(1, check_owner_release<time_timer>());
    return (1);
}

// TIME-OWN-35
FT_TEST(test_time_owner_fps_scope_release)
{
    FT_ASSERT_EQ(1, check_owner_release<time_fps>());
    return (1);
}

// TIME-OWN-36
FT_TEST(test_time_owner_fps_fresh_destructor)
{
    {
        time_fps value;
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, value._initialised_state);
        FT_ASSERT(value._mutex == ft_nullptr);
    }
    return (1);
}

// TIME-OWN-41
FT_TEST(test_time_owner_timer_native_retry)
{
    FT_ASSERT_EQ(1, check_owner_retry<time_timer>(FT_TRUE));
    return (1);
}

// TIME-OWN-42
FT_TEST(test_time_owner_fps_native_retry)
{
    FT_ASSERT_EQ(1, check_owner_retry<time_fps>(FT_TRUE));
    return (1);
}

// TIME-OWN-43
FT_TEST(test_time_owner_timer_wrapper_retry)
{
    FT_ASSERT_EQ(1, check_owner_retry<time_timer>(FT_FALSE));
    return (1);
}

// TIME-OWN-44
FT_TEST(test_time_owner_fps_wrapper_retry)
{
    FT_ASSERT_EQ(1, check_owner_retry<time_fps>(FT_FALSE));
    return (1);
}
