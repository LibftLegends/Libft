#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_buff.hpp"

// GES-01
FT_TEST(test_game_buff_effect_contract_add_modifier1_destroyed)
{
    game_buff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier1(1);
        return ;
    }));
    return (1);
}

// GES-02
FT_TEST(test_game_buff_effect_contract_sub_modifier1_destroyed)
{
    game_buff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier1(1);
        return ;
    }));
    return (1);
}

// GES-03
FT_TEST(test_game_buff_effect_contract_get_modifier2_destroyed)
{
    game_buff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier2();
        return ;
    }));
    return (1);
}

// GES-04
FT_TEST(test_game_buff_effect_contract_set_modifier2_destroyed)
{
    game_buff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier2(1);
        return ;
    }));
    return (1);
}

// GES-05
FT_TEST(test_game_buff_effect_contract_add_modifier2_destroyed)
{
    game_buff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier2(1);
        return ;
    }));
    return (1);
}

// GES-06
FT_TEST(test_game_buff_effect_contract_sub_modifier2_destroyed)
{
    game_buff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier2(1);
        return ;
    }));
    return (1);
}

// GES-07
FT_TEST(test_game_buff_effect_contract_unlock_destroyed)
{
    game_buff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GES-08
FT_TEST(test_game_buff_effect_contract_disable_thread_safety_destroyed)
{
    game_buff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// GES-09
FT_TEST(test_game_buff_effect_contract_is_thread_safe_destroyed)
{
    game_buff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// GES-108
FT_TEST(test_game_buff_effect_contract_disable_thread_safety_destroyed_after_mutex)
{
    game_buff owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// GES-109
FT_TEST(test_game_buff_effect_contract_is_thread_safe_destroyed_after_mutex)
{
    game_buff owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// GES-87
FT_TEST(test_game_buff_effect_contract_copy_init_from_fresh)
{
    game_buff owner;
    game_buff source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

// GES-88
FT_TEST(test_game_buff_effect_contract_copy_init_from_destroyed)
{
    game_buff owner;
    game_buff source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GES-89
FT_TEST(test_game_buff_effect_contract_move_init_from_fresh)
{
    game_buff owner;
    game_buff source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(static_cast<game_buff &&>(source));
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

// GES-90
FT_TEST(test_game_buff_effect_contract_move_init_from_destroyed)
{
    game_buff owner;
    game_buff source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_buff &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GES-91
FT_TEST(test_game_buff_effect_contract_move_from_fresh)
{
    game_buff owner;
    game_buff source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

// GES-92
FT_TEST(test_game_buff_effect_contract_move_from_destroyed)
{
    game_buff owner;
    game_buff source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}
