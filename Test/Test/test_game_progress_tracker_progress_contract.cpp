#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_progress_tracker.hpp"

static int32_t populate_progress(game_progress_tracker &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    game_achievement achievement;
    game_quest quest;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, achievement.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, quest.initialize());
    achievement.set_id(7);
    quest.set_id(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_achievement(achievement));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_quest(quest));
    return (1);
}

static int32_t check_progress(game_progress_tracker &owner)
{
    FT_ASSERT_EQ(1U, owner.get_achievements().size());
    FT_ASSERT_EQ(1U, owner.get_quests().size());
    FT_ASSERT_EQ(7, owner.get_achievements().at(7).get_id());
    FT_ASSERT_EQ(8, owner.get_quests().at(8).get_id());
    return (1);
}

// GAME-PRE-001
FT_TEST(test_game_progress_tracker_progress_contract_unlock_fresh)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GAME-PRE-002
FT_TEST(test_game_progress_tracker_progress_contract_get_error_str_fresh)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    return (1);
}

// GAME-PRE-003
FT_TEST(test_game_progress_tracker_progress_contract_enable_thread_safety_destroyed)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GAME-PRE-004
FT_TEST(test_game_progress_tracker_progress_contract_lock_destroyed)
{
    game_progress_tracker owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    return (1);
}

// GAME-PRE-005
FT_TEST(test_game_progress_tracker_progress_contract_unlock_destroyed)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GAME-PRE-006
FT_TEST(test_game_progress_tracker_progress_contract_get_achievements_destroyed)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_achievements();
        return ;
    }));
    return (1);
}

// GAME-PRE-007
FT_TEST(test_game_progress_tracker_progress_contract_get_achievements_const_destroyed)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_progress_tracker &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_achievements();
        return ;
    }));
    return (1);
}

// GAME-PRE-008
FT_TEST(test_game_progress_tracker_progress_contract_get_quests_destroyed)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_quests();
        return ;
    }));
    return (1);
}

// GAME-PRE-009
FT_TEST(test_game_progress_tracker_progress_contract_get_quests_const_destroyed)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_progress_tracker &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_quests();
        return ;
    }));
    return (1);
}

// GAME-PRE-010
FT_TEST(test_game_progress_tracker_progress_contract_set_achievements_destroyed)
{
    game_progress_tracker owner;
    ft_map<int32_t, game_achievement> input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_achievements(input);
        return ;
    }));
    return (1);
}

// GAME-PRE-011
FT_TEST(test_game_progress_tracker_progress_contract_set_quests_destroyed)
{
    game_progress_tracker owner;
    ft_map<int32_t, game_quest> input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_quests(input);
        return ;
    }));
    return (1);
}

// GAME-PRE-012
FT_TEST(test_game_progress_tracker_progress_contract_register_achievement_destroyed)
{
    game_progress_tracker owner;
    game_achievement input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_achievement(input);
        return ;
    }));
    return (1);
}

// GAME-PRE-013
FT_TEST(test_game_progress_tracker_progress_contract_register_quest_destroyed)
{
    game_progress_tracker owner;
    game_quest input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_quest(input);
        return ;
    }));
    return (1);
}

// GAME-PRE-014
FT_TEST(test_game_progress_tracker_progress_contract_update_goal_target_destroyed)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_goal_target(1, 1, 1);
        return ;
    }));
    return (1);
}

// GAME-PRE-015
FT_TEST(test_game_progress_tracker_progress_contract_update_goal_progress_destroyed)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_goal_progress(1, 1, 1);
        return ;
    }));
    return (1);
}

// GAME-PRE-016
FT_TEST(test_game_progress_tracker_progress_contract_add_goal_progress_destroyed)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_goal_progress(1, 1, 1);
        return ;
    }));
    return (1);
}

// GAME-PRE-017
FT_TEST(test_game_progress_tracker_progress_contract_is_achievement_complete_destroyed)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_achievement_complete(1);
        return ;
    }));
    return (1);
}

// GAME-PRE-018
FT_TEST(test_game_progress_tracker_progress_contract_set_quest_phase_destroyed)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_quest_phase(1, 1);
        return ;
    }));
    return (1);
}

// GAME-PRE-019
FT_TEST(test_game_progress_tracker_progress_contract_advance_quest_phase_destroyed)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.advance_quest_phase(1);
        return ;
    }));
    return (1);
}

// GAME-PRE-020
FT_TEST(test_game_progress_tracker_progress_contract_is_quest_complete_destroyed)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_quest_complete(1);
        return ;
    }));
    return (1);
}

// GAME-PRE-021
FT_TEST(test_game_progress_tracker_progress_contract_set_achievements_input_fresh)
{
    game_progress_tracker owner;
    ft_map<int32_t, game_achievement> input;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_achievements(input);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-022
FT_TEST(test_game_progress_tracker_progress_contract_set_achievements_input_destroyed)
{
    game_progress_tracker owner;
    ft_map<int32_t, game_achievement> input;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_achievements(input);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-023
FT_TEST(test_game_progress_tracker_progress_contract_set_quests_input_fresh)
{
    game_progress_tracker owner;
    ft_map<int32_t, game_quest> input;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_quests(input);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-024
FT_TEST(test_game_progress_tracker_progress_contract_set_quests_input_destroyed)
{
    game_progress_tracker owner;
    ft_map<int32_t, game_quest> input;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_quests(input);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-025
FT_TEST(test_game_progress_tracker_progress_contract_register_achievement_input_fresh)
{
    game_progress_tracker owner;
    game_achievement input;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_achievement(input);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-026
FT_TEST(test_game_progress_tracker_progress_contract_register_achievement_input_destroyed)
{
    game_progress_tracker owner;
    game_achievement input;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_achievement(input);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-027
FT_TEST(test_game_progress_tracker_progress_contract_register_quest_input_fresh)
{
    game_progress_tracker owner;
    game_quest input;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_quest(input);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-028
FT_TEST(test_game_progress_tracker_progress_contract_register_quest_input_destroyed)
{
    game_progress_tracker owner;
    game_quest input;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_quest(input);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-029
FT_TEST(test_game_progress_tracker_progress_contract_initialize_copy_d_to_u)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-030
FT_TEST(test_game_progress_tracker_progress_contract_initialize_copy_d_to_d)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-031
FT_TEST(test_game_progress_tracker_progress_contract_initialize_copy_d_to_i)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-032
FT_TEST(test_game_progress_tracker_progress_contract_initialize_rvalue_d_to_u)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_progress_tracker &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-033
FT_TEST(test_game_progress_tracker_progress_contract_initialize_rvalue_d_to_d)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_progress_tracker &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-034
FT_TEST(test_game_progress_tracker_progress_contract_initialize_rvalue_d_to_i)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_progress_tracker &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-035
FT_TEST(test_game_progress_tracker_progress_contract_move_d_to_u)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-036
FT_TEST(test_game_progress_tracker_progress_contract_move_d_to_d)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-037
FT_TEST(test_game_progress_tracker_progress_contract_move_d_to_i)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-038
FT_TEST(test_game_progress_tracker_progress_contract_initialize_copy_i_to_u)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, populate_progress(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(1, check_progress(owner));
    source.get_quests().at(8).set_id(15);
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-039
FT_TEST(test_game_progress_tracker_progress_contract_initialize_copy_i_to_d)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, populate_progress(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(1, check_progress(owner));
    source.get_quests().at(8).set_id(15);
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-040
FT_TEST(test_game_progress_tracker_progress_contract_initialize_copy_self)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-041
FT_TEST(test_game_progress_tracker_progress_contract_initialize_rvalue_i_to_u)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, populate_progress(source));
    const game_quest *prior = &source.get_quests().at(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_progress_tracker &&>(source)));
    FT_ASSERT_EQ(1, check_progress(owner));
    FT_ASSERT(&owner.get_quests().at(8) == prior);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-042
FT_TEST(test_game_progress_tracker_progress_contract_initialize_rvalue_i_to_d)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, populate_progress(source));
    const game_quest *prior = &source.get_quests().at(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_progress_tracker &&>(source)));
    FT_ASSERT_EQ(1, check_progress(owner));
    FT_ASSERT(&owner.get_quests().at(8) == prior);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-043
FT_TEST(test_game_progress_tracker_progress_contract_initialize_rvalue_i_to_i)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, populate_progress(source));
    const game_quest *prior = &source.get_quests().at(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_progress_tracker &&>(source)));
    FT_ASSERT_EQ(1, check_progress(owner));
    FT_ASSERT(&owner.get_quests().at(8) == prior);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-044
FT_TEST(test_game_progress_tracker_progress_contract_initialize_rvalue_self)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, populate_progress(owner));
    const game_quest *prior = &owner.get_quests().at(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_progress_tracker &&>(owner)));
    FT_ASSERT_EQ(1, check_progress(owner));
    FT_ASSERT(&owner.get_quests().at(8) == prior);
    return (1);
}

// GAME-PRE-045
FT_TEST(test_game_progress_tracker_progress_contract_move_i_to_u)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, populate_progress(source));
    const game_quest *prior = &source.get_quests().at(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_progress(owner));
    FT_ASSERT(&owner.get_quests().at(8) == prior);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-046
FT_TEST(test_game_progress_tracker_progress_contract_move_i_to_d)
{
    game_progress_tracker owner;
    game_progress_tracker source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, populate_progress(source));
    const game_quest *prior = &source.get_quests().at(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_progress(owner));
    FT_ASSERT(&owner.get_quests().at(8) == prior);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-047
FT_TEST(test_game_progress_tracker_progress_contract_move_self)
{
    game_progress_tracker owner;

    FT_ASSERT_EQ(1, populate_progress(owner));
    const game_quest *prior = &owner.get_quests().at(8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(1, check_progress(owner));
    FT_ASSERT(&owner.get_quests().at(8) == prior);
    return (1);
}
