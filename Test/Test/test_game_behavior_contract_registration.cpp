#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_behavior_table.hpp"
#include "../../Modules/Game/game_dialogue_table.hpp"
#include "../../Modules/Game/game_event_scheduler.hpp"

// GBED-01
FT_TEST(test_game_behavior_contract_register_profile_source_u)
{
    game_behavior_table owner;
    game_behavior_profile argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_profile(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_profiles().size());
    return (1);
}

// GBED-02
FT_TEST(test_game_behavior_contract_register_profile_source_d)
{
    game_behavior_table owner;
    game_behavior_profile argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_profile(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_profiles().size());
    return (1);
}

// GBED-03
FT_TEST(test_game_behavior_contract_register_line_source_u)
{
    game_dialogue_table owner;
    game_dialogue_line argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_line(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_lines().size());
    return (1);
}

// GBED-04
FT_TEST(test_game_behavior_contract_register_line_source_d)
{
    game_dialogue_table owner;
    game_dialogue_line argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_line(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_lines().size());
    return (1);
}

// GBED-05
FT_TEST(test_game_behavior_contract_register_script_source_u)
{
    game_dialogue_table owner;
    game_dialogue_script argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_script(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_scripts().size());
    return (1);
}

// GBED-06
FT_TEST(test_game_behavior_contract_register_script_source_d)
{
    game_dialogue_table owner;
    game_dialogue_script argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_script(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_scripts().size());
    return (1);
}

// GBED-07
FT_TEST(test_game_behavior_contract_copy_values_source_u)
{
    game_dialogue_line owner;
    game_dialogue_line argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(23);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.copy_values(argument);
        return ;
    }));
    FT_ASSERT_EQ(23, owner.get_line_id());
    return (1);
}

// GBED-08
FT_TEST(test_game_behavior_contract_copy_values_source_d)
{
    game_dialogue_line owner;
    game_dialogue_line argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(23);
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.copy_values(argument);
        return ;
    }));
    FT_ASSERT_EQ(23, owner.get_line_id());
    return (1);
}

// GBED-09
FT_TEST(test_game_behavior_contract_fetch_line_output_u)
{
    game_dialogue_table owner;
    game_dialogue_line argument;
    game_dialogue_line line;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, line.initialize());
    line.set_line_id(17);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_line(line));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.fetch_line(17, argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_lines().size());
    return (1);
}

// GBED-10
FT_TEST(test_game_behavior_contract_get_schedule_values_receiver_u)
{
    game_event owner;
    int32_t id = 19;
    int32_t duration = 31;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_schedule_values(id, duration);
        return ;
    }));
    FT_ASSERT_EQ(19, id);
    FT_ASSERT_EQ(31, duration);
    return (1);
}

// GBED-11
FT_TEST(test_game_behavior_contract_schedule_event_handle_u)
{
    game_event_scheduler owner;
    ft_sharedptr<game_event> event;
    t_event_scheduler_profile profile{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enable_profiling(FT_TRUE);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.schedule_event(event);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.size());
    owner.snapshot_profile(profile);
    FT_ASSERT_EQ(0U, profile.max_queue_depth);
    FT_ASSERT_EQ(0, profile.events_processed);
    FT_ASSERT_EQ(0, profile.update_count);
    return (1);
}

// GBED-12
FT_TEST(test_game_behavior_contract_schedule_event_pointee_u)
{
    game_event_scheduler owner;
    ft_sharedptr<game_event> event(new game_event());
    t_event_scheduler_profile profile{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enable_profiling(FT_TRUE);
    FT_ASSERT(event.get() != ft_nullptr);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.schedule_event(event);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.size());
    owner.snapshot_profile(profile);
    FT_ASSERT_EQ(0U, profile.max_queue_depth);
    FT_ASSERT_EQ(0, profile.events_processed);
    FT_ASSERT_EQ(0, profile.update_count);
    return (1);
}

// GBED-13
FT_TEST(test_game_behavior_contract_fetch_line_output_d)
{
    game_dialogue_table owner;
    game_dialogue_line argument;
    game_dialogue_line line;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, line.initialize());
    line.set_line_id(17);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_line(line));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.fetch_line(17, argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_lines().size());
    return (1);
}

// GBED-14
FT_TEST(test_game_behavior_contract_get_schedule_values_receiver_d)
{
    game_event owner;
    int32_t id = 19;
    int32_t duration = 31;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_schedule_values(id, duration);
        return ;
    }));
    FT_ASSERT_EQ(19, id);
    FT_ASSERT_EQ(31, duration);
    return (1);
}

// GBED-15
FT_TEST(test_game_behavior_contract_schedule_event_handle_d)
{
    game_event_scheduler owner;
    ft_sharedptr<game_event> event;
    t_event_scheduler_profile profile{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enable_profiling(FT_TRUE);
    FT_ASSERT_EQ(1, test_guard_destroy(event));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.schedule_event(event);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.size());
    owner.snapshot_profile(profile);
    FT_ASSERT_EQ(0U, profile.max_queue_depth);
    FT_ASSERT_EQ(0, profile.events_processed);
    FT_ASSERT_EQ(0, profile.update_count);
    return (1);
}

// GBED-16
FT_TEST(test_game_behavior_contract_schedule_event_pointee_d)
{
    game_event_scheduler owner;
    ft_sharedptr<game_event> event(new game_event());
    t_event_scheduler_profile profile{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enable_profiling(FT_TRUE);
    FT_ASSERT(event.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event->destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.schedule_event(event);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.size());
    owner.snapshot_profile(profile);
    FT_ASSERT_EQ(0U, profile.max_queue_depth);
    FT_ASSERT_EQ(0, profile.events_processed);
    FT_ASSERT_EQ(0, profile.update_count);
    return (1);
}

// GBED-17
FT_TEST(test_game_behavior_contract_schedule_event_initialized_null_handle)
{
    game_event_scheduler owner;
    ft_sharedptr<game_event> event;
    t_event_scheduler_profile profile{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.enable_profiling(FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event.initialize());
    owner.schedule_event(event);
    FT_ASSERT_EQ(FT_ERR_GAME_GENERAL_ERROR, owner.get_error());
    FT_ASSERT_EQ(0U, owner.size());
    owner.snapshot_profile(profile);
    FT_ASSERT_EQ(0U, profile.max_queue_depth);
    FT_ASSERT_EQ(0, profile.events_processed);
    FT_ASSERT_EQ(0, profile.update_count);
    return (1);
}
