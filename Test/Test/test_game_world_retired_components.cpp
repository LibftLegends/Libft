#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_world.hpp"
#include "../../Modules/Game/game_event.hpp"

FT_TEST(test_game_world_retired_get_event_scheduler)
{
    game_world owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_event_scheduler();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_event_scheduler_const)
{
    game_world owner;
    const game_world &view = owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_event_scheduler();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_world_registry)
{
    game_world owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_world_registry();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_world_registry_const)
{
    game_world owner;
    const game_world &view = owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_world_registry();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_replay_session)
{
    game_world owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_replay_session();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_replay_session_const)
{
    game_world owner;
    const game_world &view = owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_replay_session();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_economy_table)
{
    game_world owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_economy_table();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_economy_table_const)
{
    game_world owner;
    const game_world &view = owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_economy_table();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_crafting)
{
    game_world owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_crafting();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_crafting_const)
{
    game_world owner;
    const game_world &view = owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_crafting();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_dialogue_table)
{
    game_world owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_dialogue_table();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_dialogue_table_const)
{
    game_world owner;
    const game_world &view = owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_dialogue_table();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_world_region)
{
    game_world owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_world_region();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_world_region_const)
{
    game_world owner;
    const game_world &view = owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_world_region();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_quest)
{
    game_world owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_quest();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_quest_const)
{
    game_world owner;
    const game_world &view = owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_quest();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_vendor_profile)
{
    game_world owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_vendor_profile();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_vendor_profile_const)
{
    game_world owner;
    const game_world &view = owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_vendor_profile();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_upgrade)
{
    game_world owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_upgrade();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_get_upgrade_const)
{
    game_world owner;
    const game_world &view = owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_upgrade();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_schedule_event)
{
    game_world owner;
    ft_sharedptr<game_event> event(new game_event());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, event->initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.schedule_event(event);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_update_events)
{
    game_world owner;
    ft_sharedptr<game_world> self(new game_world());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, self->initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_events(self, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_world_retired_move_d_to_u)
{
    game_world source;
    game_world destination;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    return (1);
}

FT_TEST(test_game_world_retired_move_d_to_d)
{
    game_world source;
    game_world destination;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(1, test_guard_destroy(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    return (1);
}

FT_TEST(test_game_world_retired_move_d_to_i)
{
    game_world source;
    game_world destination;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    return (1);
}

FT_TEST(test_game_world_retired_move_i_to_d)
{
    game_world source;
    game_world destination;
    game_event_scheduler *scheduler;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    scheduler = source.get_event_scheduler().get();
    FT_ASSERT(scheduler != ft_nullptr);
    FT_ASSERT_EQ(1, test_guard_destroy(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT(destination.get_event_scheduler().get() == scheduler);
    FT_ASSERT(destination.get_world_registry().get() != ft_nullptr);
    return (1);
}
