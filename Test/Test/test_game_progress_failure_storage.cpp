#include "test_game_allocation_fixture.hpp"
#include "../../Modules/Game/game_progress_tracker.hpp"
#include "../../Modules/Game/game_reputation.hpp"
#include "../../Modules/Game/game_experience_table.hpp"

// GAME-PRE-051
FT_TEST(test_game_progress_failure_progress_tracker_copy_owner_lock)
{
    game_progress_tracker source;
    game_progress_tracker destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    game_quest quest;
    game_achievement achievement;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, quest.initialize());
    quest.set_id(73);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, achievement.initialize());
    achievement.set_id(33);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_quest(quest));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_achievement(achievement));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = destination.initialize(source);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source.get_achievements().find(33) != ft_nullptr);
    FT_ASSERT(source.get_quests().find(73) != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT(destination.get_achievements().find(33) != ft_nullptr);
    FT_ASSERT(destination.get_quests().find(73) != ft_nullptr);
    return (1);
}

// GAME-PRE-053
FT_TEST(test_game_progress_failure_progress_tracker_move_child_lock)
{
    game_progress_tracker source;
    game_progress_tracker destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    game_quest quest;
    game_achievement achievement;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, quest.initialize());
    quest.set_id(73);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, achievement.initialize());
    achievement.set_id(33);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_quest(quest));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_achievement(achievement));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_quests().enable_thread_safety());
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = destination.move(source);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source.get_achievements().find(33) != ft_nullptr);
    FT_ASSERT(source.get_quests().find(73) != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT(destination.get_achievements().find(33) != ft_nullptr);
    FT_ASSERT(destination.get_quests().find(73) != ft_nullptr);
    return (1);
}

// GAME-PRE-122
FT_TEST(test_game_progress_failure_reputation_copy_owner_lock)
{
    game_reputation source;
    game_reputation destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_milestone(73, 100);
    source.set_rep(33, 75);
    source.add_total_rep(75);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = destination.initialize(source);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(100, source.get_milestone(73));
    FT_ASSERT_EQ(75, source.get_rep(33));
    FT_ASSERT_EQ(75, source.get_total_rep());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(100, destination.get_milestone(73));
    FT_ASSERT_EQ(75, destination.get_rep(33));
    FT_ASSERT_EQ(75, destination.get_total_rep());
    return (1);
}

// GAME-PRE-123
FT_TEST(test_game_progress_failure_reputation_move_child_lock)
{
    game_reputation source;
    game_reputation destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_milestone(73, 100);
    source.set_rep(33, 75);
    source.add_total_rep(75);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_milestones().enable_thread_safety());
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = destination.move(source);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(100, source.get_milestone(73));
    FT_ASSERT_EQ(75, source.get_rep(33));
    FT_ASSERT_EQ(75, source.get_total_rep());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(100, destination.get_milestone(73));
    FT_ASSERT_EQ(75, destination.get_rep(33));
    FT_ASSERT_EQ(75, destination.get_total_rep());
    return (1);
}

// GAME-PRE-050
FT_TEST(test_game_progress_failure_tracker_copy_quests)
{
    game_progress_tracker source;
    game_progress_tracker destination;
    game_achievement achievement;
    game_quest quest;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, achievement.initialize());
    achievement.set_id(21);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_achievement(achievement));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, quest.initialize());
    const ft_size_t count = source.get_quests().capacity() + 1U;
    int32_t id = 1;
    while (source.get_quests().size() < count)
    {
        quest.set_id(id);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_quest(quest));
        ++id;
    }
    // Two target maps and the copied achievement's goals precede the quest storage.
    FT_ASSERT_EQ(1, check_game_allocation_failure(4U, [&]()
    {
        return (destination.initialize(source));
    }, count * sizeof(Pair<int32_t, game_quest>)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(count, source.get_quests().size());
    FT_ASSERT(source.get_achievements().find(21) != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(count, destination.get_quests().size());
    FT_ASSERT(destination.get_quests().find(id - 1) != ft_nullptr);
    return (1);
}

// GAME-PRE-052
FT_TEST(test_game_progress_failure_replace_achievements)
{
    game_progress_tracker owner;
    game_progress_tracker replacement;
    game_achievement achievement;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replacement.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, achievement.initialize());
    achievement.set_id(7);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_achievement(achievement));
    achievement.set_id(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replacement.register_achievement(achievement));
    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        owner.set_achievements(replacement.get_achievements());
        return (owner.get_error());
    }));
    FT_ASSERT_EQ(1U, owner.get_achievements().size());
    FT_ASSERT(owner.get_achievements().find(7) != ft_nullptr);
    owner.set_achievements(replacement.get_achievements());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1U, owner.get_achievements().size());
    FT_ASSERT(owner.get_achievements().find(9) != ft_nullptr);
    return (1);
}

// GAME-PRE-119
FT_TEST(test_game_progress_failure_replace_milestones)
{
    game_reputation source;
    game_reputation destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.add_total_rep(42);
    const ft_size_t count = source.get_milestones().capacity() + 1U;
    int32_t id = 1;
    while (source.get_milestones().size() < count)
    {
        source.set_milestone(id, id + 100);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
        ++id;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    destination.set_milestone(71, 8);
    destination.add_total_rep(42);
    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        destination.set_milestones(source.get_milestones());
        return (destination.get_error());
    }, count * sizeof(Pair<int32_t, int32_t>)));
    FT_ASSERT_EQ(8, destination.get_milestone(71));
    FT_ASSERT_EQ(42, destination.get_total_rep());
    FT_ASSERT_EQ(count, source.get_milestones().size());
    FT_ASSERT_EQ(id + 99, source.get_milestone(id - 1));
    destination.set_milestones(source.get_milestones());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());
    FT_ASSERT_EQ(count, destination.get_milestones().size());
    FT_ASSERT_EQ(id + 99, destination.get_milestone(id - 1));
    FT_ASSERT_EQ(42, destination.get_total_rep());
    return (1);
}

// GAME-PRE-120
FT_TEST(test_game_progress_failure_configure_milestones)
{
    game_reputation source;
    game_reputation destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.add_total_rep(42);
    const ft_size_t count = source.get_milestones().capacity() + 1U;
    int32_t id = 1;
    while (source.get_milestones().size() < count)
    {
        source.set_milestone(id, id + 100);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
        ++id;
    }
    FT_ASSERT_EQ(1, check_game_allocation_failure(3U, [&]()
    {
        return (destination.initialize(source.get_milestones(), 42));
    }, count * sizeof(Pair<int32_t, int32_t>)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(count, source.get_milestones().size());
    FT_ASSERT_EQ(id + 99, source.get_milestone(id - 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source.get_milestones(), 42));
    FT_ASSERT_EQ(count, destination.get_milestones().size());
    FT_ASSERT_EQ(id + 99, destination.get_milestone(id - 1));
    FT_ASSERT_EQ(42, destination.get_total_rep());
    return (1);
}

// GAME-PRE-121
FT_TEST(test_game_progress_failure_copy_milestones)
{
    game_reputation source;
    game_reputation destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.add_total_rep(42);
    const ft_size_t count = source.get_milestones().capacity() + 1U;
    int32_t id = 1;
    while (source.get_milestones().size() < count)
    {
        source.set_milestone(id, id + 100);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
        ++id;
    }
    FT_ASSERT_EQ(1, check_game_allocation_failure(3U, [&]()
    {
        return (destination.initialize(source));
    }, count * sizeof(Pair<int32_t, int32_t>)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(count, source.get_milestones().size());
    FT_ASSERT_EQ(id + 99, source.get_milestone(id - 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(count, destination.get_milestones().size());
    FT_ASSERT_EQ(id + 99, destination.get_milestone(id - 1));
    FT_ASSERT_EQ(42, destination.get_total_rep());
    return (1);
}
