#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_economy_table.hpp"

// GEA-001
FT_TEST(test_game_economy_table_receiver_matrix_get_price_definitions_const_destroyed)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_economy_table &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_price_definitions();
        return ;
    }));
    return (1);
}

// GEA-002
FT_TEST(test_game_economy_table_receiver_matrix_get_rarity_bands_destroyed)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_rarity_bands();
        return ;
    }));
    return (1);
}

// GEA-003
FT_TEST(test_game_economy_table_receiver_matrix_get_rarity_bands_const_destroyed)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_economy_table &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_rarity_bands();
        return ;
    }));
    return (1);
}

// GEA-004
FT_TEST(test_game_economy_table_receiver_matrix_get_vendor_profiles_destroyed)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_vendor_profiles();
        return ;
    }));
    return (1);
}

// GEA-005
FT_TEST(test_game_economy_table_receiver_matrix_get_vendor_profiles_const_destroyed)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_economy_table &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_vendor_profiles();
        return ;
    }));
    return (1);
}

// GEA-006
FT_TEST(test_game_economy_table_receiver_matrix_get_currency_rates_destroyed)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_currency_rates();
        return ;
    }));
    return (1);
}

// GEA-007
FT_TEST(test_game_economy_table_receiver_matrix_get_currency_rates_const_destroyed)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_economy_table &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_currency_rates();
        return ;
    }));
    return (1);
}

// GEA-008
FT_TEST(test_game_economy_table_receiver_matrix_set_price_definitions_destroyed)
{
    game_economy_table owner;
    ft_map<int32_t, game_price_definition> value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_price_definitions(value);
        return ;
    }));
    return (1);
}

// GEA-009
FT_TEST(test_game_economy_table_receiver_matrix_set_rarity_bands_destroyed)
{
    game_economy_table owner;
    ft_map<int32_t, game_rarity_band> value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_rarity_bands(value);
        return ;
    }));
    return (1);
}

// GEA-010
FT_TEST(test_game_economy_table_receiver_matrix_set_vendor_profiles_destroyed)
{
    game_economy_table owner;
    ft_map<int32_t, game_vendor_profile> value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_vendor_profiles(value);
        return ;
    }));
    return (1);
}

// GEA-011
FT_TEST(test_game_economy_table_receiver_matrix_set_currency_rates_destroyed)
{
    game_economy_table owner;
    ft_map<int32_t, game_currency_rate> value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_currency_rates(value);
        return ;
    }));
    return (1);
}

// GEA-012
FT_TEST(test_game_economy_table_receiver_matrix_register_rarity_band_destroyed)
{
    game_economy_table owner;
    game_rarity_band value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_rarity_band(value);
        return ;
    }));
    return (1);
}

// GEA-013
FT_TEST(test_game_economy_table_receiver_matrix_register_vendor_profile_destroyed)
{
    game_economy_table owner;
    game_vendor_profile value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_vendor_profile(value);
        return ;
    }));
    return (1);
}

// GEA-014
FT_TEST(test_game_economy_table_receiver_matrix_register_currency_rate_destroyed)
{
    game_economy_table owner;
    game_currency_rate value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_currency_rate(value);
        return ;
    }));
    return (1);
}

// GEA-015
FT_TEST(test_game_economy_table_receiver_matrix_fetch_price_definition_destroyed)
{
    game_economy_table owner;
    game_price_definition value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.fetch_price_definition(1, value);
        return ;
    }));
    return (1);
}

// GEA-016
FT_TEST(test_game_economy_table_receiver_matrix_fetch_rarity_band_destroyed)
{
    game_economy_table owner;
    game_rarity_band value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.fetch_rarity_band(1, value);
        return ;
    }));
    return (1);
}

// GEA-017
FT_TEST(test_game_economy_table_receiver_matrix_fetch_vendor_profile_destroyed)
{
    game_economy_table owner;
    game_vendor_profile value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.fetch_vendor_profile(1, value);
        return ;
    }));
    return (1);
}

// GEA-018
FT_TEST(test_game_economy_table_receiver_matrix_fetch_currency_rate_destroyed)
{
    game_economy_table owner;
    game_currency_rate value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.fetch_currency_rate(1, value);
        return ;
    }));
    return (1);
}

// GEA-019
FT_TEST(test_game_economy_table_receiver_matrix_unlock_destroyed)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GEA-020
FT_TEST(test_game_economy_table_receiver_matrix_get_error_destroyed)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    game_economy_table::set_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    game_economy_table::set_error(FT_ERR_SUCCESS);
    return (1);
}

// GEA-021
FT_TEST(test_game_economy_table_receiver_matrix_get_error_str_destroyed)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    game_economy_table::set_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_NOT_FOUND), owner.get_error_str());
    game_economy_table::set_error(FT_ERR_SUCCESS);
    return (1);
}

// GEA-022
FT_TEST(test_game_currency_rate_receiver_matrix_get_rate_to_base_destroyed)
{
    game_currency_rate owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_rate_to_base();
        return ;
    }));
    return (1);
}

// GEA-023
FT_TEST(test_game_currency_rate_receiver_matrix_set_rate_to_base_destroyed)
{
    game_currency_rate owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_rate_to_base(1);
        return ;
    }));
    return (1);
}

// GEA-024
FT_TEST(test_game_currency_rate_receiver_matrix_get_display_precision_destroyed)
{
    game_currency_rate owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_display_precision();
        return ;
    }));
    return (1);
}

// GEA-025
FT_TEST(test_game_currency_rate_receiver_matrix_set_display_precision_destroyed)
{
    game_currency_rate owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_display_precision(1);
        return ;
    }));
    return (1);
}

// GEA-026
FT_TEST(test_game_currency_rate_receiver_matrix_get_error_destroyed)
{
    game_currency_rate owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    game_currency_rate::set_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    game_currency_rate::set_error(FT_ERR_SUCCESS);
    return (1);
}

// GEA-027
FT_TEST(test_game_currency_rate_receiver_matrix_get_error_str_destroyed)
{
    game_currency_rate owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    game_currency_rate::set_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_NOT_FOUND), owner.get_error_str());
    game_currency_rate::set_error(FT_ERR_SUCCESS);
    return (1);
}

// GEA-028
FT_TEST(test_game_price_definition_receiver_matrix_get_rarity_destroyed)
{
    game_price_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_rarity();
        return ;
    }));
    return (1);
}

// GEA-029
FT_TEST(test_game_price_definition_receiver_matrix_set_rarity_destroyed)
{
    game_price_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_rarity(1);
        return ;
    }));
    return (1);
}

// GEA-030
FT_TEST(test_game_price_definition_receiver_matrix_get_base_value_destroyed)
{
    game_price_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_base_value();
        return ;
    }));
    return (1);
}

// GEA-031
FT_TEST(test_game_price_definition_receiver_matrix_set_base_value_destroyed)
{
    game_price_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_base_value(1);
        return ;
    }));
    return (1);
}

// GEA-032
FT_TEST(test_game_price_definition_receiver_matrix_get_minimum_value_destroyed)
{
    game_price_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_minimum_value();
        return ;
    }));
    return (1);
}

// GEA-033
FT_TEST(test_game_price_definition_receiver_matrix_set_minimum_value_destroyed)
{
    game_price_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_minimum_value(1);
        return ;
    }));
    return (1);
}

// GEA-034
FT_TEST(test_game_price_definition_receiver_matrix_get_maximum_value_destroyed)
{
    game_price_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_maximum_value();
        return ;
    }));
    return (1);
}

// GEA-035
FT_TEST(test_game_price_definition_receiver_matrix_set_maximum_value_destroyed)
{
    game_price_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_maximum_value(1);
        return ;
    }));
    return (1);
}

// GEA-036
FT_TEST(test_game_price_definition_receiver_matrix_get_error_destroyed)
{
    game_price_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    game_price_definition::set_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    game_price_definition::set_error(FT_ERR_SUCCESS);
    return (1);
}

// GEA-037
FT_TEST(test_game_price_definition_receiver_matrix_get_error_str_destroyed)
{
    game_price_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    game_price_definition::set_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_NOT_FOUND), owner.get_error_str());
    game_price_definition::set_error(FT_ERR_SUCCESS);
    return (1);
}

// GEA-038
FT_TEST(test_game_vendor_profile_receiver_matrix_get_buy_markup_destroyed)
{
    game_vendor_profile owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_buy_markup();
        return ;
    }));
    return (1);
}

// GEA-039
FT_TEST(test_game_vendor_profile_receiver_matrix_set_buy_markup_destroyed)
{
    game_vendor_profile owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_buy_markup(1);
        return ;
    }));
    return (1);
}

// GEA-040
FT_TEST(test_game_vendor_profile_receiver_matrix_get_sell_multiplier_destroyed)
{
    game_vendor_profile owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_sell_multiplier();
        return ;
    }));
    return (1);
}

// GEA-041
FT_TEST(test_game_vendor_profile_receiver_matrix_set_sell_multiplier_destroyed)
{
    game_vendor_profile owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_sell_multiplier(1);
        return ;
    }));
    return (1);
}

// GEA-042
FT_TEST(test_game_vendor_profile_receiver_matrix_get_tax_rate_destroyed)
{
    game_vendor_profile owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_tax_rate();
        return ;
    }));
    return (1);
}

// GEA-043
FT_TEST(test_game_vendor_profile_receiver_matrix_set_tax_rate_destroyed)
{
    game_vendor_profile owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_tax_rate(1);
        return ;
    }));
    return (1);
}

// GEA-044
FT_TEST(test_game_vendor_profile_receiver_matrix_get_error_destroyed)
{
    game_vendor_profile owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    game_vendor_profile::set_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    game_vendor_profile::set_error(FT_ERR_SUCCESS);
    return (1);
}

// GEA-045
FT_TEST(test_game_vendor_profile_receiver_matrix_get_error_str_destroyed)
{
    game_vendor_profile owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    game_vendor_profile::set_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_NOT_FOUND), owner.get_error_str());
    game_vendor_profile::set_error(FT_ERR_SUCCESS);
    return (1);
}

// GEA-046
FT_TEST(test_game_rarity_band_receiver_matrix_get_value_multiplier_destroyed)
{
    game_rarity_band owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_value_multiplier();
        return ;
    }));
    return (1);
}

// GEA-047
FT_TEST(test_game_rarity_band_receiver_matrix_set_value_multiplier_destroyed)
{
    game_rarity_band owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_value_multiplier(1);
        return ;
    }));
    return (1);
}

// GEA-048
FT_TEST(test_game_rarity_band_receiver_matrix_get_error_destroyed)
{
    game_rarity_band owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    game_rarity_band::set_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    game_rarity_band::set_error(FT_ERR_SUCCESS);
    return (1);
}

// GEA-049
FT_TEST(test_game_rarity_band_receiver_matrix_get_error_str_destroyed)
{
    game_rarity_band owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    game_rarity_band::set_error(FT_ERR_NOT_FOUND);
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_NOT_FOUND), owner.get_error_str());
    game_rarity_band::set_error(FT_ERR_SUCCESS);
    return (1);
}

// GEA-050
FT_TEST(test_game_economy_table_receiver_matrix_disable_thread_safety_destroyed)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

// GEA-051
FT_TEST(test_game_economy_table_receiver_matrix_is_thread_safe_destroyed)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// GEA-052
FT_TEST(test_game_economy_table_receiver_matrix_get_error_fresh)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error();
        return ;
    }));
    return (1);
}

// GEA-053
FT_TEST(test_game_economy_table_receiver_matrix_get_error_str_fresh)
{
    game_economy_table owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    return (1);
}
