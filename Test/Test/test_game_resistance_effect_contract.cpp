#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_resistance.hpp"

// GES-81
FT_TEST(test_game_resistance_effect_contract_get_values_fresh)
{
    game_resistance owner;
    int32_t percent = 42;
    int32_t flat = 24;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_values(percent, flat);
        return ;
    }));
    FT_ASSERT_EQ(42, percent);
    FT_ASSERT_EQ(24, flat);
    return (1);
}

// GES-84
FT_TEST(test_game_resistance_effect_contract_get_values_destroyed)
{
    game_resistance owner;
    int32_t percent = 42;
    int32_t flat = 24;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_values(percent, flat);
        return ;
    }));
    FT_ASSERT_EQ(42, percent);
    FT_ASSERT_EQ(24, flat);
    return (1);
}

// GES-116
FT_TEST(test_game_resistance_effect_contract_is_thread_safe_destroyed_after_mutex)
{
    game_resistance owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// GES-102
FT_TEST(test_game_resistance_effect_contract_copy_init_from_fresh)
{
    game_resistance owner;
    game_resistance source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

// GES-103
FT_TEST(test_game_resistance_effect_contract_copy_init_from_destroyed)
{
    game_resistance owner;
    game_resistance source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GES-104
FT_TEST(test_game_resistance_effect_contract_move_init_from_fresh)
{
    game_resistance owner;
    game_resistance source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(static_cast<game_resistance &&>(source));
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

// GES-105
FT_TEST(test_game_resistance_effect_contract_move_init_from_destroyed)
{
    game_resistance owner;
    game_resistance source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_resistance &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GES-106
FT_TEST(test_game_resistance_effect_contract_move_from_fresh)
{
    game_resistance owner;
    game_resistance source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

// GES-107
FT_TEST(test_game_resistance_effect_contract_move_from_destroyed)
{
    game_resistance owner;
    game_resistance source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}
