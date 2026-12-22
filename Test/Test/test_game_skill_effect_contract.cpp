#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_skill.hpp"

// GES-35
FT_TEST(test_game_skill_effect_contract_add_modifier1_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier1(1);
        return ;
    }));
    return (1);
}

// GES-36
FT_TEST(test_game_skill_effect_contract_sub_modifier1_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier1(1);
        return ;
    }));
    return (1);
}

// GES-37
FT_TEST(test_game_skill_effect_contract_get_modifier2_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier2();
        return ;
    }));
    return (1);
}

// GES-38
FT_TEST(test_game_skill_effect_contract_set_modifier2_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier2(1);
        return ;
    }));
    return (1);
}

// GES-39
FT_TEST(test_game_skill_effect_contract_add_modifier2_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier2(1);
        return ;
    }));
    return (1);
}

// GES-40
FT_TEST(test_game_skill_effect_contract_sub_modifier2_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier2(1);
        return ;
    }));
    return (1);
}

// GES-41
FT_TEST(test_game_skill_effect_contract_get_modifier3_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier3();
        return ;
    }));
    return (1);
}

// GES-42
FT_TEST(test_game_skill_effect_contract_set_modifier3_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier3(1);
        return ;
    }));
    return (1);
}

// GES-43
FT_TEST(test_game_skill_effect_contract_add_modifier3_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier3(1);
        return ;
    }));
    return (1);
}

// GES-44
FT_TEST(test_game_skill_effect_contract_sub_modifier3_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier3(1);
        return ;
    }));
    return (1);
}

// GES-45
FT_TEST(test_game_skill_effect_contract_get_modifier4_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier4();
        return ;
    }));
    return (1);
}

// GES-46
FT_TEST(test_game_skill_effect_contract_set_modifier4_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier4(1);
        return ;
    }));
    return (1);
}

// GES-47
FT_TEST(test_game_skill_effect_contract_add_modifier4_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier4(1);
        return ;
    }));
    return (1);
}

// GES-48
FT_TEST(test_game_skill_effect_contract_sub_modifier4_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier4(1);
        return ;
    }));
    return (1);
}

// GES-49
FT_TEST(test_game_skill_effect_contract_enable_thread_safety_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GES-50
FT_TEST(test_game_skill_effect_contract_lock_fresh)
{
    game_skill owner;
    ft_bool lock_acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&lock_acquired);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, lock_acquired);
    return (1);
}

// GES-51
FT_TEST(test_game_skill_effect_contract_unlock_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GES-52
FT_TEST(test_game_skill_effect_contract_get_id_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_id();
        return ;
    }));
    return (1);
}

// GES-53
FT_TEST(test_game_skill_effect_contract_set_id_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_id(1);
        return ;
    }));
    return (1);
}

// GES-54
FT_TEST(test_game_skill_effect_contract_get_level_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_level();
        return ;
    }));
    return (1);
}

// GES-55
FT_TEST(test_game_skill_effect_contract_set_level_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_level(1);
        return ;
    }));
    return (1);
}

// GES-56
FT_TEST(test_game_skill_effect_contract_get_cooldown_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_cooldown();
        return ;
    }));
    return (1);
}

// GES-57
FT_TEST(test_game_skill_effect_contract_set_cooldown_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_cooldown(1);
        return ;
    }));
    return (1);
}

// GES-58
FT_TEST(test_game_skill_effect_contract_add_cooldown_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_cooldown(1);
        return ;
    }));
    return (1);
}

// GES-59
FT_TEST(test_game_skill_effect_contract_sub_cooldown_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_cooldown(1);
        return ;
    }));
    return (1);
}

// GES-60
FT_TEST(test_game_skill_effect_contract_get_modifier1_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier1();
        return ;
    }));
    return (1);
}

// GES-61
FT_TEST(test_game_skill_effect_contract_set_modifier1_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier1(1);
        return ;
    }));
    return (1);
}

// GES-62
FT_TEST(test_game_skill_effect_contract_add_modifier1_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier1(1);
        return ;
    }));
    return (1);
}

// GES-63
FT_TEST(test_game_skill_effect_contract_sub_modifier1_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier1(1);
        return ;
    }));
    return (1);
}

// GES-64
FT_TEST(test_game_skill_effect_contract_get_modifier2_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier2();
        return ;
    }));
    return (1);
}

// GES-65
FT_TEST(test_game_skill_effect_contract_set_modifier2_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier2(1);
        return ;
    }));
    return (1);
}

// GES-66
FT_TEST(test_game_skill_effect_contract_add_modifier2_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier2(1);
        return ;
    }));
    return (1);
}

// GES-67
FT_TEST(test_game_skill_effect_contract_sub_modifier2_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier2(1);
        return ;
    }));
    return (1);
}

// GES-68
FT_TEST(test_game_skill_effect_contract_get_modifier3_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier3();
        return ;
    }));
    return (1);
}

// GES-69
FT_TEST(test_game_skill_effect_contract_set_modifier3_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier3(1);
        return ;
    }));
    return (1);
}

// GES-70
FT_TEST(test_game_skill_effect_contract_add_modifier3_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier3(1);
        return ;
    }));
    return (1);
}

// GES-71
FT_TEST(test_game_skill_effect_contract_sub_modifier3_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier3(1);
        return ;
    }));
    return (1);
}

// GES-72
FT_TEST(test_game_skill_effect_contract_get_modifier4_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier4();
        return ;
    }));
    return (1);
}

// GES-73
FT_TEST(test_game_skill_effect_contract_set_modifier4_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier4(1);
        return ;
    }));
    return (1);
}

// GES-74
FT_TEST(test_game_skill_effect_contract_add_modifier4_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier4(1);
        return ;
    }));
    return (1);
}

// GES-75
FT_TEST(test_game_skill_effect_contract_sub_modifier4_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier4(1);
        return ;
    }));
    return (1);
}

// GES-76
FT_TEST(test_game_skill_effect_contract_enable_thread_safety_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GES-77
FT_TEST(test_game_skill_effect_contract_lock_destroyed)
{
    game_skill owner;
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

// GES-78
FT_TEST(test_game_skill_effect_contract_unlock_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GES-79
FT_TEST(test_game_skill_effect_contract_get_error_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error();
        return ;
    }));
    return (1);
}

// GES-80
FT_TEST(test_game_skill_effect_contract_get_error_str_fresh)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    return (1);
}

// GES-114
FT_TEST(test_game_skill_effect_contract_get_error_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// GES-115
FT_TEST(test_game_skill_effect_contract_get_error_str_destroyed)
{
    game_skill owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(0, ft_strcmp(ft_strerror(FT_ERR_SUCCESS), owner.get_error_str()));
    return (1);
}

// GES-99
FT_TEST(test_game_skill_effect_contract_copy_init_from_destroyed)
{
    game_skill owner;
    game_skill source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GES-100
FT_TEST(test_game_skill_effect_contract_move_init_from_destroyed)
{
    game_skill owner;
    game_skill source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_skill &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GES-101
FT_TEST(test_game_skill_effect_contract_move_from_destroyed)
{
    game_skill owner;
    game_skill source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}
