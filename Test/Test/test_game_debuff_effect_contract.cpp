#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_debuff.hpp"

// GES-10
FT_TEST(test_game_debuff_effect_contract_get_id_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_id();
        return ;
    }));
    return (1);
}

// GES-11
FT_TEST(test_game_debuff_effect_contract_set_id_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_id(1);
        return ;
    }));
    return (1);
}

// GES-12
FT_TEST(test_game_debuff_effect_contract_get_duration_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_duration();
        return ;
    }));
    return (1);
}

// GES-13
FT_TEST(test_game_debuff_effect_contract_set_duration_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_duration(1);
        return ;
    }));
    return (1);
}

// GES-14
FT_TEST(test_game_debuff_effect_contract_add_duration_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_duration(1);
        return ;
    }));
    return (1);
}

// GES-15
FT_TEST(test_game_debuff_effect_contract_sub_duration_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_duration(1);
        return ;
    }));
    return (1);
}

// GES-16
FT_TEST(test_game_debuff_effect_contract_get_modifier1_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier1();
        return ;
    }));
    return (1);
}

// GES-17
FT_TEST(test_game_debuff_effect_contract_set_modifier1_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier1(1);
        return ;
    }));
    return (1);
}

// GES-18
FT_TEST(test_game_debuff_effect_contract_add_modifier1_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier1(1);
        return ;
    }));
    return (1);
}

// GES-19
FT_TEST(test_game_debuff_effect_contract_sub_modifier1_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier1(1);
        return ;
    }));
    return (1);
}

// GES-20
FT_TEST(test_game_debuff_effect_contract_get_modifier2_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier2();
        return ;
    }));
    return (1);
}

// GES-21
FT_TEST(test_game_debuff_effect_contract_set_modifier2_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier2(1);
        return ;
    }));
    return (1);
}

// GES-22
FT_TEST(test_game_debuff_effect_contract_add_modifier2_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier2(1);
        return ;
    }));
    return (1);
}

// GES-23
FT_TEST(test_game_debuff_effect_contract_sub_modifier2_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier2(1);
        return ;
    }));
    return (1);
}

// GES-24
FT_TEST(test_game_debuff_effect_contract_get_modifier3_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier3();
        return ;
    }));
    return (1);
}

// GES-25
FT_TEST(test_game_debuff_effect_contract_set_modifier3_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier3(1);
        return ;
    }));
    return (1);
}

// GES-26
FT_TEST(test_game_debuff_effect_contract_add_modifier3_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier3(1);
        return ;
    }));
    return (1);
}

// GES-27
FT_TEST(test_game_debuff_effect_contract_sub_modifier3_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier3(1);
        return ;
    }));
    return (1);
}

// GES-28
FT_TEST(test_game_debuff_effect_contract_get_modifier4_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier4();
        return ;
    }));
    return (1);
}

// GES-29
FT_TEST(test_game_debuff_effect_contract_set_modifier4_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier4(1);
        return ;
    }));
    return (1);
}

// GES-30
FT_TEST(test_game_debuff_effect_contract_add_modifier4_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier4(1);
        return ;
    }));
    return (1);
}

// GES-31
FT_TEST(test_game_debuff_effect_contract_sub_modifier4_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier4(1);
        return ;
    }));
    return (1);
}

// GES-32
FT_TEST(test_game_debuff_effect_contract_enable_thread_safety_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GES-33
FT_TEST(test_game_debuff_effect_contract_lock_destroyed)
{
    game_debuff owner;
    ft_bool lock_acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&lock_acquired);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, lock_acquired);
    return (1);
}

// GES-34
FT_TEST(test_game_debuff_effect_contract_unlock_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GES-110
FT_TEST(test_game_debuff_effect_contract_disable_thread_safety_destroyed_after_mutex)
{
    game_debuff owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// GES-111
FT_TEST(test_game_debuff_effect_contract_is_thread_safe_destroyed_after_mutex)
{
    game_debuff owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// GES-112
FT_TEST(test_game_debuff_effect_contract_get_error_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// GES-113
FT_TEST(test_game_debuff_effect_contract_get_error_str_destroyed)
{
    game_debuff owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(0, ft_strcmp(ft_strerror(FT_ERR_SUCCESS), owner.get_error_str()));
    return (1);
}

// GES-93
FT_TEST(test_game_debuff_effect_contract_copy_init_from_fresh)
{
    game_debuff owner;
    game_debuff source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

// GES-94
FT_TEST(test_game_debuff_effect_contract_copy_init_from_destroyed)
{
    game_debuff owner;
    game_debuff source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GES-95
FT_TEST(test_game_debuff_effect_contract_move_init_from_fresh)
{
    game_debuff owner;
    game_debuff source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(static_cast<game_debuff &&>(source));
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

// GES-96
FT_TEST(test_game_debuff_effect_contract_move_init_from_destroyed)
{
    game_debuff owner;
    game_debuff source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_debuff &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GES-97
FT_TEST(test_game_debuff_effect_contract_move_from_fresh)
{
    game_debuff owner;
    game_debuff source;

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

// GES-98
FT_TEST(test_game_debuff_effect_contract_move_from_destroyed)
{
    game_debuff owner;
    game_debuff source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}
