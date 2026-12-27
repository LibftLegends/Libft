#include "test_game_crafting_argument_fixture.hpp"
#include "../../Modules/Game/game_equipment.hpp"
#include "../../Modules/Game/game_recipe_book.hpp"

// GCA-29
FT_TEST(test_game_craft_argument_prepare_craft_inventory_fresh)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;
    game_inventory valid_inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_ready_transaction(valid_inventory, prepared, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.prepare_craft(inventory, 7, 1, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, valid_inventory.count_item(11));
    return (1);
}

// GCA-30
FT_TEST(test_game_craft_argument_prepare_craft_inventory_destroyed)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;
    game_inventory valid_inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(inventory));
    FT_ASSERT_EQ(1, prepare_ready_transaction(valid_inventory, prepared, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.prepare_craft(inventory, 7, 1, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, valid_inventory.count_item(11));
    return (1);
}

// GCA-31
FT_TEST(test_game_craft_argument_prepare_craft_at_station_inventory_fresh)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;
    game_inventory valid_inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_ready_transaction(valid_inventory, prepared, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.prepare_craft_at_station(inventory, 7, 3, 1, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, valid_inventory.count_item(11));
    return (1);
}

// GCA-32
FT_TEST(test_game_craft_argument_prepare_craft_at_station_inventory_destroyed)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;
    game_inventory valid_inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(inventory));
    FT_ASSERT_EQ(1, prepare_ready_transaction(valid_inventory, prepared, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.prepare_craft_at_station(inventory, 7, 3, 1, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, valid_inventory.count_item(11));
    return (1);
}

// GCA-33
FT_TEST(test_game_craft_argument_prepare_processing_at_station_inventory_fresh)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;
    game_crafting_output_snapshot products = {};
    game_inventory valid_inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_ready_transaction(valid_inventory, prepared, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.prepare_processing_at_station(inventory, 7, 3, 1, &prepared, &products);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, valid_inventory.count_item(11));
    return (1);
}

// GCA-34
FT_TEST(test_game_craft_argument_prepare_processing_at_station_inventory_destroyed)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;
    game_crafting_output_snapshot products = {};
    game_inventory valid_inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(inventory));
    FT_ASSERT_EQ(1, prepare_ready_transaction(valid_inventory, prepared, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.prepare_processing_at_station(inventory, 7, 3, 1, &prepared, &products);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, valid_inventory.count_item(11));
    return (1);
}

// GCA-35
FT_TEST(test_game_craft_argument_commit_craft_inventory_fresh)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;
    game_inventory valid_inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_ready_transaction(valid_inventory, prepared, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_craft(inventory, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, valid_inventory.count_item(11));
    return (1);
}

// GCA-36
FT_TEST(test_game_craft_argument_commit_craft_inventory_destroyed)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;
    game_inventory valid_inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(inventory));
    FT_ASSERT_EQ(1, prepare_ready_transaction(valid_inventory, prepared, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_craft(inventory, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, valid_inventory.count_item(11));
    return (1);
}

// GCA-37
FT_TEST(test_game_craft_argument_commit_craft_prepared_transaction_fresh)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_craft(inventory, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(0, inventory.count_item(11));
    return (1);
}

// GCA-38
FT_TEST(test_game_craft_argument_commit_craft_prepared_transaction_destroyed)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(1, test_guard_destroy(prepared));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_craft(inventory, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(0, inventory.count_item(11));
    return (1);
}

// GCA-39
FT_TEST(test_game_craft_argument_commit_craft_physical_inventory_fresh)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;
    game_inventory valid_inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_ready_transaction(valid_inventory, prepared, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_craft(inventory, &prepared, 91U);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, valid_inventory.count_item(11));
    return (1);
}

// GCA-40
FT_TEST(test_game_craft_argument_commit_craft_physical_inventory_destroyed)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;
    game_inventory valid_inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(inventory));
    FT_ASSERT_EQ(1, prepare_ready_transaction(valid_inventory, prepared, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_craft(inventory, &prepared, 91U);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, valid_inventory.count_item(11));
    return (1);
}

// GCA-41
FT_TEST(test_game_craft_argument_commit_craft_physical_prepared_transaction_fresh)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_craft(inventory, &prepared, 91U);
        return ;
    }));
    FT_ASSERT_EQ(0, inventory.count_item(11));
    return (1);
}

// GCA-42
FT_TEST(test_game_craft_argument_commit_craft_physical_prepared_transaction_destroyed)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(1, test_guard_destroy(prepared));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_craft(inventory, &prepared, 91U);
        return ;
    }));
    FT_ASSERT_EQ(0, inventory.count_item(11));
    return (1);
}

// GCA-43
FT_TEST(test_game_craft_argument_commit_processing_inputs_inventory_fresh)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;
    game_inventory valid_inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_ready_transaction(valid_inventory, prepared, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_processing_inputs(inventory, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, valid_inventory.count_item(11));
    return (1);
}

// GCA-44
FT_TEST(test_game_craft_argument_commit_processing_inputs_inventory_destroyed)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;
    game_inventory valid_inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(inventory));
    FT_ASSERT_EQ(1, prepare_ready_transaction(valid_inventory, prepared, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_processing_inputs(inventory, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    FT_ASSERT_EQ(1, valid_inventory.count_item(11));
    return (1);
}

// GCA-45
FT_TEST(test_game_craft_argument_commit_processing_inputs_prepared_transaction_fresh)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_processing_inputs(inventory, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(0, inventory.count_item(11));
    return (1);
}

// GCA-46
FT_TEST(test_game_craft_argument_commit_processing_inputs_prepared_transaction_destroyed)
{
    game_crafting owner;
    game_crafting_prepared prepared;
    game_inventory inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(1, test_guard_destroy(prepared));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.commit_processing_inputs(inventory, &prepared);
        return ;
    }));
    FT_ASSERT_EQ(0, inventory.count_item(11));
    return (1);
}

// GCA-47
FT_TEST(test_game_craft_argument_craft_item_inventory_fresh)
{
    game_crafting owner;
    game_inventory inventory;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_crafting_item(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.craft_item(inventory, 7, output);
        return ;
    }));
    return (1);
}

// GCA-48
FT_TEST(test_game_craft_argument_craft_item_inventory_destroyed)
{
    game_crafting owner;
    game_inventory inventory;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(inventory));
    FT_ASSERT_EQ(1, prepare_crafting_item(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.craft_item(inventory, 7, output);
        return ;
    }));
    return (1);
}

// GCA-49
FT_TEST(test_game_craft_argument_craft_item_result_shared_handle_fresh)
{
    game_crafting owner;
    game_inventory inventory;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.craft_item(inventory, 7, output);
        return ;
    }));
    return (1);
}

// GCA-50
FT_TEST(test_game_craft_argument_craft_item_result_shared_handle_destroyed)
{
    game_crafting owner;
    game_inventory inventory;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(1, test_guard_destroy(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.craft_item(inventory, 7, output);
        return ;
    }));
    return (1);
}

// GCA-51
FT_TEST(test_game_craft_argument_craft_item_result_item_fresh)
{
    game_crafting owner;
    game_inventory inventory;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(new game_item()));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.craft_item(inventory, 7, output);
        return ;
    }));
    return (1);
}

// GCA-52
FT_TEST(test_game_craft_argument_craft_item_result_item_destroyed)
{
    game_crafting owner;
    game_inventory inventory;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output->destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.craft_item(inventory, 7, output);
        return ;
    }));
    return (1);
}

// GCA-53
FT_TEST(test_game_craft_argument_equip_shared_handle_fresh)
{
    game_equipment owner;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.equip(EQUIP_HEAD, output);
        return ;
    }));
    FT_ASSERT(!owner._head);
    return (1);
}

// GCA-54
FT_TEST(test_game_craft_argument_equip_shared_handle_destroyed)
{
    game_equipment owner;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.equip(EQUIP_HEAD, output);
        return ;
    }));
    FT_ASSERT(!owner._head);
    return (1);
}

// GCA-55
FT_TEST(test_game_craft_argument_equip_owned_item_fresh)
{
    game_equipment owner;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(new game_item()));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.equip(EQUIP_HEAD, output);
        return ;
    }));
    FT_ASSERT(!owner._head);
    return (1);
}

// GCA-56
FT_TEST(test_game_craft_argument_equip_owned_item_destroyed)
{
    game_equipment owner;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output->destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.equip(EQUIP_HEAD, output);
        return ;
    }));
    FT_ASSERT(!owner._head);
    return (1);
}

// GCA-57
FT_TEST(test_game_craft_argument_book_recipe_IDs_vector_fresh)
{
    game_recipe_book owner;
    ft_vector<uint32_t> ids;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(ids);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GCA-58
FT_TEST(test_game_craft_argument_book_recipe_IDs_vector_destroyed)
{
    game_recipe_book owner;
    ft_vector<uint32_t> ids;

    FT_ASSERT_EQ(1, test_guard_destroy(ids));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(ids);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GCA-59
FT_TEST(test_game_craft_argument_book_seed_recipe_IDs_vector_fresh)
{
    game_recipe_book owner;
    ft_vector<uint32_t> ids;
    const game_recipe_unlock_record seed = {71U, 7U};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(ids, &seed, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GCA-60
FT_TEST(test_game_craft_argument_book_seed_recipe_IDs_vector_destroyed)
{
    game_recipe_book owner;
    ft_vector<uint32_t> ids;
    const game_recipe_unlock_record seed = {71U, 7U};

    FT_ASSERT_EQ(1, test_guard_destroy(ids));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(ids, &seed, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GCA-61
FT_TEST(test_game_craft_argument_export_book_output_buffer_fresh)
{
    game_recipe_book owner;
    ft_vector<uint32_t> ids;
    ft_byte_buffer buffer;
    ft_bool known = FT_FALSE;
    const game_recipe_unlock_record seed = {71U, 7U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ids.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ids.push_back(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ids, &seed, 1U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.export_book(buffer);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(7U, &known));
    FT_ASSERT_EQ(FT_TRUE, known);
    return (1);
}

// GCA-62
FT_TEST(test_game_craft_argument_export_book_output_buffer_destroyed)
{
    game_recipe_book owner;
    ft_vector<uint32_t> ids;
    ft_byte_buffer buffer;
    ft_bool known = FT_FALSE;
    const game_recipe_unlock_record seed = {71U, 7U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ids.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ids.push_back(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ids, &seed, 1U));
    FT_ASSERT_EQ(1, test_guard_destroy(buffer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.export_book(buffer);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(7U, &known));
    FT_ASSERT_EQ(FT_TRUE, known);
    return (1);
}

// GCA-63
FT_TEST(test_game_craft_argument_import_book_input_buffer_fresh)
{
    game_recipe_book owner;
    ft_vector<uint32_t> ids;
    ft_byte_buffer buffer;
    ft_bool known = FT_FALSE;
    const game_recipe_unlock_record seed = {71U, 7U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ids.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ids.push_back(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ids, &seed, 1U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.import_book(buffer);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(7U, &known));
    FT_ASSERT_EQ(FT_TRUE, known);
    return (1);
}

// GCA-64
FT_TEST(test_game_craft_argument_import_book_input_buffer_destroyed)
{
    game_recipe_book owner;
    ft_vector<uint32_t> ids;
    ft_byte_buffer buffer;
    ft_bool known = FT_FALSE;
    const game_recipe_unlock_record seed = {71U, 7U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ids.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ids.push_back(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ids, &seed, 1U));
    FT_ASSERT_EQ(1, test_guard_destroy(buffer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.import_book(buffer);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(7U, &known));
    FT_ASSERT_EQ(FT_TRUE, known);
    return (1);
}
