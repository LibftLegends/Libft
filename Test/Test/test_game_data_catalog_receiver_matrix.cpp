#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_data_catalog.hpp"

// Catalog 1
FT_TEST(test_game_data_catalog_receiver_matrix_get_item_definitions_destroyed)
{
    game_data_catalog owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_item_definitions();
        return ;
    }));
    return (1);
}

// Catalog 2
FT_TEST(test_game_data_catalog_receiver_matrix_get_item_definitions_const_destroyed)
{
    game_data_catalog owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_data_catalog &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_item_definitions();
        return ;
    }));
    return (1);
}

// Catalog 3
FT_TEST(test_game_data_catalog_receiver_matrix_get_recipes_destroyed)
{
    game_data_catalog owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_recipes();
        return ;
    }));
    return (1);
}

// Catalog 4
FT_TEST(test_game_data_catalog_receiver_matrix_get_recipes_const_destroyed)
{
    game_data_catalog owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_data_catalog &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_recipes();
        return ;
    }));
    return (1);
}

// Catalog 5
FT_TEST(test_game_data_catalog_receiver_matrix_get_loadouts_destroyed)
{
    game_data_catalog owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_loadouts();
        return ;
    }));
    return (1);
}

// Catalog 6
FT_TEST(test_game_data_catalog_receiver_matrix_get_loadouts_const_destroyed)
{
    game_data_catalog owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_data_catalog &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_loadouts();
        return ;
    }));
    return (1);
}

// Catalog 7
FT_TEST(test_game_data_catalog_receiver_matrix_register_item_definition_destroyed)
{
    game_data_catalog owner;
    game_item_definition value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_item_definition(value);
        return ;
    }));
    return (1);
}

// Catalog 8
FT_TEST(test_game_data_catalog_receiver_matrix_register_recipe_destroyed)
{
    game_data_catalog owner;
    game_recipe_blueprint value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(value);
        return ;
    }));
    return (1);
}

// Catalog 9
FT_TEST(test_game_data_catalog_receiver_matrix_register_loadout_destroyed)
{
    game_data_catalog owner;
    game_loadout_blueprint value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_loadout(value);
        return ;
    }));
    return (1);
}

// Catalog 10
FT_TEST(test_game_data_catalog_receiver_matrix_fetch_item_definition_destroyed)
{
    game_data_catalog owner;
    game_item_definition value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.fetch_item_definition(1, value);
        return ;
    }));
    return (1);
}

// Catalog 11
FT_TEST(test_game_data_catalog_receiver_matrix_fetch_recipe_destroyed)
{
    game_data_catalog owner;
    game_recipe_blueprint value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.fetch_recipe(1, value);
        return ;
    }));
    return (1);
}

// Catalog 12
FT_TEST(test_game_data_catalog_receiver_matrix_fetch_loadout_destroyed)
{
    game_data_catalog owner;
    game_loadout_blueprint value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.fetch_loadout(1, value);
        return ;
    }));
    return (1);
}

// Catalog 13
FT_TEST(test_game_data_catalog_receiver_matrix_enable_thread_safety_destroyed)
{
    game_data_catalog owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// Catalog 14
FT_TEST(test_game_data_catalog_receiver_matrix_disable_thread_safety_destroyed)
{
    game_data_catalog owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// Catalog 15
FT_TEST(test_game_data_catalog_receiver_matrix_is_thread_safe_destroyed)
{
    game_data_catalog owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// Catalog 16
FT_TEST(test_game_data_catalog_receiver_matrix_get_error_destroyed)
{
    game_data_catalog owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    game_data_catalog::set_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    game_data_catalog::set_error(FT_ERR_SUCCESS);
    return (1);
}

// Catalog 17
FT_TEST(test_game_data_catalog_receiver_matrix_get_error_str_destroyed)
{
    game_data_catalog owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    game_data_catalog::set_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_NOT_FOUND), owner.get_error_str());
    game_data_catalog::set_error(FT_ERR_SUCCESS);
    return (1);
}

// Catalog 18
FT_TEST(test_game_item_definition_receiver_matrix_get_item_id_destroyed)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_item_id();
        return ;
    }));
    return (1);
}

// Catalog 19
FT_TEST(test_game_item_definition_receiver_matrix_set_item_id_destroyed)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_item_id(1);
        return ;
    }));
    return (1);
}

// Catalog 20
FT_TEST(test_game_item_definition_receiver_matrix_get_rarity_destroyed)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_rarity();
        return ;
    }));
    return (1);
}

// Catalog 21
FT_TEST(test_game_item_definition_receiver_matrix_set_rarity_destroyed)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_rarity(1);
        return ;
    }));
    return (1);
}

// Catalog 22
FT_TEST(test_game_item_definition_receiver_matrix_get_max_stack_destroyed)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_max_stack();
        return ;
    }));
    return (1);
}

// Catalog 23
FT_TEST(test_game_item_definition_receiver_matrix_set_max_stack_destroyed)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_max_stack(1);
        return ;
    }));
    return (1);
}

// Catalog 24
FT_TEST(test_game_item_definition_receiver_matrix_get_width_destroyed)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_width();
        return ;
    }));
    return (1);
}

// Catalog 25
FT_TEST(test_game_item_definition_receiver_matrix_set_width_destroyed)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_width(1);
        return ;
    }));
    return (1);
}

// Catalog 26
FT_TEST(test_game_item_definition_receiver_matrix_get_height_destroyed)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_height();
        return ;
    }));
    return (1);
}

// Catalog 27
FT_TEST(test_game_item_definition_receiver_matrix_set_height_destroyed)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_height(1);
        return ;
    }));
    return (1);
}

// Catalog 28
FT_TEST(test_game_item_definition_receiver_matrix_get_weight_destroyed)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_weight();
        return ;
    }));
    return (1);
}

// Catalog 29
FT_TEST(test_game_item_definition_receiver_matrix_set_weight_destroyed)
{
    game_item_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_weight(1);
        return ;
    }));
    return (1);
}
