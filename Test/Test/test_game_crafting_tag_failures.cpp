#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_crafting.hpp"
#include "../../Modules/Template/move.hpp"

// Crafting checklist 152
FT_TEST(test_game_crafting_register_item_tag_rejects_duplicate_members)
{
    game_crafting owner;
    const int32_t first[] = {7, 11};
    const int32_t duplicates[] = {30, 42, 30};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_item_tag(1, first, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_item_tag(2, duplicates, 3U));
    FT_ASSERT_EQ(1U, owner._item_tag_count);
    FT_ASSERT_EQ(1, owner._item_tag_ids[0]);
    FT_ASSERT_EQ(11, owner._item_tag_members[0][1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_item_tag(2, duplicates, 2U));
    FT_ASSERT_EQ(2U, owner._item_tag_count);
    return (1);
}

// Crafting checklist 153
FT_TEST(test_game_crafting_register_item_tag_rejects_after_recipe_registration)
{
    game_crafting owner;
    game_crafting_ingredient ingredient;
    ft_vector<game_crafting_ingredient> ingredients;
    const int32_t members[] = {3, 5};
    ft_bool unlocked = FT_FALSE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_item_tag(1, members, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ingredient.initialize_tag(1, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ingredients.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ingredients.push_back(ingredient));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_recipe(7, ft_move(ingredients)));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.register_item_tag(2, members, 2U));
    FT_ASSERT_EQ(1U, owner._item_tag_count);
    FT_ASSERT_EQ(1, owner._item_tag_ids[0]);
    FT_ASSERT_EQ(1U, owner.get_recipes().size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_unlocked(7, &unlocked));
    FT_ASSERT_EQ(FT_TRUE, unlocked);
    return (1);
}

// Crafting checklist 154
FT_TEST(test_game_crafting_register_recipe_rejects_unknown_ingredient_tag)
{
    game_crafting owner;
    game_crafting_ingredient ingredient;
    ft_vector<game_crafting_ingredient> ingredients;
    const int32_t members[] = {3, 5};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ingredient.initialize_tag(8, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ingredients.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ingredients.push_back(ingredient));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.register_recipe(7, ft_move(ingredients)));
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    FT_ASSERT_EQ(0U, owner._unlocked_recipes.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_item_tag(8, members, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_recipe(7, ft_move(ingredients)));
    FT_ASSERT_EQ(1U, owner.get_recipes().size());
    return (1);
}
