#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_data_catalog.hpp"
#include "../../Modules/Game/game_economy_table.hpp"
#include "test_game_allocation_fixture.hpp"

// GEA-078
FT_TEST(test_game_economy_failure_initialize_price_definitions)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        return (owner.initialize());
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.get_price_definitions().size());
    FT_ASSERT_EQ(0U, owner.get_rarity_bands().size());
    FT_ASSERT_EQ(0U, owner.get_vendor_profiles().size());
    FT_ASSERT_EQ(0U, owner.get_currency_rates().size());
    return (1);
}

// GEA-081
FT_TEST(test_game_economy_failure_initialize_rarity_bands)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, check_game_allocation_failure(2U, [&]()
    {
        return (owner.initialize());
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.get_price_definitions().size());
    FT_ASSERT_EQ(0U, owner.get_rarity_bands().size());
    FT_ASSERT_EQ(0U, owner.get_vendor_profiles().size());
    FT_ASSERT_EQ(0U, owner.get_currency_rates().size());
    return (1);
}

// GEA-084
FT_TEST(test_game_economy_failure_initialize_vendor_profiles)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, check_game_allocation_failure(3U, [&]()
    {
        return (owner.initialize());
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.get_price_definitions().size());
    FT_ASSERT_EQ(0U, owner.get_rarity_bands().size());
    FT_ASSERT_EQ(0U, owner.get_vendor_profiles().size());
    FT_ASSERT_EQ(0U, owner.get_currency_rates().size());
    return (1);
}

// GEA-087
FT_TEST(test_game_economy_failure_initialize_currency_rates)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, check_game_allocation_failure(4U, [&]()
    {
        return (owner.initialize());
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.get_price_definitions().size());
    FT_ASSERT_EQ(0U, owner.get_rarity_bands().size());
    FT_ASSERT_EQ(0U, owner.get_vendor_profiles().size());
    FT_ASSERT_EQ(0U, owner.get_currency_rates().size());
    return (1);
}

// GEA-096
FT_TEST(test_game_economy_failure_growth_item_definition)
{
    game_data_catalog owner;
    game_item_definition extra;
    int32_t id = 1;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const ft_size_t capacity = owner.get_item_definitions().capacity();
    FT_ASSERT(capacity > 0U);
    while (owner.get_item_definitions().size() < capacity)
    {
        game_item_definition record;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, record.initialize(id, 1, 25, 1, 1, id + 5, 0));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_item_definition(record));
        ++id;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, extra.initialize(id, 1, 25, 1, 1, id + 5, 0));
    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        return (owner.register_item_definition(extra));
    }));
    FT_ASSERT_EQ(capacity, owner.get_item_definitions().size());
    FT_ASSERT_EQ(capacity, owner.get_item_definitions().capacity());
    int32_t key = 1;
    while (key <= id)
    {
        game_item_definition output;

        if (key == id)
            FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_item_definition(extra));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_item_definition(key, output));
        FT_ASSERT_EQ(key, output.get_item_id());
        FT_ASSERT_EQ(key + 5, output.get_weight());
        ++key;
    }
    FT_ASSERT_EQ(capacity + 1U, owner.get_item_definitions().size());
    return (1);
}

// GEA-098
FT_TEST(test_game_economy_failure_growth_rarity_band)
{
    game_economy_table owner;
    game_rarity_band extra;
    int32_t id = 1;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const ft_size_t capacity = owner.get_rarity_bands().capacity();
    FT_ASSERT(capacity > 0U);
    while (owner.get_rarity_bands().size() < capacity)
    {
        game_rarity_band record;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, record.initialize(id, id + 0.5));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_rarity_band(record));
        ++id;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, extra.initialize(id, id + 0.5));
    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        return (owner.register_rarity_band(extra));
    }));
    FT_ASSERT_EQ(capacity, owner.get_rarity_bands().size());
    FT_ASSERT_EQ(capacity, owner.get_rarity_bands().capacity());
    int32_t key = 1;
    while (key <= id)
    {
        game_rarity_band output;

        if (key == id)
            FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_rarity_band(extra));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_rarity_band(key, output));
        FT_ASSERT_EQ(key, output.get_rarity());
        FT_ASSERT_DOUBLE_EQ(key + 0.5, output.get_value_multiplier());
        ++key;
    }
    FT_ASSERT_EQ(capacity + 1U, owner.get_rarity_bands().size());
    return (1);
}

// GEA-097
FT_TEST(test_game_economy_failure_recipe_ingredient_copy)
{
    game_data_catalog owner;
    game_recipe_blueprint source;
    game_recipe_blueprint output;
    ft_vector<game_crafting_ingredient> ingredients;
    int32_t id = 1;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ingredients.initialize());
    while (id <= 16)
    {
        game_crafting_ingredient ingredient;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, ingredient.initialize(id, id + 2, 1));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ingredients.push_back(ingredient));
        ++id;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(17, 18, ingredients));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_recipe(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        return (owner.fetch_recipe(17, output));
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, output._initialised_state);
    FT_ASSERT_EQ(1U, owner.get_recipes().size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_recipe(17, output));
    FT_ASSERT_EQ(17, output.get_recipe_id());
    FT_ASSERT_EQ(18, output.get_result_item_id());
    FT_ASSERT_EQ(16U, output.get_ingredients().size());
    ft_size_t index = 0;
    while (index < 16U)
    {
        const game_crafting_ingredient &ingredient = output.get_ingredients()[index];

        FT_ASSERT_EQ(static_cast<int32_t>(index) + 1, ingredient.get_item_id());
        FT_ASSERT_EQ(static_cast<int32_t>(index) + 3, ingredient.get_count());
        ++index;
    }
    return (1);
}

// GEA-099
FT_TEST(test_game_economy_failure_fetch_currency_lock)
{
    game_economy_table owner;
    game_currency_rate source;
    game_currency_rate output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(17, 1.5, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_currency_rate(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(9, 0.5, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.enable_thread_safety());
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = owner.fetch_currency_rate(17, output);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(9, output.get_currency_id());
    FT_ASSERT_DOUBLE_EQ(0.5, output.get_rate_to_base());
    FT_ASSERT_EQ(3, output.get_display_precision());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.fetch_currency_rate(17, output));
    FT_ASSERT_EQ(17, output.get_currency_id());
    FT_ASSERT_DOUBLE_EQ(1.5, output.get_rate_to_base());
    FT_ASSERT_EQ(2, output.get_display_precision());
    return (1);
}
