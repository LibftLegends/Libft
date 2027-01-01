#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/Survival/survival.hpp"

FT_TEST(test_game_survival_additional_boundaries)
{
    ft_survivor actor{{0,0,0,1000},11};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_survive(actor,{},5));
    FT_ASSERT_EQ(6U, actor.health);
    return (1);
}

FT_TEST(test_game_survival_catchup)
{
    ft_survivor actor{{990,1000,1000,991},50};
    ft_survivor reference = actor;
    ft_ai_needs rates{2,-1,0,1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_survive(actor, rates, 10));
    uint32_t tick = 0;
    while (tick++ < 10)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, game_survive(reference, rates, 1));
    }
    FT_ASSERT_EQ(42U, actor.health);
    FT_ASSERT_EQ(reference.health, actor.health);
    FT_ASSERT_EQ(990, actor.needs.fatigue);
    return (1);
}

FT_TEST(test_game_survival_failure)
{
    ft_survivor actor{{0,0,-1,0},10};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, game_survive(actor, {}, 1));
    FT_ASSERT_EQ(10U, actor.health);
    actor.needs.danger = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_survive(actor, {1,1,1,1}, UINT32_MAX));
    FT_ASSERT_EQ(0U, actor.health);
    return (1);
}
