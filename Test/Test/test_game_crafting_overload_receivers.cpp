#include "test_game_crafting_argument_fixture.hpp"
#include "../../Modules/Game/game_equipment.hpp"

// Crafting checklist 1
FT_TEST(test_game_equipment_get_item_const_uninitialised_aborts)
{
    const game_equipment owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_item(EQUIP_HEAD);
        return ;
    }));
    return (1);
}

// Crafting checklist 2
FT_TEST(test_game_crafting_register_item_tag_uninitialised_aborts)
{
    game_crafting owner;
    const int32_t members[] = {11, 12};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_item_tag(5, members, 2U);
        return ;
    }));
    return (1);
}

// Crafting checklist 3
FT_TEST(test_game_crafting_register_item_tag_destroyed_aborts)
{
    game_crafting owner;
    const int32_t members[] = {11, 12};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_item_tag(5, members, 2U);
        return ;
    }));
    return (1);
}

// Crafting checklist 4
FT_TEST(test_game_crafting_register_recipe_with_unlock_uninitialised_aborts)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;

    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    return (1);
}

// Crafting checklist 5
FT_TEST(test_game_crafting_register_recipe_with_unlock_destroyed_aborts)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    return (1);
}

// Crafting checklist 6
FT_TEST(test_game_crafting_register_recipe_with_output_uninitialised_aborts)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(1, prepare_crafting_item(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    return (1);
}

// Crafting checklist 7
FT_TEST(test_game_crafting_register_recipe_with_output_destroyed_aborts)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(1, prepare_crafting_item(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    return (1);
}

// Crafting checklist 8
FT_TEST(test_game_crafting_register_recipe_with_byproducts_uninitialised_aborts)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;
    const std::vector<game_crafting_byproduct> byproducts;

    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(1, prepare_crafting_item(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, byproducts, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    return (1);
}

// Crafting checklist 9
FT_TEST(test_game_crafting_register_recipe_with_byproducts_destroyed_aborts)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;
    const std::vector<game_crafting_byproduct> byproducts;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(1, prepare_crafting_item(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, byproducts, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    return (1);
}

// Crafting checklist 10
FT_TEST(test_game_crafting_unlock_recipe_uninitialised_aborts)
{
    game_crafting owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock_recipe(7);
        return ;
    }));
    return (1);
}

// Crafting checklist 11
FT_TEST(test_game_crafting_unlock_recipe_destroyed_aborts)
{
    game_crafting owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock_recipe(7);
        return ;
    }));
    return (1);
}

// Crafting checklist 12
FT_TEST(test_game_crafting_lock_recipe_uninitialised_aborts)
{
    game_crafting owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock_recipe(7);
        return ;
    }));
    return (1);
}

// Crafting checklist 13
FT_TEST(test_game_crafting_lock_recipe_destroyed_aborts)
{
    game_crafting owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock_recipe(7);
        return ;
    }));
    return (1);
}

// Crafting checklist 14
FT_TEST(test_game_crafting_is_recipe_unlocked_uninitialised_aborts)
{
    game_crafting owner;
    ft_bool unlocked = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_recipe_unlocked(7, &unlocked);
        return ;
    }));
    return (1);
}

// Crafting checklist 15
FT_TEST(test_game_crafting_is_recipe_unlocked_destroyed_aborts)
{
    game_crafting owner;
    ft_bool unlocked = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_recipe_unlocked(7, &unlocked);
        return ;
    }));
    return (1);
}

// Crafting checklist 16
FT_TEST(test_game_crafting_query_recipe_uninitialised_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.initialize());
    query.missing_units = 71;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe(7, inventory, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(71, query.missing_units);
    return (1);
}

// Crafting checklist 17
FT_TEST(test_game_crafting_query_recipe_destroyed_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.initialize());
    query.missing_units = 71;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe(7, inventory, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(71, query.missing_units);
    return (1);
}

// Crafting checklist 18
FT_TEST(test_game_crafting_set_recipe_station_uninitialised_aborts)
{
    game_crafting owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_recipe_station(7, 3);
        return ;
    }));
    return (1);
}

// Crafting checklist 19
FT_TEST(test_game_crafting_set_recipe_station_destroyed_aborts)
{
    game_crafting owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_recipe_station(7, 3);
        return ;
    }));
    return (1);
}

// Crafting checklist 20
FT_TEST(test_game_crafting_query_recipe_at_station_uninitialised_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.initialize());
    query.missing_units = 71;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station(7, inventory, 3, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(71, query.missing_units);
    return (1);
}

// Crafting checklist 21
FT_TEST(test_game_crafting_query_recipe_at_station_destroyed_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.initialize());
    query.missing_units = 71;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station(7, inventory, 3, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(71, query.missing_units);
    return (1);
}

// Crafting checklist 22
FT_TEST(test_game_crafting_query_recipe_at_station_snapshot_uninitialised_aborts)
{
    game_crafting owner;
    game_inventory_snapshot snapshot = {};
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.initialize());
    query.missing_units = 71;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station_snapshot(7, snapshot, 3, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(71, query.missing_units);
    return (1);
}

// Crafting checklist 23
FT_TEST(test_game_crafting_query_recipe_at_station_snapshot_destroyed_aborts)
{
    game_crafting owner;
    game_inventory_snapshot snapshot = {};
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.initialize());
    query.missing_units = 71;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station_snapshot(7, snapshot, 3, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(71, query.missing_units);
    return (1);
}

// Crafting checklist 24
FT_TEST(test_game_crafting_query_recipe_at_station_snapshot_batch_uninitialised_aborts)
{
    game_crafting owner;
    game_inventory_snapshot snapshot = {};
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.initialize());
    query.missing_units = 71;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station_snapshot(7, snapshot, 3, 2, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(71, query.missing_units);
    return (1);
}

// Crafting checklist 25
FT_TEST(test_game_crafting_query_recipe_at_station_snapshot_batch_destroyed_aborts)
{
    game_crafting owner;
    game_inventory_snapshot snapshot = {};
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.initialize());
    query.missing_units = 71;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station_snapshot(7, snapshot, 3, 2, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(71, query.missing_units);
    return (1);
}

// Crafting checklist 26
FT_TEST(test_game_crafting_query_recipe_output_snapshot_uninitialised_aborts)
{
    game_crafting owner;
    game_crafting_output_snapshot products = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_output_snapshot(7, 2, &products);
        return ;
    }));
    return (1);
}

// Crafting checklist 27
FT_TEST(test_game_crafting_query_recipe_output_snapshot_destroyed_aborts)
{
    game_crafting owner;
    game_crafting_output_snapshot products = {};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_output_snapshot(7, 2, &products);
        return ;
    }));
    return (1);
}

// Crafting checklist 28
FT_TEST(test_game_crafting_prepare_craft_uninitialised_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_prepared prepared;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepared.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.prepare_craft(inventory, 7, 1, &prepared);
        return ;
    }));
    return (1);
}

// Crafting checklist 29
FT_TEST(test_game_crafting_prepare_craft_destroyed_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_prepared prepared;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepared.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.prepare_craft(inventory, 7, 1, &prepared);
        return ;
    }));
    return (1);
}

// Crafting checklist 30
FT_TEST(test_game_crafting_prepare_craft_at_station_uninitialised_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_prepared prepared;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepared.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.prepare_craft_at_station(inventory, 7, 3, 1, &prepared);
        return ;
    }));
    return (1);
}

// Crafting checklist 31
FT_TEST(test_game_crafting_prepare_craft_at_station_destroyed_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_prepared prepared;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepared.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.prepare_craft_at_station(inventory, 7, 3, 1, &prepared);
        return ;
    }));
    return (1);
}

// Crafting checklist 32
FT_TEST(test_game_crafting_prepare_processing_at_station_uninitialised_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_output_snapshot products = {};
    game_crafting_prepared prepared;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepared.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.prepare_processing_at_station(inventory, 7, 3, 1, &prepared, &products);
        return ;
    }));
    return (1);
}

// Crafting checklist 33
FT_TEST(test_game_crafting_prepare_processing_at_station_destroyed_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_output_snapshot products = {};
    game_crafting_prepared prepared;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepared.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.prepare_processing_at_station(inventory, 7, 3, 1, &prepared, &products);
        return ;
    }));
    return (1);
}

// Crafting checklist 34
FT_TEST(test_game_crafting_commit_craft_uninitialised_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_prepared prepared;

    FT_ASSERT_EQ(1, prepare_ready_transaction(inventory, prepared, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_craft(inventory, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, inventory.count_item(11));
    return (1);
}

// Crafting checklist 35
FT_TEST(test_game_crafting_commit_craft_destroyed_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_prepared prepared;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, prepare_ready_transaction(inventory, prepared, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_craft(inventory, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, inventory.count_item(11));
    return (1);
}

// Crafting checklist 36
FT_TEST(test_game_crafting_commit_craft_instance_id_uninitialised_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_prepared prepared;

    FT_ASSERT_EQ(1, prepare_ready_transaction(inventory, prepared, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_craft(inventory, &prepared, 91U);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, inventory.count_item(11));
    return (1);
}

// Crafting checklist 37
FT_TEST(test_game_crafting_commit_craft_instance_id_destroyed_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_prepared prepared;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, prepare_ready_transaction(inventory, prepared, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_craft(inventory, &prepared, 91U);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, inventory.count_item(11));
    return (1);
}

// Crafting checklist 38
FT_TEST(test_game_crafting_commit_processing_inputs_uninitialised_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_prepared prepared;

    FT_ASSERT_EQ(1, prepare_ready_transaction(inventory, prepared, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_processing_inputs(inventory, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, inventory.count_item(11));
    return (1);
}

// Crafting checklist 39
FT_TEST(test_game_crafting_commit_processing_inputs_destroyed_aborts)
{
    game_crafting owner;
    game_inventory inventory;
    game_crafting_prepared prepared;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, prepare_ready_transaction(inventory, prepared, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_processing_inputs(inventory, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, inventory.count_item(11));
    return (1);
}
