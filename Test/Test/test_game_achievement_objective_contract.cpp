#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_achievement.hpp"

// QAG-11
FT_TEST(test_game_achievement_objective_contract_get_goal_destroyed)
{
    game_achievement owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_goal(1);
        return ;
    }));
    return (1);
}

// QAG-12
FT_TEST(test_game_achievement_objective_contract_set_progress_destroyed)
{
    game_achievement owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_progress(1, 1);
        return ;
    }));
    return (1);
}

// QAG-13
FT_TEST(test_game_achievement_objective_contract_is_complete_destroyed)
{
    game_achievement owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_complete();
        return ;
    }));
    return (1);
}

// QAG-15
FT_TEST(test_game_achievement_objective_contract_set_goals_destroyed_entry)
{
    game_achievement owner;
    game_achievement source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    owner.set_goal(2, 9);
    source.set_goal(1, 5);
    FT_ASSERT_EQ(5, source.get_goal(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_goals().at(1).destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_goals(source.get_goals());
        return ;
    }));
    FT_ASSERT_EQ(9, owner.get_goal(2));
    return (1);
}

// QAG-38
FT_TEST(test_game_achievement_objective_contract_enable_thread_safety_destroyed)
{
    game_achievement owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// QAG-39
FT_TEST(test_game_achievement_objective_contract_lock_destroyed)
{
    game_achievement owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    return (1);
}

// QAG-40
FT_TEST(test_game_achievement_objective_contract_unlock_destroyed)
{
    game_achievement owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// QAG-41
FT_TEST(test_game_achievement_objective_contract_get_id_destroyed)
{
    game_achievement owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_id();
        return ;
    }));
    return (1);
}

// QAG-42
FT_TEST(test_game_achievement_objective_contract_set_id_destroyed)
{
    game_achievement owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_id(1);
        return ;
    }));
    return (1);
}

// QAG-43
FT_TEST(test_game_achievement_objective_contract_get_goals_destroyed)
{
    game_achievement owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_goals();
        return ;
    }));
    return (1);
}

// QAG-44
FT_TEST(test_game_achievement_objective_contract_get_goals_const_destroyed)
{
    game_achievement owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_achievement &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_goals();
        return ;
    }));
    return (1);
}

// QAG-45
FT_TEST(test_game_achievement_objective_contract_set_goals_destroyed)
{
    game_achievement owner;
    ft_map<int32_t, game_goal> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_goals(argument);
        return ;
    }));
    return (1);
}

// QAG-46
FT_TEST(test_game_achievement_objective_contract_set_goal_destroyed)
{
    game_achievement owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_goal(1, 1);
        return ;
    }));
    return (1);
}

// QAG-47
FT_TEST(test_game_achievement_objective_contract_get_progress_destroyed)
{
    game_achievement owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_progress(1);
        return ;
    }));
    return (1);
}

// QAG-48
FT_TEST(test_game_achievement_objective_contract_add_progress_destroyed)
{
    game_achievement owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_progress(1, 1);
        return ;
    }));
    return (1);
}

// QAG-49
FT_TEST(test_game_achievement_objective_contract_is_goal_complete_destroyed)
{
    game_achievement owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_goal_complete(1);
        return ;
    }));
    return (1);
}

// QAG-60
FT_TEST(test_game_achievement_objective_contract_set_goals_input_destroyed)
{
    game_achievement owner;
    ft_map<int32_t, game_goal> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_goals(argument);
        return ;
    }));
    return (1);
}

// QAG-61
FT_TEST(test_game_achievement_objective_contract_set_goals_input_fresh)
{
    game_achievement owner;
    ft_map<int32_t, game_goal> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_goals(argument);
        return ;
    }));
    return (1);
}
