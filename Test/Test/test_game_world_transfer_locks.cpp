#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_world.hpp"

template <typename Component>
static int32_t check_world_transfer_lock(ft_sharedptr<Component> game_world::*member)
{
    game_world source;
    game_world destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (source.*member).enable_thread_safety());
    const auto *event_scheduler = source._event_scheduler.get();
    const auto *world_registry = source._world_registry.get();
    const auto *replay_session = source._replay_session.get();
    const auto *economy_table = source._economy_table.get();
    const auto *crafting = source._crafting.get();
    const auto *dialogue_table = source._dialogue_table.get();
    const auto *world_region = source._world_region.get();
    const auto *quest = source._quest.get();
    const auto *vendor_profile = source._vendor_profile.get();
    const auto *upgrade = source._upgrade.get();
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = destination.move(source);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, destination.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(event_scheduler, source._event_scheduler.get());
    FT_ASSERT_EQ(1, source._event_scheduler.use_count());
    FT_ASSERT_EQ(world_registry, source._world_registry.get());
    FT_ASSERT_EQ(1, source._world_registry.use_count());
    FT_ASSERT_EQ(replay_session, source._replay_session.get());
    FT_ASSERT_EQ(1, source._replay_session.use_count());
    FT_ASSERT_EQ(economy_table, source._economy_table.get());
    FT_ASSERT_EQ(1, source._economy_table.use_count());
    FT_ASSERT_EQ(crafting, source._crafting.get());
    FT_ASSERT_EQ(1, source._crafting.use_count());
    FT_ASSERT_EQ(dialogue_table, source._dialogue_table.get());
    FT_ASSERT_EQ(1, source._dialogue_table.use_count());
    FT_ASSERT_EQ(world_region, source._world_region.get());
    FT_ASSERT_EQ(1, source._world_region.use_count());
    FT_ASSERT_EQ(quest, source._quest.get());
    FT_ASSERT_EQ(1, source._quest.use_count());
    FT_ASSERT_EQ(vendor_profile, source._vendor_profile.get());
    FT_ASSERT_EQ(1, source._vendor_profile.use_count());
    FT_ASSERT_EQ(upgrade, source._upgrade.get());
    FT_ASSERT_EQ(1, source._upgrade.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(event_scheduler, destination._event_scheduler.get());
    FT_ASSERT_EQ(1, destination._event_scheduler.use_count());
    FT_ASSERT_EQ(world_registry, destination._world_registry.get());
    FT_ASSERT_EQ(1, destination._world_registry.use_count());
    FT_ASSERT_EQ(replay_session, destination._replay_session.get());
    FT_ASSERT_EQ(1, destination._replay_session.use_count());
    FT_ASSERT_EQ(economy_table, destination._economy_table.get());
    FT_ASSERT_EQ(1, destination._economy_table.use_count());
    FT_ASSERT_EQ(crafting, destination._crafting.get());
    FT_ASSERT_EQ(1, destination._crafting.use_count());
    FT_ASSERT_EQ(dialogue_table, destination._dialogue_table.get());
    FT_ASSERT_EQ(1, destination._dialogue_table.use_count());
    FT_ASSERT_EQ(world_region, destination._world_region.get());
    FT_ASSERT_EQ(1, destination._world_region.use_count());
    FT_ASSERT_EQ(quest, destination._quest.get());
    FT_ASSERT_EQ(1, destination._quest.use_count());
    FT_ASSERT_EQ(vendor_profile, destination._vendor_profile.get());
    FT_ASSERT_EQ(1, destination._vendor_profile.use_count());
    FT_ASSERT_EQ(upgrade, destination._upgrade.get());
    FT_ASSERT_EQ(1, destination._upgrade.use_count());
    return (1);
}

// GWO-25
FT_TEST(test_game_world_transfer_lock_event_scheduler)
{
    FT_ASSERT_EQ(1, check_world_transfer_lock(&game_world::_event_scheduler));
    return (1);
}

FT_TEST(test_game_world_transfer_lock_world_registry)
{
    FT_ASSERT_EQ(1, check_world_transfer_lock(&game_world::_world_registry));
    return (1);
}

FT_TEST(test_game_world_transfer_lock_replay_session)
{
    FT_ASSERT_EQ(1, check_world_transfer_lock(&game_world::_replay_session));
    return (1);
}

FT_TEST(test_game_world_transfer_lock_economy_table)
{
    FT_ASSERT_EQ(1, check_world_transfer_lock(&game_world::_economy_table));
    return (1);
}

FT_TEST(test_game_world_transfer_lock_crafting)
{
    FT_ASSERT_EQ(1, check_world_transfer_lock(&game_world::_crafting));
    return (1);
}

FT_TEST(test_game_world_transfer_lock_dialogue_table)
{
    FT_ASSERT_EQ(1, check_world_transfer_lock(&game_world::_dialogue_table));
    return (1);
}

FT_TEST(test_game_world_transfer_lock_world_region)
{
    FT_ASSERT_EQ(1, check_world_transfer_lock(&game_world::_world_region));
    return (1);
}

// GWO-26
FT_TEST(test_game_world_transfer_lock_quest)
{
    FT_ASSERT_EQ(1, check_world_transfer_lock(&game_world::_quest));
    return (1);
}

FT_TEST(test_game_world_transfer_lock_vendor_profile)
{
    FT_ASSERT_EQ(1, check_world_transfer_lock(&game_world::_vendor_profile));
    return (1);
}

FT_TEST(test_game_world_transfer_lock_upgrade)
{
    FT_ASSERT_EQ(1, check_world_transfer_lock(&game_world::_upgrade));
    return (1);
}
