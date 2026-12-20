#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_crafting.hpp"

// Crafting checklist 71
FT_TEST(test_game_crafting_prepared_craft_contract_u_initialize)
{
    game_crafting_prepared owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_FALSE, owner.is_ready());
    return (1);
}

// Crafting checklist 72
FT_TEST(test_game_crafting_prepared_craft_contract_d_initialize)
{
    game_crafting_prepared owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_FALSE, owner.is_ready());
    return (1);
}

// Crafting checklist 73
FT_TEST(test_game_crafting_prepared_craft_contract_u_destroy)
{
    game_crafting_prepared owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// Crafting checklist 74
FT_TEST(test_game_crafting_prepared_craft_contract_d_destroy)
{
    game_crafting_prepared owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// Crafting checklist 75
FT_TEST(test_game_crafting_prepared_craft_contract_u_is_ready)
{
    game_crafting_prepared owner;

    FT_ASSERT_EQ(FT_FALSE, owner.is_ready());
    return (1);
}

// Crafting checklist 76
FT_TEST(test_game_crafting_prepared_craft_contract_d_is_ready)
{
    game_crafting_prepared owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_ready());
    return (1);
}

// Crafting checklist 77
FT_TEST(test_game_crafting_prepared_craft_contract_i_initialize)
{
    game_crafting_prepared owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.initialize());
    FT_ASSERT_EQ(FT_FALSE, owner.is_ready());
    return (1);
}

// Crafting checklist 146
FT_TEST(test_game_crafting_ingredient_craft_contract_invalid_id)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 3, 2));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.initialize(0, 3, 2));
    FT_ASSERT_EQ(11, owner.get_item_id());
    FT_ASSERT_EQ(3, owner.get_count());
    FT_ASSERT_EQ(2, owner.get_rarity());
    return (1);
}

// Crafting checklist 147
FT_TEST(test_game_crafting_ingredient_craft_contract_invalid_count)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 3, 2));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.initialize(7, 0, 2));
    FT_ASSERT_EQ(11, owner.get_item_id());
    FT_ASSERT_EQ(3, owner.get_count());
    FT_ASSERT_EQ(2, owner.get_rarity());
    return (1);
}

// Crafting checklist 148
FT_TEST(test_game_crafting_ingredient_craft_contract_invalid_rarity)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 3, 2));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.initialize(7, 3, -2));
    FT_ASSERT_EQ(11, owner.get_item_id());
    FT_ASSERT_EQ(3, owner.get_count());
    FT_ASSERT_EQ(2, owner.get_rarity());
    return (1);
}

// Crafting checklist 149
FT_TEST(test_game_crafting_ingredient_craft_contract_duplicate_alternatives)
{
    game_crafting_ingredient owner;
    const int32_t ids[] = {7, 7};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 3, 2));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.initialize_alternatives(ids, 2U, 1, 0));
    FT_ASSERT_EQ(11, owner.get_item_id());
    FT_ASSERT_EQ(3, owner.get_count());
    FT_ASSERT_EQ(2, owner.get_rarity());
    return (1);
}

// Crafting checklist 150
FT_TEST(test_game_crafting_ingredient_craft_contract_invalid_tag)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 3, 2));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.initialize_tag(0, 1));
    FT_ASSERT_EQ(11, owner.get_item_id());
    FT_ASSERT_EQ(3, owner.get_count());
    FT_ASSERT_EQ(2, owner.get_rarity());
    return (1);
}

// Crafting checklist 151
FT_TEST(test_game_crafting_ingredient_craft_contract_alternative_past_end)
{
    game_crafting_ingredient owner;
    const int32_t ids[] = {7, 9};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_alternatives(ids, 2U, 2, 1));
    FT_ASSERT_EQ(0, owner.get_alternative_item_id(
        game_crafting_ingredient::MAX_ALTERNATIVE_ITEM_IDS));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(9, owner.get_alternative_item_id(1U));
    return (1);
}

// Crafting checklist 162
FT_TEST(test_game_crafting_ingredient_craft_contract_copy_fresh)
{
    game_crafting_ingredient owner;
    game_crafting_ingredient source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(source);
        return ;
    }));
    return (1);
}

// Crafting checklist 163
FT_TEST(test_game_crafting_ingredient_craft_contract_move_init_fresh)
{
    game_crafting_ingredient owner;
    game_crafting_ingredient source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(static_cast<game_crafting_ingredient &&>(source));
        return ;
    }));
    return (1);
}

// Crafting checklist 164
FT_TEST(test_game_crafting_ingredient_craft_contract_move_fresh)
{
    game_crafting_ingredient owner;
    game_crafting_ingredient source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.move(source);
        return ;
    }));
    return (1);
}

// Crafting checklist 165
FT_TEST(test_game_crafting_craft_contract_move_fresh)
{
    game_crafting owner;
    game_crafting source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.move(source);
        return ;
    }));
    return (1);
}

// Crafting checklist 166
FT_TEST(test_game_crafting_craft_contract_move_destroyed)
{
    game_crafting owner;
    game_crafting source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}
