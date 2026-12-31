#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/AI/BehaviourTree/behavior_table.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"
#include "../../Modules/Concurrency/PThread/pthread_internal.hpp"

static void fail_behavior_lock(int32_t status)
{
    pt_recursive_mutex_lock_override_error_code.store(status, std::memory_order_release);
    return ;
}

FT_TEST(test_game_behavior_action_action_id_lock_failure_and_retry)
{
    game_behavior_action value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.set_action_id(INT32_MIN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t output = value.get_action_id();
    const int32_t read_error = value.get_error();
    value.set_action_id(INT32_MAX);
    const int32_t write_error = value.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(0, output);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, read_error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, write_error);
    FT_ASSERT_EQ(INT32_MIN, value.get_action_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    value.set_action_id(INT32_MAX);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(INT32_MAX, value.get_action_id());
    return (1);
}

FT_TEST(test_game_behavior_action_weight_lock_failure_and_retry)
{
    game_behavior_action value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.set_weight(1.25);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const double output = value.get_weight();
    const int32_t read_error = value.get_error();
    value.set_weight(3.75);
    const int32_t write_error = value.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(0.0, output);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, read_error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, write_error);
    FT_ASSERT_DOUBLE_EQ(1.25, value.get_weight());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    value.set_weight(3.75);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_DOUBLE_EQ(3.75, value.get_weight());
    return (1);
}

FT_TEST(test_game_behavior_action_cooldown_seconds_lock_failure_and_retry)
{
    game_behavior_action value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.set_cooldown_seconds(1.25);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const double output = value.get_cooldown_seconds();
    const int32_t read_error = value.get_error();
    value.set_cooldown_seconds(3.75);
    const int32_t write_error = value.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(0.0, output);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, read_error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, write_error);
    FT_ASSERT_DOUBLE_EQ(1.25, value.get_cooldown_seconds());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    value.set_cooldown_seconds(3.75);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_DOUBLE_EQ(3.75, value.get_cooldown_seconds());
    return (1);
}

FT_TEST(test_game_behavior_profile_profile_id_lock_failure_and_retry)
{
    game_behavior_profile value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.set_profile_id(INT32_MIN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t output = value.get_profile_id();
    const int32_t read_error = value.get_error();
    value.set_profile_id(INT32_MAX);
    const int32_t write_error = value.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(0, output);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, read_error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, write_error);
    FT_ASSERT_EQ(INT32_MIN, value.get_profile_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    value.set_profile_id(INT32_MAX);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(INT32_MAX, value.get_profile_id());
    return (1);
}

FT_TEST(test_game_behavior_profile_aggression_weight_lock_failure_and_retry)
{
    game_behavior_profile value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.set_aggression_weight(1.25);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const double output = value.get_aggression_weight();
    const int32_t read_error = value.get_error();
    value.set_aggression_weight(3.75);
    const int32_t write_error = value.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(0.0, output);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, read_error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, write_error);
    FT_ASSERT_DOUBLE_EQ(1.25, value.get_aggression_weight());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    value.set_aggression_weight(3.75);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_DOUBLE_EQ(3.75, value.get_aggression_weight());
    return (1);
}

FT_TEST(test_game_behavior_profile_caution_weight_lock_failure_and_retry)
{
    game_behavior_profile value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.set_caution_weight(1.25);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const double output = value.get_caution_weight();
    const int32_t read_error = value.get_error();
    value.set_caution_weight(3.75);
    const int32_t write_error = value.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_DOUBLE_EQ(0.0, output);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, read_error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, write_error);
    FT_ASSERT_DOUBLE_EQ(1.25, value.get_caution_weight());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    value.set_caution_weight(3.75);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    FT_ASSERT_DOUBLE_EQ(3.75, value.get_caution_weight());
    return (1);
}

FT_TEST(test_game_behavior_action_thread_setup_denied_then_retried)
{
    game_behavior_action value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = value.enable_thread_safety();
    const int32_t error = value.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    return (1);
}

FT_TEST(test_game_behavior_action_copy_source_lock_error_then_retry)
{
    game_behavior_action source;
    game_behavior_action destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t status = destination.initialize(source);
    const int32_t error = destination.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, source.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    return (1);
}

FT_TEST(test_game_behavior_action_move_source_lock_error_then_retry)
{
    game_behavior_action source;
    game_behavior_action destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t status = destination.move(source);
    const int32_t error = destination.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, source.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_game_behavior_profile_thread_setup_denied_then_retried)
{
    game_behavior_profile value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = value.enable_thread_safety();
    const int32_t error = value.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    return (1);
}

FT_TEST(test_game_behavior_profile_copy_source_lock_error_then_retry)
{
    game_behavior_profile source;
    game_behavior_profile destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t status = destination.initialize(source);
    const int32_t error = destination.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, source.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    return (1);
}

FT_TEST(test_game_behavior_profile_move_source_lock_error_then_retry)
{
    game_behavior_profile source;
    game_behavior_profile destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t status = destination.move(source);
    const int32_t error = destination.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, source.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_game_behavior_table_thread_setup_denied_then_retried)
{
    game_behavior_table value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = value.enable_thread_safety();
    const int32_t error = value.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    return (1);
}

FT_TEST(test_game_behavior_table_copy_source_lock_error_then_retry)
{
    game_behavior_table source;
    game_behavior_table destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t status = destination.initialize(source);
    const int32_t error = destination.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, source.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    return (1);
}

FT_TEST(test_game_behavior_table_move_source_lock_error_then_retry)
{
    game_behavior_table source;
    game_behavior_table destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t status = destination.move(source);
    const int32_t error = destination.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, source.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_game_behavior_action_moved_receiver_guards)
{
    game_behavior_action source;
    game_behavior_action value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(value));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_action_id();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_weight();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_cooldown_seconds();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        value.set_action_id(5);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        value.set_weight(5.5);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        value.set_cooldown_seconds(2.0);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.enable_thread_safety();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    return (1);
}

FT_TEST(test_game_behavior_action_failed_copy_receiver_guards)
{
    game_behavior_action source;
    game_behavior_action value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = value.initialize(source);
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_action_id();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_weight();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_cooldown_seconds();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        value.set_action_id(5);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        value.set_weight(5.5);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        value.set_cooldown_seconds(2.0);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.enable_thread_safety();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    return (1);
}

FT_TEST(test_game_behavior_profile_moved_receiver_guards)
{
    game_behavior_profile source;
    game_behavior_profile value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(value));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_profile_id();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_aggression_weight();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_caution_weight();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        value.set_profile_id(5);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        value.set_aggression_weight(5.5);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        value.set_caution_weight(2.0);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.enable_thread_safety();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_actions();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    return (1);
}

FT_TEST(test_game_behavior_profile_failed_copy_receiver_guards)
{
    game_behavior_profile source;
    game_behavior_profile value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = value.initialize(source);
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_profile_id();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_aggression_weight();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_caution_weight();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        value.set_profile_id(5);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        value.set_aggression_weight(5.5);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        value.set_caution_weight(2.0);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.enable_thread_safety();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_actions();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    return (1);
}

FT_TEST(test_game_behavior_table_moved_receiver_guards)
{
    game_behavior_table source;
    game_behavior_table value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(value));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_profiles();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.enable_thread_safety();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    return (1);
}

FT_TEST(test_game_behavior_table_failed_copy_receiver_guards)
{
    game_behavior_table source;
    game_behavior_table value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = value.initialize(source);
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_profiles();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.enable_thread_safety();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    return (1);
}

FT_TEST(test_game_behavior_profile_action_copy_denied_then_retried)
{
    game_behavior_action action;
    game_behavior_profile profile;
    ft_vector<game_behavior_action> actions;
    uint32_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, actions.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, action.initialize());
    while (index < 64U)
    {
        action.set_action_id(static_cast<int32_t>(index));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, actions.push_back(action));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = profile.initialize(42, 0.25, 0.5, actions);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, profile.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, profile._initialised_state);
    FT_ASSERT_EQ(64U, actions.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile.initialize(42, 0.25, 0.5, actions));
    FT_ASSERT_EQ(64U, profile.get_actions().size());
    FT_ASSERT_EQ(63, profile.get_actions()[63].get_action_id());
    return (1);
}

FT_TEST(test_game_behavior_table_fetch_output_lock_error_and_retry)
{
    game_behavior_table table;
    game_behavior_profile source;
    game_behavior_profile output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_profile_id(7);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.register_profile(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = table.fetch_profile(7, output);
    const int32_t error = output.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, table.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, output._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.fetch_profile(7, output));
    FT_ASSERT_EQ(7, output.get_profile_id());
    return (1);
}

FT_TEST(test_game_behavior_profile_set_actions_lock_error_preserves_previous_values)
{
    game_behavior_profile profile;
    ft_vector<game_behavior_action> changes;
    game_behavior_action action;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, action.initialize(7, 0.25, 0.5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile.get_actions().push_back(action));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, changes.initialize());
    action.set_action_id(13);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, changes.push_back(action));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile.enable_thread_safety());
    fail_behavior_lock(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    profile.set_actions(changes);
    const int32_t error = profile.get_error();
    fail_behavior_lock(FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(1U, profile.get_actions().size());
    FT_ASSERT_EQ(7, profile.get_actions()[0].get_action_id());
    profile.set_actions(changes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile.get_error());
    FT_ASSERT_EQ(13, profile.get_actions()[0].get_action_id());
    return (1);
}

FT_TEST(test_game_behavior_action_duplicate_parameterized_setup_aborts)
{
    game_behavior_action action;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, action.initialize(1, 0.25, 1.0));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)action.initialize(2, 0.5, 2.0);
        return ;
    }));
    FT_ASSERT_EQ(1, action.get_action_id());
    return (1);
}

FT_TEST(test_game_behavior_profile_copy_and_move_after_action_storage_release)
{
    game_behavior_profile source;
    game_behavior_profile copy;
    game_behavior_profile moved;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_profile_id(92);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_actions().destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.initialize(source));
    FT_ASSERT_EQ(92, copy.get_profile_id());
    FT_ASSERT_EQ(0U, copy.get_actions().size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.move(source));
    FT_ASSERT_EQ(92, moved.get_profile_id());
    FT_ASSERT_EQ(0U, moved.get_actions().size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    return (1);
}

FT_TEST(test_game_behavior_table_replaces_destroyed_entry_and_keeps_key)
{
    game_behavior_profile source;
    game_behavior_profile output;
    game_behavior_table table;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_profile_id(13);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.register_profile(source));
    auto *entry = table.get_profiles().find(13);
    FT_ASSERT(entry != table.get_profiles().end());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entry->value.destroy());
    source.set_caution_weight(0.75);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.register_profile(source));
    FT_ASSERT_EQ(1U, table.get_profiles().size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.fetch_profile(13, output));
    FT_ASSERT_EQ(13, output.get_profile_id());
    FT_ASSERT_DOUBLE_EQ(0.75, output.get_caution_weight());
    return (1);
}
