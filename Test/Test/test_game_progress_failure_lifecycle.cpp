#include "test_game_allocation_fixture.hpp"
#include "../../Modules/Game/game_progress_tracker.hpp"
#include "../../Modules/Game/game_reputation.hpp"
#include "../../Modules/Game/game_experience_table.hpp"

// GAME-PRE-048
FT_TEST(test_game_progress_failure_initialize_achievements)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        return (owner.initialize());
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._achievements.is_initialised() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(owner._quests.is_initialised() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.get_achievements().size());
    FT_ASSERT_EQ(0U, owner.get_quests().size());
    return (1);
}

// GAME-PRE-049
FT_TEST(test_game_progress_failure_initialize_quests)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, check_game_allocation_failure(2U, [&]()
    {
        return (owner.initialize());
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._achievements.is_initialised() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(owner._quests.is_initialised() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.get_achievements().size());
    FT_ASSERT_EQ(0U, owner.get_quests().size());
    return (1);
}

// GAME-PRE-055
FT_TEST(test_game_progress_failure_progress_tracker_mutex_wrapper)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_progress_tracker>(FT_FALSE));
    return (1);
}

// GAME-PRE-056
FT_TEST(test_game_progress_failure_progress_tracker_mutex_native)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_progress_tracker>(FT_TRUE));
    return (1);
}

// GAME-PRE-117
FT_TEST(test_game_progress_failure_initialize_milestones)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        return (owner.initialize());
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._milestones.is_initialised() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(owner._reps.is_initialised() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.get_milestones().size());
    FT_ASSERT_EQ(0U, owner.get_reps().size());
    return (1);
}

// GAME-PRE-118
FT_TEST(test_game_progress_failure_initialize_reps)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, check_game_allocation_failure(2U, [&]()
    {
        return (owner.initialize());
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._milestones.is_initialised() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(owner._reps.is_initialised() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.get_milestones().size());
    FT_ASSERT_EQ(0U, owner.get_reps().size());
    return (1);
}

// GAME-PRE-124
FT_TEST(test_game_progress_failure_reputation_mutex_wrapper)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_reputation>(FT_FALSE));
    return (1);
}

// GAME-PRE-125
FT_TEST(test_game_progress_failure_reputation_mutex_native)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_reputation>(FT_TRUE));
    return (1);
}

// GAME-PRE-140
FT_TEST(test_game_progress_failure_experience_table_mutex_wrapper)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_experience_table>(FT_FALSE));
    return (1);
}

// GAME-PRE-141
FT_TEST(test_game_progress_failure_experience_table_mutex_native)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_experience_table>(FT_TRUE));
    return (1);
}

// GAME-PRE-054
FT_TEST(test_game_progress_failure_destroy_fresh_tracker)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._achievements.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._quests.is_initialised());
    return (1);
}

// GAME-PRE-057
FT_TEST(test_game_progress_failure_disable_locked_tracker)
{
    game_progress_tracker owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    pt_recursive_mutex *original = owner._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    const int32_t result = owner.disable_thread_safety();
    const ft_bool retained = owner._mutex == original && owner._mutex->lockState();
    if (retained)
        owner.unlock(acquired);
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, result);
    FT_ASSERT_EQ(FT_TRUE, retained);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// GAME-PRE-143
FT_TEST(test_game_progress_failure_progress_tracker_sibling_error)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_FALSE, owner.is_quest_complete(123));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    game_progress_tracker sibling;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, sibling._initialised_state);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// GAME-PRE-144
FT_TEST(test_game_progress_failure_reputation_sibling_error)
{
    game_reputation owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.add_total_rep(INT32_MAX);
    owner.add_total_rep(1);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    game_reputation sibling;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, sibling._initialised_state);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// GAME-PRE-145
FT_TEST(test_game_progress_failure_experience_table_sibling_error)
{
    game_experience_table owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.get_value(17));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    game_experience_table sibling;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, sibling._initialised_state);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}
