#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Game/game_resistance.hpp"

namespace
{
int32_t check_lock(game_resistance &owner, uint8_t state)
{
    ft_bool acquired = FT_FALSE;
    return (argument_guard(state, "game_resistance::lock", "game_resistance::lock",
        [&]() { (void)owner.lock(&acquired); },
        [&]() { return (!acquired && owner._initialised_state == state); }));
}
int32_t check_unlock(game_resistance &owner, uint8_t state)
{
    return (argument_guard(state, "game_resistance::unlock", "game_resistance::unlock",
        [&]() { (void)owner.unlock(FT_FALSE); },
        [&]() { return (owner._initialised_state == state); }));
}
}

// GES-82
FT_TEST(test_game_resistance_ges_82)
{
    game_resistance owner;
    FT_ASSERT_EQ(1, check_lock(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

// GES-83
FT_TEST(test_game_resistance_ges_83)
{
    game_resistance owner;
    FT_ASSERT_EQ(1, check_unlock(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

// GES-85
FT_TEST(test_game_resistance_ges_85)
{
    game_resistance owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, check_lock(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// GES-86
FT_TEST(test_game_resistance_ges_86)
{
    game_resistance owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, check_unlock(owner, FT_CLASS_STATE_DESTROYED));
    return (1);
}
