#ifndef TEST_GAME_CRAFTING_ARGUMENT_FIXTURE_HPP
#define TEST_GAME_CRAFTING_ARGUMENT_FIXTURE_HPP

#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_crafting.hpp"
#include "../../Modules/Template/move.hpp"

static int32_t prepare_recipe_ingredients(ft_vector<game_crafting_ingredient> &ingredients)
{
    game_crafting_ingredient ingredient;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ingredients.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ingredient.initialize(11, 1, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ingredients.push_back(ingredient));
    return (1);
}

static int32_t prepare_crafting_item(ft_sharedptr<game_item> &output)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output->initialize());
    output->set_item_id(23);
    output->set_max_stack(16);
    output->set_stack_size(1);
    output->set_width(1);
    output->set_height(1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output->get_error());
    return (1);
}

static inline int32_t prepare_ready_transaction(game_inventory &inventory,
    game_crafting_prepared &prepared, ft_bool processing)
{
    game_crafting factory;
    ft_vector<game_crafting_ingredient> ingredients;
    ft_sharedptr<game_item> output;
    ft_sharedptr<game_item> input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, factory.initialize());
    FT_ASSERT_EQ(1, prepare_recipe_ingredients(ingredients));
    FT_ASSERT_EQ(1, prepare_crafting_item(output));
    FT_ASSERT_EQ(1, prepare_crafting_item(input));
    input->set_item_id(11);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.add_item(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, factory.register_recipe(7, ft_move(ingredients), output, 1));
    if (processing)
    {
        game_crafting_output_snapshot products = {};

        FT_ASSERT_EQ(FT_ERR_SUCCESS, factory.prepare_processing_at_station(
            inventory, 7, 0, 1, &prepared, &products));
    }
    else
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, factory.prepare_craft(inventory, 7, 1, &prepared));
    }
    FT_ASSERT_EQ(FT_TRUE, prepared.is_ready());
    return (1);
}

#endif
