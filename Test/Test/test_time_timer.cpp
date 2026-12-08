#include "../test_internal.hpp"
#include "../../Modules/Time/time_timer.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <climits>

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static time_timer g_time_timer_uninitialised_object;
static time_timer g_time_timer_abort_object;
static time_timer g_time_timer_copy_destination;

static void time_timer_initialize_twice_aborts_operation()
{
    (void)g_time_timer_abort_object.initialize();
    return ;
}

static void time_timer_start_uninitialised_aborts_operation()
{
    g_time_timer_uninitialised_object.start(1);
    return ;
}

static void time_timer_update_uninitialised_aborts_operation()
{
    (void)g_time_timer_uninitialised_object.update();
    return ;
}

static void time_timer_add_time_uninitialised_aborts_operation()
{
    (void)g_time_timer_uninitialised_object.add_time(1);
    return ;
}

static void time_timer_remove_time_uninitialised_aborts_operation()
{
    (void)g_time_timer_uninitialised_object.remove_time(1);
    return ;
}

static void time_timer_sleep_remaining_uninitialised_aborts_operation()
{
    g_time_timer_uninitialised_object.sleep_remaining();
    return ;
}

static void time_timer_enable_thread_safety_uninitialised_aborts_operation()
{
    (void)g_time_timer_uninitialised_object.enable_thread_safety();
    return ;
}

static void time_timer_start_destroyed_aborts_operation()
{
    g_time_timer_abort_object.start(1);
    return ;
}

static void time_timer_update_destroyed_aborts_operation()
{
    (void)g_time_timer_abort_object.update();
    return ;
}

static void time_timer_add_time_destroyed_aborts_operation()
{
    (void)g_time_timer_abort_object.add_time(1);
    return ;
}

static void time_timer_remove_time_destroyed_aborts_operation()
{
    (void)g_time_timer_abort_object.remove_time(1);
    return ;
}

static void time_timer_sleep_remaining_destroyed_aborts_operation()
{
    g_time_timer_abort_object.sleep_remaining();
    return ;
}

static void time_timer_enable_thread_safety_destroyed_aborts_operation()
{
    (void)g_time_timer_abort_object.enable_thread_safety();
    return ;
}

static void time_timer_initialize_copy_from_uninitialised_aborts_operation()
{
    (void)g_time_timer_copy_destination.initialize(
        g_time_timer_uninitialised_object);
    return ;
}

static void time_timer_initialize_move_from_uninitialised_aborts_operation()
{
    (void)g_time_timer_copy_destination.initialize(
        static_cast<time_timer &&>(g_time_timer_uninitialised_object));
    return ;
}

static void time_timer_move_from_uninitialised_aborts_operation()
{
    (void)g_time_timer_copy_destination.move(g_time_timer_uninitialised_object);
    return ;
}

static int time_timer_expect_destroyed_abort(void (*operation)(void))
{
    int32_t initialize_error;
    int32_t destroy_error;
    int abort_result;

    (void)g_time_timer_abort_object.destroy();
    initialize_error = g_time_timer_abort_object.initialize();
    destroy_error = FT_ERR_INTERNAL;
    abort_result = 0;
    if (initialize_error == FT_ERR_SUCCESS)
    {
        destroy_error = g_time_timer_abort_object.destroy();
        if (destroy_error == FT_ERR_SUCCESS)
            abort_result = test_expect_sigabrt_signal(operation);
    }
    if (abort_result == 0)
        (void)g_time_timer_abort_object.destroy();
    if (initialize_error != FT_ERR_SUCCESS
        || destroy_error != FT_ERR_SUCCESS)
        return (0);
    return (abort_result);
}

static int time_timer_expect_initialize_twice_abort(void)
{
    int32_t initialize_error;
    int abort_result;

    (void)g_time_timer_abort_object.destroy();
    initialize_error = g_time_timer_abort_object.initialize();
    abort_result = 0;
    if (initialize_error == FT_ERR_SUCCESS)
        abort_result = test_expect_sigabrt_signal(
            time_timer_initialize_twice_aborts_operation);
    (void)g_time_timer_abort_object.destroy();
    if (initialize_error != FT_ERR_SUCCESS)
        return (0);
    return (abort_result);
}

FT_TEST(test_time_timer_initialize_twice_aborts)
{
    FT_ASSERT_EQ(1, time_timer_expect_initialize_twice_abort());
    return (1);
}

FT_TEST(test_time_timer_uninitialised_lifecycle_operations_abort)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        time_timer_start_uninitialised_aborts_operation));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        time_timer_update_uninitialised_aborts_operation));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        time_timer_add_time_uninitialised_aborts_operation));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        time_timer_remove_time_uninitialised_aborts_operation));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        time_timer_sleep_remaining_uninitialised_aborts_operation));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        time_timer_enable_thread_safety_uninitialised_aborts_operation));
    return (1);
}

FT_TEST(test_time_timer_destroyed_lifecycle_operations_abort)
{
    FT_ASSERT_EQ(1, time_timer_expect_destroyed_abort(
        time_timer_start_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, time_timer_expect_destroyed_abort(
        time_timer_update_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, time_timer_expect_destroyed_abort(
        time_timer_add_time_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, time_timer_expect_destroyed_abort(
        time_timer_remove_time_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, time_timer_expect_destroyed_abort(
        time_timer_sleep_remaining_destroyed_aborts_operation));
    FT_ASSERT_EQ(1, time_timer_expect_destroyed_abort(
        time_timer_enable_thread_safety_destroyed_aborts_operation));
    return (1);
}

FT_TEST(test_time_timer_copy_move_from_uninitialised_source_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        time_timer_initialize_copy_from_uninitialised_aborts_operation));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        time_timer_initialize_move_from_uninitialised_aborts_operation));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        time_timer_move_from_uninitialised_aborts_operation));
    return (1);
}

FT_TEST(test_time_timer_destroy_is_idempotent_and_reinitializable)
{
    time_timer timer;
    int32_t uninitialised_destroy_error;
    int32_t initialize_error;
    int32_t first_destroy_error;
    int32_t second_destroy_error;
    int32_t reinitialize_error;
    int32_t final_destroy_error;

    uninitialised_destroy_error = timer.destroy();
    initialize_error = timer.initialize();
    first_destroy_error = timer.destroy();
    second_destroy_error = timer.destroy();
    reinitialize_error = timer.initialize();
    final_destroy_error = timer.destroy();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, uninitialised_destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second_destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reinitialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, final_destroy_error);
    return (1);
}

FT_TEST(test_time_timer_copy_and_move_from_destroyed_source_are_legal)
{
    time_timer source;
    time_timer copy_destination;
    time_timer move_destination;
    int32_t source_initialize_error;
    int32_t source_destroy_error;
    int32_t copy_error;
    int32_t move_error;

    source_initialize_error = source.initialize();
    source_destroy_error = source.destroy();
    copy_error = copy_destination.initialize(source);
    move_error = move_destination.move(source);
    (void)copy_destination.destroy();
    (void)move_destination.destroy();
    (void)source.destroy();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_initialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy_error);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED,
        copy_destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, move_error);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED,
        move_destination._initialised_state);
    return (1);
}

FT_TEST(test_time_timer_thread_safety_queries_are_legal_in_uninitialised_state)
{
    time_timer timer;
    int32_t disable_error;
    ft_bool thread_safe;

    disable_error = timer.disable_thread_safety();
    thread_safe = timer.is_thread_safe();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, disable_error);
    FT_ASSERT_EQ(FT_FALSE, thread_safe);
    return (1);
}

FT_TEST(test_time_timer_thread_safety_queries_are_legal_in_destroyed_state)
{
    time_timer timer;
    int32_t initialize_error;
    int32_t destroy_error;
    int32_t disable_error;
    ft_bool thread_safe;

    initialize_error = timer.initialize();
    destroy_error = timer.destroy();
    disable_error = timer.disable_thread_safety();
    thread_safe = timer.is_thread_safe();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, disable_error);
    FT_ASSERT_EQ(FT_FALSE, thread_safe);
    return (1);
}

FT_TEST(test_time_timer_uninitialised_destructor_succeeds)
{
    time_timer timer;

    (void)timer;
    return (1);
}

FT_TEST(test_time_timer_start_rejects_negative_duration)
{
    time_timer timer;
    int64_t update_result;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(-5);
    update_result = timer.update();
    FT_ASSERT_EQ(static_cast<int64_t>(-1), update_result);
    return (1);
}

FT_TEST(test_time_timer_update_counts_down_to_completion)
{
    time_timer timer;
    int64_t remaining_before_wait;
    int64_t update_after_completion;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(25);
    remaining_before_wait = timer.update();
    FT_ASSERT(remaining_before_wait >= 0);
    FT_ASSERT(remaining_before_wait <= 25);

    time_sleep_ms(40);
    FT_ASSERT_EQ(static_cast<int64_t>(0), timer.update());

    update_after_completion = timer.update();
    FT_ASSERT_EQ(static_cast<int64_t>(-1), update_after_completion);
    return (1);
}

FT_TEST(test_time_timer_add_time_extends_active_timer)
{
    time_timer timer;
    int64_t remaining_after_add;
    int64_t remaining_midway;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(750);
    remaining_after_add = timer.add_time(60);
    FT_ASSERT(remaining_after_add > 0);
    FT_ASSERT(remaining_after_add <= 810);

    time_sleep_ms(350);
    remaining_midway = timer.update();
    FT_ASSERT(remaining_midway > 0);

    time_sleep_ms(500);
    FT_ASSERT_EQ(static_cast<int64_t>(0), timer.update());
    return (1);
}

FT_TEST(test_time_timer_add_time_detects_overflow)
{
    time_timer timer;
    int64_t add_result;
    int64_t remaining_after_failure;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(INT64_MAX - 10);
    add_result = timer.add_time(100);
    FT_ASSERT_EQ(static_cast<int64_t>(-1), add_result);

    remaining_after_failure = timer.update();
    FT_ASSERT(remaining_after_failure > 0);
    return (1);
}

FT_TEST(test_time_timer_add_time_preserves_full_width_duration)
{
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(3000000000);
    const int64_t remaining = timer.add_time(6000000000);
    FT_ASSERT(remaining > 8000000000 && remaining <= 9000000000);
    return (1);
}

FT_TEST(test_time_timer_add_time_requires_running_timer)
{
    time_timer timer;
    int64_t add_result;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    add_result = timer.add_time(5);
    FT_ASSERT_EQ(static_cast<int64_t>(-1), add_result);
    return (1);
}

FT_TEST(test_time_timer_remove_time_can_force_expiration)
{
    time_timer timer;
    int64_t update_result;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(50);
    FT_ASSERT_EQ(static_cast<int64_t>(0), timer.remove_time(100));

    update_result = timer.update();
    FT_ASSERT_EQ(static_cast<int64_t>(-1), update_result);
    return (1);
}

FT_TEST(test_time_timer_remove_time_requires_running_timer)
{
    time_timer timer;
    int64_t remove_result;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    remove_result = timer.remove_time(10);
    FT_ASSERT_EQ(static_cast<int64_t>(-1), remove_result);

    timer.start(20);
    remove_result = timer.remove_time(-5);
    FT_ASSERT_EQ(static_cast<int64_t>(-1), remove_result);
    return (1);
}

FT_TEST(test_time_timer_sleep_remaining_waits_until_finished)
{
    time_timer timer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(25);
    timer.sleep_remaining();
    FT_ASSERT_EQ(static_cast<int64_t>(0), timer.update());
    return (1);
}

FT_TEST(test_time_timer_sleep_remaining_sets_error_on_inactive_timer)
{
    time_timer timer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.sleep_remaining();
    FT_ASSERT_EQ(static_cast<int64_t>(-1), timer.update());
    return (1);
}

FT_TEST(test_time_timer_restart_after_completion)
{
    time_timer timer;
    int64_t result_after_restart;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(10);
    time_sleep_ms(20);
    FT_ASSERT_EQ(static_cast<int64_t>(0), timer.update());

    timer.start(30);
    result_after_restart = timer.update();
    FT_ASSERT(result_after_restart > 0);

    time_sleep_ms(40);
    FT_ASSERT_EQ(static_cast<int64_t>(0), timer.update());
    return (1);
}
