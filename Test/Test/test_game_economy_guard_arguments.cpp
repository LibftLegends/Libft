#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_data_catalog.hpp"
#include "../../Modules/Game/game_economy_table.hpp"

// A lock attempt would fail and return normally, exposing late validation.
template <typename Operation>
static int32_t check_economy_prelock(Operation operation)
{
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t aborted = test_guard_abort(operation);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    return (aborted);
}

// GEA-054
FT_TEST(test_game_economy_guard_data_catalog_register_item_definition_fresh)
{
    game_data_catalog owner;
    game_item_definition argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_item_definition(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_item_definitions().size());
    return (1);
}

// GEA-055
FT_TEST(test_game_economy_guard_data_catalog_register_item_definition_destroyed)
{
    game_data_catalog owner;
    game_item_definition argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_item_definition(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_item_definitions().size());
    return (1);
}

// GEA-056
FT_TEST(test_game_economy_guard_data_catalog_register_recipe_fresh)
{
    game_data_catalog owner;
    game_recipe_blueprint argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_recipe(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    return (1);
}

// GEA-057
FT_TEST(test_game_economy_guard_data_catalog_register_recipe_destroyed)
{
    game_data_catalog owner;
    game_recipe_blueprint argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_recipe(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_recipes().size());
    return (1);
}

// GEA-058
FT_TEST(test_game_economy_guard_data_catalog_register_loadout_fresh)
{
    game_data_catalog owner;
    game_loadout_blueprint argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_loadout(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_loadouts().size());
    return (1);
}

// GEA-059
FT_TEST(test_game_economy_guard_data_catalog_register_loadout_destroyed)
{
    game_data_catalog owner;
    game_loadout_blueprint argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_loadout(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_loadouts().size());
    return (1);
}

// GEA-060
FT_TEST(test_game_economy_guard_economy_table_register_price_definition_fresh)
{
    game_economy_table owner;
    game_price_definition argument;
    game_price_definition seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1, 25, 10, 40));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_price_definition(seed));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_price_definition(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_price_definitions().size());
    return (1);
}

// GEA-061
FT_TEST(test_game_economy_guard_economy_table_fetch_price_definition_fresh)
{
    game_economy_table owner;
    game_price_definition argument;
    game_price_definition seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1, 25, 10, 40));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_price_definition(seed));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.fetch_price_definition(17, argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_price_definitions().size());
    return (1);
}

// GEA-062
FT_TEST(test_game_economy_guard_economy_table_register_price_definition_destroyed)
{
    game_economy_table owner;
    game_price_definition argument;
    game_price_definition seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1, 25, 10, 40));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_price_definition(seed));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_price_definition(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_price_definitions().size());
    return (1);
}

// GEA-063
FT_TEST(test_game_economy_guard_economy_table_fetch_price_definition_destroyed)
{
    game_economy_table owner;
    game_price_definition argument;
    game_price_definition seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1, 25, 10, 40));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_price_definition(seed));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.fetch_price_definition(17, argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_price_definitions().size());
    return (1);
}

// GEA-064
FT_TEST(test_game_economy_guard_economy_table_register_rarity_band_fresh)
{
    game_economy_table owner;
    game_rarity_band argument;
    game_rarity_band seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_rarity_band(seed));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_rarity_band(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_rarity_bands().size());
    return (1);
}

// GEA-065
FT_TEST(test_game_economy_guard_economy_table_fetch_rarity_band_fresh)
{
    game_economy_table owner;
    game_rarity_band argument;
    game_rarity_band seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_rarity_band(seed));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.fetch_rarity_band(17, argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_rarity_bands().size());
    return (1);
}

// GEA-066
FT_TEST(test_game_economy_guard_economy_table_register_rarity_band_destroyed)
{
    game_economy_table owner;
    game_rarity_band argument;
    game_rarity_band seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_rarity_band(seed));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_rarity_band(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_rarity_bands().size());
    return (1);
}

// GEA-067
FT_TEST(test_game_economy_guard_economy_table_fetch_rarity_band_destroyed)
{
    game_economy_table owner;
    game_rarity_band argument;
    game_rarity_band seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_rarity_band(seed));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.fetch_rarity_band(17, argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_rarity_bands().size());
    return (1);
}

// GEA-068
FT_TEST(test_game_economy_guard_economy_table_register_vendor_profile_fresh)
{
    game_economy_table owner;
    game_vendor_profile argument;
    game_vendor_profile seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.3, 0.8, 0.1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_vendor_profile(seed));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_vendor_profile(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_vendor_profiles().size());
    return (1);
}

// GEA-069
FT_TEST(test_game_economy_guard_economy_table_fetch_vendor_profile_fresh)
{
    game_economy_table owner;
    game_vendor_profile argument;
    game_vendor_profile seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.3, 0.8, 0.1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_vendor_profile(seed));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.fetch_vendor_profile(17, argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_vendor_profiles().size());
    return (1);
}

// GEA-070
FT_TEST(test_game_economy_guard_economy_table_register_vendor_profile_destroyed)
{
    game_economy_table owner;
    game_vendor_profile argument;
    game_vendor_profile seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.3, 0.8, 0.1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_vendor_profile(seed));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_vendor_profile(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_vendor_profiles().size());
    return (1);
}

// GEA-071
FT_TEST(test_game_economy_guard_economy_table_fetch_vendor_profile_destroyed)
{
    game_economy_table owner;
    game_vendor_profile argument;
    game_vendor_profile seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.3, 0.8, 0.1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_vendor_profile(seed));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.fetch_vendor_profile(17, argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_vendor_profiles().size());
    return (1);
}

// GEA-072
FT_TEST(test_game_economy_guard_economy_table_register_currency_rate_fresh)
{
    game_economy_table owner;
    game_currency_rate argument;
    game_currency_rate seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.5, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_currency_rate(seed));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_currency_rate(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_currency_rates().size());
    return (1);
}

// GEA-073
FT_TEST(test_game_economy_guard_economy_table_fetch_currency_rate_fresh)
{
    game_economy_table owner;
    game_currency_rate argument;
    game_currency_rate seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.5, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_currency_rate(seed));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.fetch_currency_rate(17, argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_currency_rates().size());
    return (1);
}

// GEA-074
FT_TEST(test_game_economy_guard_economy_table_register_currency_rate_destroyed)
{
    game_economy_table owner;
    game_currency_rate argument;
    game_currency_rate seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.5, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_currency_rate(seed));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.register_currency_rate(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_currency_rates().size());
    return (1);
}

// GEA-075
FT_TEST(test_game_economy_guard_economy_table_fetch_currency_rate_destroyed)
{
    game_economy_table owner;
    game_currency_rate argument;
    game_currency_rate seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.5, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_currency_rate(seed));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.fetch_currency_rate(17, argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_currency_rates().size());
    return (1);
}

// GEA-076
FT_TEST(test_game_economy_guard_economy_table_set_price_definitions_fresh)
{
    game_economy_table owner;
    ft_map<int32_t, game_price_definition> argument;
    game_price_definition seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1, 25, 10, 40));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_price_definition(seed));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.set_price_definitions(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_price_definitions().size());
    return (1);
}

// GEA-077
FT_TEST(test_game_economy_guard_economy_table_set_price_definitions_destroyed)
{
    game_economy_table owner;
    ft_map<int32_t, game_price_definition> argument;
    game_price_definition seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1, 25, 10, 40));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_price_definition(seed));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.set_price_definitions(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_price_definitions().size());
    return (1);
}

// GEA-079
FT_TEST(test_game_economy_guard_economy_table_set_rarity_bands_fresh)
{
    game_economy_table owner;
    ft_map<int32_t, game_rarity_band> argument;
    game_rarity_band seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_rarity_band(seed));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.set_rarity_bands(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_rarity_bands().size());
    return (1);
}

// GEA-080
FT_TEST(test_game_economy_guard_economy_table_set_rarity_bands_destroyed)
{
    game_economy_table owner;
    ft_map<int32_t, game_rarity_band> argument;
    game_rarity_band seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_rarity_band(seed));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.set_rarity_bands(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_rarity_bands().size());
    return (1);
}

// GEA-082
FT_TEST(test_game_economy_guard_economy_table_set_vendor_profiles_fresh)
{
    game_economy_table owner;
    ft_map<int32_t, game_vendor_profile> argument;
    game_vendor_profile seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.3, 0.8, 0.1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_vendor_profile(seed));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.set_vendor_profiles(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_vendor_profiles().size());
    return (1);
}

// GEA-083
FT_TEST(test_game_economy_guard_economy_table_set_vendor_profiles_destroyed)
{
    game_economy_table owner;
    ft_map<int32_t, game_vendor_profile> argument;
    game_vendor_profile seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.3, 0.8, 0.1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_vendor_profile(seed));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.set_vendor_profiles(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_vendor_profiles().size());
    return (1);
}

// GEA-085
FT_TEST(test_game_economy_guard_economy_table_set_currency_rates_fresh)
{
    game_economy_table owner;
    ft_map<int32_t, game_currency_rate> argument;
    game_currency_rate seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.5, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_currency_rate(seed));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.set_currency_rates(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_currency_rates().size());
    return (1);
}

// GEA-086
FT_TEST(test_game_economy_guard_economy_table_set_currency_rates_destroyed)
{
    game_economy_table owner;
    ft_map<int32_t, game_currency_rate> argument;
    game_currency_rate seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize(17, 1.5, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_currency_rate(seed));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.set_currency_rates(argument);
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.get_currency_rates().size());
    return (1);
}

// GEA-088
FT_TEST(test_game_economy_guard_recipe_blueprint_initialize_fresh)
{
    game_recipe_blueprint owner;
    ft_vector<game_crafting_ingredient> argument;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(17, 18, argument);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GEA-089
FT_TEST(test_game_economy_guard_recipe_blueprint_initialize_destroyed)
{
    game_recipe_blueprint owner;
    ft_vector<game_crafting_ingredient> argument;

    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(17, 18, argument);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GEA-090
FT_TEST(test_game_economy_guard_recipe_blueprint_set_ingredients_fresh)
{
    game_recipe_blueprint owner;
    ft_vector<game_crafting_ingredient> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.set_ingredients(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_ingredients().size());
    return (1);
}

// GEA-091
FT_TEST(test_game_economy_guard_recipe_blueprint_set_ingredients_destroyed)
{
    game_recipe_blueprint owner;
    ft_vector<game_crafting_ingredient> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.set_ingredients(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_ingredients().size());
    return (1);
}

// GEA-092
FT_TEST(test_game_economy_guard_loadout_blueprint_initialize_fresh)
{
    game_loadout_blueprint owner;
    ft_vector<game_loadout_entry> argument;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(17, argument);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GEA-093
FT_TEST(test_game_economy_guard_loadout_blueprint_initialize_destroyed)
{
    game_loadout_blueprint owner;
    ft_vector<game_loadout_entry> argument;

    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(17, argument);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GEA-094
FT_TEST(test_game_economy_guard_loadout_blueprint_set_entries_fresh)
{
    game_loadout_blueprint owner;
    ft_vector<game_loadout_entry> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.set_entries(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_entries().size());
    return (1);
}

// GEA-095
FT_TEST(test_game_economy_guard_loadout_blueprint_set_entries_destroyed)
{
    game_loadout_blueprint owner;
    ft_vector<game_loadout_entry> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, check_economy_prelock([&]()
    {
        owner.set_entries(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_entries().size());
    return (1);
}
