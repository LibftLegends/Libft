#include "test_game_crafting_argument_fixture.hpp"

// GCA-01
FT_TEST(test_game_craft_argument_simple_recipe_ingredients_vector_fresh)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients));
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-02
FT_TEST(test_game_craft_argument_simple_recipe_ingredients_vector_destroyed)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(ingredients));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients));
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-03
FT_TEST(test_game_craft_argument_unlock_recipe_ingredients_vector_fresh)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-04
FT_TEST(test_game_craft_argument_unlock_recipe_ingredients_vector_destroyed)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(ingredients));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-05
FT_TEST(test_game_craft_argument_bound_recipe_ingredients_vector_fresh)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_crafting_item(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-06
FT_TEST(test_game_craft_argument_bound_recipe_ingredients_vector_destroyed)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(ingredients));
    FT_ASSERT_EQ(1, prepare_crafting_item(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-07
FT_TEST(test_game_craft_argument_bound_recipe_output_shared_handle_fresh)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-08
FT_TEST(test_game_craft_argument_bound_recipe_output_shared_handle_destroyed)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(1, test_guard_destroy(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-09
FT_TEST(test_game_craft_argument_bound_recipe_output_item_fresh)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(new game_item()));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-10
FT_TEST(test_game_craft_argument_bound_recipe_output_item_destroyed)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output->destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-11
FT_TEST(test_game_craft_argument_byproducts_recipe_ingredients_vector_fresh)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;
    const std::vector<game_crafting_byproduct> byproducts;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_crafting_item(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, byproducts, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-12
FT_TEST(test_game_craft_argument_byproducts_recipe_ingredients_vector_destroyed)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;
    const std::vector<game_crafting_byproduct> byproducts;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(ingredients));
    FT_ASSERT_EQ(1, prepare_crafting_item(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, byproducts, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-13
FT_TEST(test_game_craft_argument_byproducts_recipe_output_shared_handle_fresh)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;
    const std::vector<game_crafting_byproduct> byproducts;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, byproducts, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-14
FT_TEST(test_game_craft_argument_byproducts_recipe_output_shared_handle_destroyed)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;
    const std::vector<game_crafting_byproduct> byproducts;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(1, test_guard_destroy(output));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, byproducts, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-15
FT_TEST(test_game_craft_argument_byproducts_recipe_output_item_fresh)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;
    const std::vector<game_crafting_byproduct> byproducts;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(new game_item()));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, byproducts, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-16
FT_TEST(test_game_craft_argument_byproducts_recipe_output_item_destroyed)
{
    game_crafting owner;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;
    const std::vector<game_crafting_byproduct> byproducts;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output->destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_recipe(7, ft_move(ingredients), output, 1, byproducts, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1U, ingredients.size());
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    return (1);
}

// GCA-17
FT_TEST(test_game_craft_argument_query_inventory_fresh)
{
    game_crafting owner;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;
    game_inventory inventory;
    const game_crafting_missing_ingredient sentinel = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    query.missing_units = 37;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.push_back(sentinel));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe(7, inventory, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(1U, missing.size());
    FT_ASSERT_EQ(37, query.missing_units);
    return (1);
}

// GCA-18
FT_TEST(test_game_craft_argument_query_inventory_destroyed)
{
    game_crafting owner;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;
    game_inventory inventory;
    const game_crafting_missing_ingredient sentinel = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(inventory));
    query.missing_units = 37;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.push_back(sentinel));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe(7, inventory, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(1U, missing.size());
    FT_ASSERT_EQ(37, query.missing_units);
    return (1);
}

// GCA-19
FT_TEST(test_game_craft_argument_query_missing_groups_vector_fresh)
{
    game_crafting owner;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;
    game_inventory inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    query.missing_units = 37;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe(7, inventory, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(37, query.missing_units);
    return (1);
}

// GCA-20
FT_TEST(test_game_craft_argument_query_missing_groups_vector_destroyed)
{
    game_crafting owner;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;
    game_inventory inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    query.missing_units = 37;
    FT_ASSERT_EQ(1, test_guard_destroy(missing));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe(7, inventory, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(37, query.missing_units);
    return (1);
}

// GCA-21
FT_TEST(test_game_craft_argument_station_inventory_fresh)
{
    game_crafting owner;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;
    game_inventory inventory;
    const game_crafting_missing_ingredient sentinel = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    query.missing_units = 37;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.push_back(sentinel));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station(7, inventory, 3, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(1U, missing.size());
    FT_ASSERT_EQ(37, query.missing_units);
    return (1);
}

// GCA-22
FT_TEST(test_game_craft_argument_station_inventory_destroyed)
{
    game_crafting owner;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;
    game_inventory inventory;
    const game_crafting_missing_ingredient sentinel = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(inventory));
    query.missing_units = 37;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.push_back(sentinel));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station(7, inventory, 3, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(1U, missing.size());
    FT_ASSERT_EQ(37, query.missing_units);
    return (1);
}

// GCA-23
FT_TEST(test_game_craft_argument_station_missing_groups_vector_fresh)
{
    game_crafting owner;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;
    game_inventory inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    query.missing_units = 37;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station(7, inventory, 3, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(37, query.missing_units);
    return (1);
}

// GCA-24
FT_TEST(test_game_craft_argument_station_missing_groups_vector_destroyed)
{
    game_crafting owner;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;
    game_inventory inventory;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    query.missing_units = 37;
    FT_ASSERT_EQ(1, test_guard_destroy(missing));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station(7, inventory, 3, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(37, query.missing_units);
    return (1);
}

// GCA-25
FT_TEST(test_game_craft_argument_snapshot_missing_groups_vector_fresh)
{
    game_crafting owner;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;
    game_inventory_snapshot snapshot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    query.missing_units = 37;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station_snapshot(7, snapshot, 3, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(37, query.missing_units);
    return (1);
}

// GCA-26
FT_TEST(test_game_craft_argument_snapshot_missing_groups_vector_destroyed)
{
    game_crafting owner;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;
    game_inventory_snapshot snapshot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    query.missing_units = 37;
    FT_ASSERT_EQ(1, test_guard_destroy(missing));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station_snapshot(7, snapshot, 3, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(37, query.missing_units);
    return (1);
}

// GCA-27
FT_TEST(test_game_craft_argument_batch_missing_groups_vector_fresh)
{
    game_crafting owner;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;
    game_inventory_snapshot snapshot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    query.missing_units = 37;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station_snapshot(7, snapshot, 3, 2, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(37, query.missing_units);
    return (1);
}

// GCA-28
FT_TEST(test_game_craft_argument_batch_missing_groups_vector_destroyed)
{
    game_crafting owner;
    game_crafting_query_result query = {};
    ft_vector<game_crafting_missing_ingredient> missing;
    game_inventory_snapshot snapshot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    query.missing_units = 37;
    FT_ASSERT_EQ(1, test_guard_destroy(missing));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.query_recipe_at_station_snapshot(7, snapshot, 3, 2, &query, &missing);
        return ;
    }));
    FT_ASSERT_EQ(37, query.missing_units);
    return (1);
}
