#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_quest.hpp"

// QAG-01
FT_TEST(test_game_quest_objective_contract_get_id_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_id();
        return ;
    }));
    return (1);
}

// QAG-02
FT_TEST(test_game_quest_objective_contract_set_current_phase_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_current_phase(0);
        return ;
    }));
    return (1);
}

// QAG-03
FT_TEST(test_game_quest_objective_contract_get_description_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_description();
        return ;
    }));
    return (1);
}

// QAG-04
FT_TEST(test_game_quest_objective_contract_set_reward_items_destroyed)
{
    game_quest owner;
    ft_vector<ft_sharedptr<game_item> > argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_reward_items(argument);
        return ;
    }));
    return (1);
}

// QAG-05
FT_TEST(test_game_quest_objective_contract_set_description_input_fresh)
{
    game_quest owner;
    ft_string argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string prior;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prior.initialize("prior"));
    owner.set_description(prior);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_description(argument);
        return ;
    }));
    FT_ASSERT_STR_EQ("prior", owner.get_description().c_str());
    return (1);
}

// QAG-06
FT_TEST(test_game_quest_objective_contract_set_description_input_destroyed)
{
    game_quest owner;
    ft_string argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    ft_string prior;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prior.initialize("prior"));
    owner.set_description(prior);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_description(argument);
        return ;
    }));
    FT_ASSERT_STR_EQ("prior", owner.get_description().c_str());
    return (1);
}

// QAG-07
FT_TEST(test_game_quest_objective_contract_set_objective_input_fresh)
{
    game_quest owner;
    ft_string argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string prior;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prior.initialize("prior"));
    owner.set_objective(prior);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_objective(argument);
        return ;
    }));
    FT_ASSERT_STR_EQ("prior", owner.get_objective().c_str());
    return (1);
}

// QAG-08
FT_TEST(test_game_quest_objective_contract_set_objective_input_destroyed)
{
    game_quest owner;
    ft_string argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    ft_string prior;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prior.initialize("prior"));
    owner.set_objective(prior);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_objective(argument);
        return ;
    }));
    FT_ASSERT_STR_EQ("prior", owner.get_objective().c_str());
    return (1);
}

// QAG-09
FT_TEST(test_game_quest_objective_contract_set_reward_items_input_fresh)
{
    game_quest owner;
    ft_vector<ft_sharedptr<game_item> > argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_reward_items(argument);
        return ;
    }));
    return (1);
}

// QAG-10
FT_TEST(test_game_quest_objective_contract_set_reward_items_input_destroyed)
{
    game_quest owner;
    ft_vector<ft_sharedptr<game_item> > argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_reward_items(argument);
        return ;
    }));
    return (1);
}

// QAG-19
FT_TEST(test_game_quest_objective_contract_lock_fresh)
{
    game_quest owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    return (1);
}

// QAG-20
FT_TEST(test_game_quest_objective_contract_unlock_fresh)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// QAG-21
FT_TEST(test_game_quest_objective_contract_enable_thread_safety_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// QAG-22
FT_TEST(test_game_quest_objective_contract_is_thread_safe_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// QAG-23
FT_TEST(test_game_quest_objective_contract_lock_destroyed)
{
    game_quest owner;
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

// QAG-24
FT_TEST(test_game_quest_objective_contract_unlock_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// QAG-25
FT_TEST(test_game_quest_objective_contract_set_id_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_id(1);
        return ;
    }));
    return (1);
}

// QAG-26
FT_TEST(test_game_quest_objective_contract_get_phases_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_phases();
        return ;
    }));
    return (1);
}

// QAG-27
FT_TEST(test_game_quest_objective_contract_set_phases_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_phases(1);
        return ;
    }));
    return (1);
}

// QAG-28
FT_TEST(test_game_quest_objective_contract_get_current_phase_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_current_phase();
        return ;
    }));
    return (1);
}

// QAG-29
FT_TEST(test_game_quest_objective_contract_set_description_destroyed)
{
    game_quest owner;
    ft_string argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_description(argument);
        return ;
    }));
    return (1);
}

// QAG-30
FT_TEST(test_game_quest_objective_contract_get_objective_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_objective();
        return ;
    }));
    return (1);
}

// QAG-31
FT_TEST(test_game_quest_objective_contract_set_objective_destroyed)
{
    game_quest owner;
    ft_string argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_objective(argument);
        return ;
    }));
    return (1);
}

// QAG-32
FT_TEST(test_game_quest_objective_contract_get_reward_experience_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_reward_experience();
        return ;
    }));
    return (1);
}

// QAG-33
FT_TEST(test_game_quest_objective_contract_set_reward_experience_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_reward_experience(1);
        return ;
    }));
    return (1);
}

// QAG-34
FT_TEST(test_game_quest_objective_contract_get_reward_items_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_reward_items();
        return ;
    }));
    return (1);
}

// QAG-35
FT_TEST(test_game_quest_objective_contract_get_reward_items_const_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_quest &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_reward_items();
        return ;
    }));
    return (1);
}

// QAG-36
FT_TEST(test_game_quest_objective_contract_is_complete_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_complete();
        return ;
    }));
    return (1);
}

// QAG-37
FT_TEST(test_game_quest_objective_contract_advance_phase_destroyed)
{
    game_quest owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.advance_phase();
        return ;
    }));
    return (1);
}
