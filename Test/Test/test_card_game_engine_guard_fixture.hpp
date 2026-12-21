#ifndef TEST_CARD_GAME_ENGINE_GUARD_FIXTURE_HPP
#define TEST_CARD_GAME_ENGINE_GUARD_FIXTURE_HPP

#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game.hpp"

static int32_t prepare_inactive_engine(card_game_engine &engine, ft_bool destroyed)
{
    const card_game_rules rules{3U, 4U, 20U, 5U, 10U, 10U};
    const card_game_card_definition card{91U, CARD_GAME_CREATURE, 1U,
        2, 3, CARD_GAME_NO_EFFECT};

    if (destroyed)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(rules));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_card(card));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_zone({41U, 8U, 1U, FT_TRUE}));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_zone({42U, 8U, 1U, FT_TRUE}));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_push_top(0U, 91U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    }
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

#endif
