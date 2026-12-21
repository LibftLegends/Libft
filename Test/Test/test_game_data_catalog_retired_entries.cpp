#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_data_catalog.hpp"

FT_TEST(test_game_item_definition_retired_get_slot_requirement)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_slot_requirement();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_item_definition_retired_set_slot_requirement)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_slot_requirement(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_item_definition_retired_enable_thread_safety)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

FT_TEST(test_game_item_definition_retired_disable_thread_safety)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

FT_TEST(test_game_item_definition_retired_is_thread_safe)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

FT_TEST(test_game_item_definition_retired_get_error)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

FT_TEST(test_game_item_definition_retired_get_error_str)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_SUCCESS), owner.get_error_str());
    return (1);
}

FT_TEST(test_game_recipe_blueprint_retired_get_ingredients_const)
{
    game_recipe_blueprint owner;
    const game_recipe_blueprint &view = owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_ingredients();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_recipe_blueprint_retired_disable_thread_safety)
{
    game_recipe_blueprint owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

FT_TEST(test_game_recipe_blueprint_retired_is_thread_safe)
{
    game_recipe_blueprint owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

FT_TEST(test_game_loadout_entry_retired_get_slot)
{
    game_loadout_entry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_slot();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_loadout_entry_retired_set_slot)
{
    game_loadout_entry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_slot(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_loadout_entry_retired_get_item_id)
{
    game_loadout_entry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_item_id();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_loadout_entry_retired_set_item_id)
{
    game_loadout_entry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_item_id(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_loadout_entry_retired_get_quantity)
{
    game_loadout_entry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_quantity();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_loadout_entry_retired_set_quantity)
{
    game_loadout_entry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_quantity(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_loadout_entry_retired_enable_thread_safety)
{
    game_loadout_entry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

FT_TEST(test_game_loadout_entry_retired_disable_thread_safety)
{
    game_loadout_entry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

FT_TEST(test_game_loadout_entry_retired_is_thread_safe)
{
    game_loadout_entry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

FT_TEST(test_game_loadout_entry_retired_get_error)
{
    game_loadout_entry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

FT_TEST(test_game_loadout_entry_retired_get_error_str)
{
    game_loadout_entry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_SUCCESS), owner.get_error_str());
    return (1);
}

FT_TEST(test_game_loadout_blueprint_retired_get_loadout_id)
{
    game_loadout_blueprint owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_loadout_id();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_loadout_blueprint_retired_set_loadout_id)
{
    game_loadout_blueprint owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_loadout_id(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_loadout_blueprint_retired_get_entries)
{
    game_loadout_blueprint owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_entries();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_loadout_blueprint_retired_get_entries_const)
{
    game_loadout_blueprint owner;
    const game_loadout_blueprint &view = owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_entries();
        return ;
    }));
    return (1);
}

FT_TEST(test_game_loadout_blueprint_retired_set_entries)
{
    game_loadout_blueprint owner;
    ft_vector<game_loadout_entry> entries;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_entries(entries);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_loadout_blueprint_retired_enable_thread_safety)
{
    game_loadout_blueprint owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

FT_TEST(test_game_loadout_blueprint_retired_disable_thread_safety)
{
    game_loadout_blueprint owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

FT_TEST(test_game_loadout_blueprint_retired_is_thread_safe)
{
    game_loadout_blueprint owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

FT_TEST(test_game_loadout_blueprint_retired_get_error)
{
    game_loadout_blueprint owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

FT_TEST(test_game_loadout_blueprint_retired_get_error_str)
{
    game_loadout_blueprint owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_SUCCESS), owner.get_error_str());
    return (1);
}
