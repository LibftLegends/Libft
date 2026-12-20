#ifndef TEST_CARD_GAME_SCRIPT_BRIDGE_FIXTURE_HPP
# define TEST_CARD_GAME_SCRIPT_BRIDGE_FIXTURE_HPP

#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_script_bridge.hpp"

inline int32_t initialize_bridge_engine(card_game_engine &engine)
{
    const card_game_rules rules{2U, 4U, 20U, 5U, 10U, 10U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(rules));
    return (1);
}

inline int32_t prepare_bridge(card_game_engine &engine,
    card_game_script_bridge &bridge)
{
    FT_ASSERT_EQ(1, initialize_bridge_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.initialize(engine));
    return (1);
}

inline int32_t check_bridge_count(const card_game_script_bridge &bridge,
    uint32_t expected)
{
    uint32_t count = UINT32_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.get_registered_effect_count(&count));
    FT_ASSERT_EQ(expected, count);
    return (1);
}

#endif
