#include "../test_internal.hpp"
#include "../../Modules/CardGame/card_game.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

struct combat_profile
{
    int32_t attack;
    int32_t health;
    int32_t attack_change;
    int32_t health_change;
};

static const combat_profile FIGHTERS[] = {
    {1, 3, -3, 0}, // weak
    {0, 7, 0, 1}, // wall
    {1, 1, 0, 0}, // scout
    {1, 4, 1, 0}, // guard
    {3, 2, 0, -1}, // blade
    {3, 4, 1, 1}, // brute
    {7, 9, -2, -2}, // giant
    {6, 1, 2, 1}, // burst
};

static int32_t check_combat_side(card_game_engine &engine, uint32_t player,
    int32_t remaining, uint32_t modifier_id, uint32_t ally_modifier)
{
    card_game_card_instance card{};
    card_game_card_modifier modifier{};
    uint32_t count = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_board_count(player, &count));
    if (remaining > 0)
    {
        FT_ASSERT_EQ(2U, count);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_instance(player, 0U, &card));
        FT_ASSERT_EQ(player + 1U, card.definition_id);
        FT_ASSERT_EQ(remaining, card.health);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_card_modifier(modifier_id, &modifier));
        FT_ASSERT_EQ(card.instance_id, modifier.target_instance_id);
    }
    else
    {
        FT_ASSERT_EQ(1U, count);
        FT_ASSERT_EQ(FT_ERR_NOT_FOUND, engine.get_card_modifier(modifier_id, &modifier));
    }
    // When the front creature dies, its ally moves into the vacated slot.
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_instance(player, count - 1U, &card));
    FT_ASSERT_EQ(3U, card.definition_id);
    FT_ASSERT_EQ(player, card.owner_id);
    FT_ASSERT_EQ(0, card.damage_taken);
    FT_ASSERT_EQ(4, card.attack);
    FT_ASSERT_EQ(6, card.health);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_card_modifier(ally_modifier, &modifier));
    FT_ASSERT_EQ(card.instance_id, modifier.target_instance_id);
    return (1);
}

static int32_t check_matchup(uint32_t attacker, uint32_t defender,
    card_game_combat_mode mode, int32_t attacker_left, int32_t defender_left)
{
    card_game_engine engine;
    const combat_profile sides[] = {FIGHTERS[attacker], FIGHTERS[defender]};
    uint32_t modifiers[2]{};
    uint32_t allies[2]{};
    uint32_t player = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize({3U, 4U, 20U, 5U, 10U, 10U}));
    while (player < 2U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_card({player + 1U,
            CARD_GAME_CREATURE, 0U, sides[player].attack, sides[player].health,
            CARD_GAME_NO_EFFECT}));
        ++player;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_card(
        {3U, CARD_GAME_CREATURE, 0U, 1, 2, CARD_GAME_NO_EFFECT}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    player = 0U;
    while (player < 2U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.play_card(player, player + 1U, 0U, ft_nullptr));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.play_card(player, 3U, 0U, ft_nullptr));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.add_card_modifier(player, 0U,
            sides[player].attack_change, sides[player].health_change,
            CARD_GAME_MODIFIER_PERMANENT, 0U, &modifiers[player]));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.add_card_modifier(player, 1U,
            3, 4, CARD_GAME_MODIFIER_PERMANENT, 0U, &allies[player]));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.end_turn());
        ++player;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.resolve_combat(0U, 0U, 1U, 0U, mode));
    FT_ASSERT_EQ(1, check_combat_side(engine, 0U, attacker_left, modifiers[0], allies[0]));
    FT_ASSERT_EQ(1, check_combat_side(engine, 1U, defender_left, modifiers[1], allies[1]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_weak_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 0U, CARD_GAME_COMBAT_ORDERED, 3, 3));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_weak_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 1U, CARD_GAME_COMBAT_ORDERED, 3, 8));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_weak_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 2U, CARD_GAME_COMBAT_ORDERED, 2, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_weak_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 3U, CARD_GAME_COMBAT_ORDERED, 1, 4));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_weak_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 4U, CARD_GAME_COMBAT_ORDERED, 0, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_weak_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 5U, CARD_GAME_COMBAT_ORDERED, 0, 5));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_weak_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 6U, CARD_GAME_COMBAT_ORDERED, 0, 7));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_weak_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 7U, CARD_GAME_COMBAT_ORDERED, 0, 2));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_wall_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 0U, CARD_GAME_COMBAT_ORDERED, 8, 3));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_wall_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 1U, CARD_GAME_COMBAT_ORDERED, 8, 8));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_wall_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 2U, CARD_GAME_COMBAT_ORDERED, 7, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_wall_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 3U, CARD_GAME_COMBAT_ORDERED, 6, 4));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_wall_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 4U, CARD_GAME_COMBAT_ORDERED, 5, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_wall_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 5U, CARD_GAME_COMBAT_ORDERED, 4, 5));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_wall_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 6U, CARD_GAME_COMBAT_ORDERED, 3, 7));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_wall_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 7U, CARD_GAME_COMBAT_ORDERED, 0, 2));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_scout_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 0U, CARD_GAME_COMBAT_ORDERED, 1, 2));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_scout_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 1U, CARD_GAME_COMBAT_ORDERED, 1, 7));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_scout_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 2U, CARD_GAME_COMBAT_ORDERED, 1, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_scout_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 3U, CARD_GAME_COMBAT_ORDERED, 0, 3));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_scout_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 4U, CARD_GAME_COMBAT_ORDERED, 1, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_scout_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 5U, CARD_GAME_COMBAT_ORDERED, 0, 4));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_scout_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 6U, CARD_GAME_COMBAT_ORDERED, 0, 6));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_scout_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 7U, CARD_GAME_COMBAT_ORDERED, 0, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_guard_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 0U, CARD_GAME_COMBAT_ORDERED, 4, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_guard_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 1U, CARD_GAME_COMBAT_ORDERED, 4, 6));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_guard_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 2U, CARD_GAME_COMBAT_ORDERED, 4, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_guard_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 3U, CARD_GAME_COMBAT_ORDERED, 2, 2));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_guard_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 4U, CARD_GAME_COMBAT_ORDERED, 4, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_guard_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 5U, CARD_GAME_COMBAT_ORDERED, 0, 3));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_guard_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 6U, CARD_GAME_COMBAT_ORDERED, 0, 5));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_guard_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 7U, CARD_GAME_COMBAT_ORDERED, 4, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_blade_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 0U, CARD_GAME_COMBAT_ORDERED, 1, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_blade_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 1U, CARD_GAME_COMBAT_ORDERED, 1, 5));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_blade_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 2U, CARD_GAME_COMBAT_ORDERED, 1, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_blade_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 3U, CARD_GAME_COMBAT_ORDERED, 0, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_blade_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 4U, CARD_GAME_COMBAT_ORDERED, 1, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_blade_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 5U, CARD_GAME_COMBAT_ORDERED, 0, 2));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_blade_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 6U, CARD_GAME_COMBAT_ORDERED, 0, 4));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_blade_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 7U, CARD_GAME_COMBAT_ORDERED, 1, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_brute_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 0U, CARD_GAME_COMBAT_ORDERED, 5, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_brute_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 1U, CARD_GAME_COMBAT_ORDERED, 5, 4));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_brute_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 2U, CARD_GAME_COMBAT_ORDERED, 5, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_brute_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 3U, CARD_GAME_COMBAT_ORDERED, 5, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_brute_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 4U, CARD_GAME_COMBAT_ORDERED, 5, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_brute_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 5U, CARD_GAME_COMBAT_ORDERED, 1, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_brute_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 6U, CARD_GAME_COMBAT_ORDERED, 0, 3));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_brute_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 7U, CARD_GAME_COMBAT_ORDERED, 5, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_giant_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 0U, CARD_GAME_COMBAT_ORDERED, 7, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_giant_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 1U, CARD_GAME_COMBAT_ORDERED, 7, 3));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_giant_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 2U, CARD_GAME_COMBAT_ORDERED, 7, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_giant_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 3U, CARD_GAME_COMBAT_ORDERED, 7, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_giant_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 4U, CARD_GAME_COMBAT_ORDERED, 7, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_giant_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 5U, CARD_GAME_COMBAT_ORDERED, 7, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_giant_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 6U, CARD_GAME_COMBAT_ORDERED, 2, 2));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_giant_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 7U, CARD_GAME_COMBAT_ORDERED, 7, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_burst_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 0U, CARD_GAME_COMBAT_ORDERED, 2, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_burst_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 1U, CARD_GAME_COMBAT_ORDERED, 2, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_burst_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 2U, CARD_GAME_COMBAT_ORDERED, 2, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_burst_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 3U, CARD_GAME_COMBAT_ORDERED, 2, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_burst_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 4U, CARD_GAME_COMBAT_ORDERED, 2, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_burst_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 5U, CARD_GAME_COMBAT_ORDERED, 2, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_burst_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 6U, CARD_GAME_COMBAT_ORDERED, 2, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_ordered_burst_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 7U, CARD_GAME_COMBAT_ORDERED, 2, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_weak_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 0U, CARD_GAME_COMBAT_SIMULTANEOUS, 3, 3));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_weak_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 1U, CARD_GAME_COMBAT_SIMULTANEOUS, 3, 8));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_weak_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 2U, CARD_GAME_COMBAT_SIMULTANEOUS, 2, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_weak_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 3U, CARD_GAME_COMBAT_SIMULTANEOUS, 1, 4));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_weak_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 4U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_weak_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 5U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 5));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_weak_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 6U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 7));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_weak_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(0U, 7U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 2));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_wall_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 0U, CARD_GAME_COMBAT_SIMULTANEOUS, 8, 3));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_wall_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 1U, CARD_GAME_COMBAT_SIMULTANEOUS, 8, 8));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_wall_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 2U, CARD_GAME_COMBAT_SIMULTANEOUS, 7, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_wall_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 3U, CARD_GAME_COMBAT_SIMULTANEOUS, 6, 4));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_wall_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 4U, CARD_GAME_COMBAT_SIMULTANEOUS, 5, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_wall_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 5U, CARD_GAME_COMBAT_SIMULTANEOUS, 4, 5));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_wall_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 6U, CARD_GAME_COMBAT_SIMULTANEOUS, 3, 7));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_wall_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(1U, 7U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 2));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_scout_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 0U, CARD_GAME_COMBAT_SIMULTANEOUS, 1, 2));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_scout_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 1U, CARD_GAME_COMBAT_SIMULTANEOUS, 1, 7));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_scout_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 2U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_scout_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 3U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 3));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_scout_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 4U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_scout_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 5U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 4));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_scout_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 6U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 6));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_scout_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(2U, 7U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_guard_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 0U, CARD_GAME_COMBAT_SIMULTANEOUS, 4, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_guard_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 1U, CARD_GAME_COMBAT_SIMULTANEOUS, 4, 6));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_guard_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 2U, CARD_GAME_COMBAT_SIMULTANEOUS, 3, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_guard_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 3U, CARD_GAME_COMBAT_SIMULTANEOUS, 2, 2));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_guard_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 4U, CARD_GAME_COMBAT_SIMULTANEOUS, 1, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_guard_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 5U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 3));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_guard_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 6U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 5));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_guard_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(3U, 7U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_blade_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 0U, CARD_GAME_COMBAT_SIMULTANEOUS, 1, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_blade_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 1U, CARD_GAME_COMBAT_SIMULTANEOUS, 1, 5));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_blade_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 2U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_blade_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 3U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_blade_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 4U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_blade_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 5U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 2));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_blade_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 6U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 4));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_blade_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(4U, 7U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_brute_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 0U, CARD_GAME_COMBAT_SIMULTANEOUS, 5, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_brute_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 1U, CARD_GAME_COMBAT_SIMULTANEOUS, 5, 4));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_brute_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 2U, CARD_GAME_COMBAT_SIMULTANEOUS, 4, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_brute_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 3U, CARD_GAME_COMBAT_SIMULTANEOUS, 3, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_brute_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 4U, CARD_GAME_COMBAT_SIMULTANEOUS, 2, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_brute_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 5U, CARD_GAME_COMBAT_SIMULTANEOUS, 1, 1));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_brute_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 6U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 3));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_brute_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(5U, 7U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_giant_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 0U, CARD_GAME_COMBAT_SIMULTANEOUS, 7, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_giant_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 1U, CARD_GAME_COMBAT_SIMULTANEOUS, 7, 3));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_giant_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 2U, CARD_GAME_COMBAT_SIMULTANEOUS, 6, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_giant_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 3U, CARD_GAME_COMBAT_SIMULTANEOUS, 5, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_giant_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 4U, CARD_GAME_COMBAT_SIMULTANEOUS, 4, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_giant_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 5U, CARD_GAME_COMBAT_SIMULTANEOUS, 3, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_giant_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 6U, CARD_GAME_COMBAT_SIMULTANEOUS, 2, 2));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_giant_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(6U, 7U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_burst_vs_weak)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 0U, CARD_GAME_COMBAT_SIMULTANEOUS, 2, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_burst_vs_wall)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 1U, CARD_GAME_COMBAT_SIMULTANEOUS, 2, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_burst_vs_scout)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 2U, CARD_GAME_COMBAT_SIMULTANEOUS, 1, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_burst_vs_guard)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 3U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_burst_vs_blade)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 4U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_burst_vs_brute)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 5U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_burst_vs_giant)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 6U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 0));
    return (1);
}

FT_TEST(test_card_game_engine_combat_simultaneous_burst_vs_burst)
{
    FT_ASSERT_EQ(1, check_matchup(7U, 7U, CARD_GAME_COMBAT_SIMULTANEOUS, 0, 0));
    return (1);
}
