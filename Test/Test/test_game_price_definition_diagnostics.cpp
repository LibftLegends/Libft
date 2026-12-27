#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/game_price_definition.hpp"
#include "../../Modules/Template/move.hpp"

FT_TEST(test_game_price_definition_diagnostic_construct_sibling)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    game_price_definition::set_error(FT_ERR_FULL);
    {
        game_price_definition sibling;
        FT_ASSERT_EQ(FT_ERR_FULL, price.get_error());
    }
    FT_ASSERT_EQ(FT_ERR_FULL, price.get_error());
    return (1);
}

FT_TEST(test_game_price_definition_diagnostic_destroy_sibling)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    game_price_definition::set_error(FT_ERR_FULL);
    {
        game_price_definition sibling;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, sibling.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sibling.enable_thread_safety());
        game_price_definition::set_error(FT_ERR_FULL);
    }
    FT_ASSERT_EQ(FT_ERR_FULL, price.get_error());
    return (1);
}

FT_TEST(test_game_price_definition_diagnostic_copy)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    game_price_definition destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    game_price_definition::set_error(FT_ERR_FULL);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(price));
    FT_ASSERT_EQ(FT_ERR_FULL, destination.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, price._initialised_state);
    FT_ASSERT_EQ(FT_ERR_FULL, price.get_error());
    return (1);
}

FT_TEST(test_game_price_definition_diagnostic_move)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    game_price_definition destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    game_price_definition::set_error(FT_ERR_FULL);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(price));
    FT_ASSERT_EQ(FT_ERR_FULL, destination.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, price._initialised_state);
    FT_ASSERT_EQ(FT_ERR_FULL, price.get_error());
    return (1);
}

FT_TEST(test_game_price_definition_diagnostic_move_initialize)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    game_price_definition destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    game_price_definition::set_error(FT_ERR_FULL);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(price)));
    FT_ASSERT_EQ(FT_ERR_FULL, destination.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, price._initialised_state);
    FT_ASSERT_EQ(FT_ERR_FULL, price.get_error());
    return (1);
}

FT_TEST(test_game_price_definition_diagnostic_copy_destroyed)
{
    game_price_definition price;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.initialize(7, 2, 60, 42, 99));
    game_price_definition destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, price.destroy());
    game_price_definition::set_error(FT_ERR_FULL);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(price));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_FULL, destination.get_error());
    FT_ASSERT_EQ(FT_ERR_FULL, price.get_error());
    return (1);
}
