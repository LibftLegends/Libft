#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_achievement.hpp"

// QAG-16
FT_TEST(test_game_goal_objective_contract_get_target_destroyed)
{
    game_goal owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_target();
        return ;
    }));
    return (1);
}

// QAG-17
FT_TEST(test_game_goal_objective_contract_set_progress_destroyed)
{
    game_goal owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_progress(1);
        return ;
    }));
    return (1);
}

// QAG-18
FT_TEST(test_game_goal_objective_contract_add_progress_destroyed)
{
    game_goal owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_progress(1);
        return ;
    }));
    return (1);
}

// QAG-50
FT_TEST(test_game_goal_objective_contract_lock_fresh)
{
    game_goal owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    return (1);
}

// QAG-51
FT_TEST(test_game_goal_objective_contract_unlock_fresh)
{
    game_goal owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// QAG-52
FT_TEST(test_game_goal_objective_contract_set_progress_fresh)
{
    game_goal owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_progress(1);
        return ;
    }));
    return (1);
}

// QAG-53
FT_TEST(test_game_goal_objective_contract_add_progress_fresh)
{
    game_goal owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_progress(1);
        return ;
    }));
    return (1);
}

// QAG-54
FT_TEST(test_game_goal_objective_contract_get_error_str_fresh)
{
    game_goal owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    return (1);
}

// QAG-55
FT_TEST(test_game_goal_objective_contract_enable_thread_safety_destroyed)
{
    game_goal owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// QAG-56
FT_TEST(test_game_goal_objective_contract_lock_destroyed)
{
    game_goal owner;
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

// QAG-57
FT_TEST(test_game_goal_objective_contract_unlock_destroyed)
{
    game_goal owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// QAG-58
FT_TEST(test_game_goal_objective_contract_set_target_destroyed)
{
    game_goal owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_target(1);
        return ;
    }));
    return (1);
}

// QAG-59
FT_TEST(test_game_goal_objective_contract_get_progress_destroyed)
{
    game_goal owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_progress();
        return ;
    }));
    return (1);
}
