#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_upgrade.hpp"

// Crafting checklist 94
FT_TEST(test_game_upgrade_craft_contract_u_lock)
{
    game_upgrade owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    return (1);
}

// Crafting checklist 95
FT_TEST(test_game_upgrade_craft_contract_u_unlock)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// Crafting checklist 96
FT_TEST(test_game_upgrade_craft_contract_u_enable_thread_safety)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// Crafting checklist 97
FT_TEST(test_game_upgrade_craft_contract_u_disable_thread_safety)
{
    game_upgrade owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// Crafting checklist 98
FT_TEST(test_game_upgrade_craft_contract_u_is_thread_safe)
{
    game_upgrade owner;

    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// Crafting checklist 99
FT_TEST(test_game_upgrade_craft_contract_u_get_current_level)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_current_level();
        return ;
    }));
    return (1);
}

// Crafting checklist 100
FT_TEST(test_game_upgrade_craft_contract_u_get_max_level)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_max_level();
        return ;
    }));
    return (1);
}

// Crafting checklist 101
FT_TEST(test_game_upgrade_craft_contract_u_add_modifier1)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier1(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 102
FT_TEST(test_game_upgrade_craft_contract_u_sub_modifier1)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier1(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 103
FT_TEST(test_game_upgrade_craft_contract_u_add_modifier2)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier2(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 104
FT_TEST(test_game_upgrade_craft_contract_u_sub_modifier2)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier2(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 105
FT_TEST(test_game_upgrade_craft_contract_u_get_modifier3)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier3();
        return ;
    }));
    return (1);
}

// Crafting checklist 106
FT_TEST(test_game_upgrade_craft_contract_u_set_modifier3)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier3(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 107
FT_TEST(test_game_upgrade_craft_contract_u_add_modifier3)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier3(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 108
FT_TEST(test_game_upgrade_craft_contract_u_sub_modifier3)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier3(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 109
FT_TEST(test_game_upgrade_craft_contract_u_get_modifier4)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier4();
        return ;
    }));
    return (1);
}

// Crafting checklist 110
FT_TEST(test_game_upgrade_craft_contract_u_set_modifier4)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier4(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 111
FT_TEST(test_game_upgrade_craft_contract_u_add_modifier4)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier4(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 112
FT_TEST(test_game_upgrade_craft_contract_u_sub_modifier4)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier4(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 113
FT_TEST(test_game_upgrade_craft_contract_u_get_error)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error();
        return ;
    }));
    return (1);
}

// Crafting checklist 114
FT_TEST(test_game_upgrade_craft_contract_u_get_error_str)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    return (1);
}

// Crafting checklist 115
FT_TEST(test_game_upgrade_craft_contract_d_lock)
{
    game_upgrade owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    return (1);
}

// Crafting checklist 116
FT_TEST(test_game_upgrade_craft_contract_d_unlock)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// Crafting checklist 117
FT_TEST(test_game_upgrade_craft_contract_d_get_id)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_id();
        return ;
    }));
    return (1);
}

// Crafting checklist 118
FT_TEST(test_game_upgrade_craft_contract_d_set_id)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_id(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 119
FT_TEST(test_game_upgrade_craft_contract_d_get_current_level)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_current_level();
        return ;
    }));
    return (1);
}

// Crafting checklist 120
FT_TEST(test_game_upgrade_craft_contract_d_set_current_level)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_current_level(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 121
FT_TEST(test_game_upgrade_craft_contract_d_add_level)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_level(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 122
FT_TEST(test_game_upgrade_craft_contract_d_sub_level)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_level(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 123
FT_TEST(test_game_upgrade_craft_contract_d_get_max_level)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_max_level();
        return ;
    }));
    return (1);
}

// Crafting checklist 124
FT_TEST(test_game_upgrade_craft_contract_d_set_max_level)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_max_level(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 125
FT_TEST(test_game_upgrade_craft_contract_d_get_modifier1)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier1();
        return ;
    }));
    return (1);
}

// Crafting checklist 126
FT_TEST(test_game_upgrade_craft_contract_d_set_modifier1)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier1(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 127
FT_TEST(test_game_upgrade_craft_contract_d_add_modifier1)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier1(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 128
FT_TEST(test_game_upgrade_craft_contract_d_sub_modifier1)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier1(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 129
FT_TEST(test_game_upgrade_craft_contract_d_get_modifier2)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier2();
        return ;
    }));
    return (1);
}

// Crafting checklist 130
FT_TEST(test_game_upgrade_craft_contract_d_set_modifier2)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier2(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 131
FT_TEST(test_game_upgrade_craft_contract_d_add_modifier2)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier2(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 132
FT_TEST(test_game_upgrade_craft_contract_d_sub_modifier2)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier2(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 133
FT_TEST(test_game_upgrade_craft_contract_d_get_modifier3)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier3();
        return ;
    }));
    return (1);
}

// Crafting checklist 134
FT_TEST(test_game_upgrade_craft_contract_d_set_modifier3)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier3(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 135
FT_TEST(test_game_upgrade_craft_contract_d_add_modifier3)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier3(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 136
FT_TEST(test_game_upgrade_craft_contract_d_sub_modifier3)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier3(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 137
FT_TEST(test_game_upgrade_craft_contract_d_get_modifier4)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier4();
        return ;
    }));
    return (1);
}

// Crafting checklist 138
FT_TEST(test_game_upgrade_craft_contract_d_set_modifier4)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier4(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 139
FT_TEST(test_game_upgrade_craft_contract_d_add_modifier4)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_modifier4(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 140
FT_TEST(test_game_upgrade_craft_contract_d_sub_modifier4)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_modifier4(1);
        return ;
    }));
    return (1);
}

// Crafting checklist 141
FT_TEST(test_game_upgrade_craft_contract_d_enable_thread_safety)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// Crafting checklist 142
FT_TEST(test_game_upgrade_craft_contract_d_disable_thread_safety)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// Crafting checklist 143
FT_TEST(test_game_upgrade_craft_contract_d_is_thread_safe)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// Crafting checklist 144
FT_TEST(test_game_upgrade_craft_contract_d_get_error)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// Crafting checklist 145
FT_TEST(test_game_upgrade_craft_contract_d_get_error_str)
{
    game_upgrade owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_SUCCESS), owner.get_error_str());
    return (1);
}
