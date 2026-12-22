#include "../test_internal.hpp"
#include "../../Modules/CardGame/card_game.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

// Fixed Fisher-Yates permutations for 0..11 cards from seed 0x123456789abcdef.
// Each entry maps a final position to its original position.
struct mulligan_permutation
{
    uint64_t final_seed;
    uint32_t order[11];
};

static const mulligan_permutation MULLIGAN_ORDERS[] = {
    {0x123456789abcdefULL, {}},
    {0x123456789abcdefULL, {0U}},
    {0xa69cf1e9aa4d68fcULL, {1U, 0U}},
    {0xebff37a39f313bf6ULL, {1U, 2U, 0U}},
    {0x4a3b99c8687bf0c0ULL, {1U, 2U, 3U, 0U}},
    {0xa9d6c08a3025649eULL, {3U, 0U, 4U, 2U, 1U}},
    {0x65ad51271d2c43bdULL, {2U, 4U, 3U, 5U, 1U, 0U}},
    {0x81b5b0c0cbeb8b66ULL, {3U, 5U, 1U, 2U, 4U, 6U, 0U}},
    {0xb63265e6bdab8bd1ULL, {0U, 2U, 6U, 5U, 1U, 7U, 3U, 4U}},
    {0x37fe8664ce109d2fULL, {5U, 3U, 1U, 2U, 4U, 7U, 8U, 6U, 0U}},
    {0x2ead417131f452baULL, {3U, 7U, 2U, 4U, 5U, 8U, 1U, 0U, 9U, 6U}},
    {0x64e2653244abea24ULL, {2U, 0U, 5U, 10U, 1U, 8U, 3U, 9U, 4U, 6U, 7U}}
};

static int32_t check_mulligan_selection(uint32_t selected, uint32_t reserve)
{
    card_game_engine engine;
    uint32_t request[7]{};
    uint32_t expected[11]{};
    uint32_t pool[11]{};
    uint32_t kept = 0U;
    uint32_t count = 0U;
    uint32_t index = 0U;
    uint64_t seed = MULLIGAN_ORDERS[0].final_seed;
    uint64_t before = 0U;
    uint64_t after = 0U;
    card_game_deck_card card{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize({3U, 6U, 20U, 1U, 5U, 10U}));
    while (index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_card(
            {10U + index, CARD_GAME_CREATURE, 1U, 2, 3, CARD_GAME_NO_EFFECT}));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_push_top_instance(1U, 200U, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.draw_to_hand(1U, &card));
    index = 0U;
    while (index < 6U + reserve)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_push_bottom_instance(
            0U, 100U + index, 10U + index % 3U));
        if (index >= 6U)
            pool[index - 6U] = 100U + index;
        ++index;
    }
    index = 0U;
    while (index < 6U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.draw_to_hand(0U, &card));
        if ((selected & (1U << index)) == 0U)
            expected[kept++] = 100U + index;
        ++index;
    }
    // Return in reverse order to distinguish request order from hand order.
    while (index > 0U)
    {
        --index;
        if ((selected & (1U << index)) != 0U)
        {
            request[count] = 100U + index;
            pool[reserve + count] = request[count];
            ++count;
        }
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&before));
    if (count < 6U)
    {
        request[count] = 200U;
        FT_ASSERT_EQ(FT_ERR_NOT_FOUND,
            engine.mulligan_hand(0U, request, count + 1U, &seed));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&after));
        FT_ASSERT_EQ(before, after);
        FT_ASSERT_EQ(MULLIGAN_ORDERS[0].final_seed, seed);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.mulligan_hand(0U, request, count, &seed));
    const mulligan_permutation &permutation = MULLIGAN_ORDERS[count + reserve];
    if (count == 0U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&after));
        FT_ASSERT_EQ(before, after);
        FT_ASSERT_EQ(MULLIGAN_ORDERS[0].final_seed, seed);
    }
    else
        FT_ASSERT_EQ(permutation.final_seed, seed);
    index = 0U;
    while (index < count + reserve)
    {
        uint32_t position = index;
        if (count != 0U)
            position = permutation.order[index];
        expected[kept + index] = pool[position];
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_hand_count(0U, &count));
    FT_ASSERT_EQ(6U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_deck_count(0U, &count));
    FT_ASSERT_EQ(reserve, count);
    index = 0U;
    while (index < 6U + reserve)
    {
        if (index < 6U)
            FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.hand_inspect(0U, index, &card));
        else
            FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_inspect(0U, index - 6U, &card));
        FT_ASSERT_EQ(expected[index], card.instance_id);
        FT_ASSERT_EQ(10U + (expected[index] - 100U) % 3U, card.card_id);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.hand_inspect(1U, 0U, &card));
    FT_ASSERT_EQ(200U, card.instance_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_none)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(0U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_1)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(1U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_2)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(2U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_12)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(3U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_3)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(4U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_13)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(5U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_23)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(6U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_123)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(7U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_4)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(8U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_14)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(9U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_24)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(10U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_124)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(11U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_34)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(12U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_134)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(13U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_234)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(14U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_1234)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(15U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_5)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(16U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_15)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(17U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_25)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(18U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_125)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(19U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_35)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(20U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_135)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(21U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_235)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(22U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_1235)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(23U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_45)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(24U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_145)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(25U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_245)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(26U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_1245)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(27U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_345)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(28U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_1345)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(29U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_2345)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(30U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_12345)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(31U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_6)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(32U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_16)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(33U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_26)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(34U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_126)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(35U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_36)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(36U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_136)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(37U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_236)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(38U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_1236)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(39U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_46)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(40U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_146)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(41U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_246)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(42U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_1246)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(43U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_346)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(44U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_1346)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(45U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_2346)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(46U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_12346)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(47U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_56)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(48U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_156)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(49U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_256)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(50U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_1256)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(51U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_356)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(52U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_1356)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(53U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_2356)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(54U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_12356)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(55U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(56U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_1456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(57U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_2456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(58U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_12456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(59U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_3456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(60U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_13456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(61U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_23456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(62U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_empty_return_123456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(63U, 0U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_none)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(0U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_1)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(1U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_2)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(2U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_12)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(3U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_3)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(4U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_13)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(5U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_23)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(6U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_123)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(7U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_4)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(8U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_14)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(9U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_24)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(10U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_124)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(11U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_34)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(12U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_134)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(13U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_234)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(14U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_1234)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(15U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_5)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(16U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_15)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(17U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_25)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(18U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_125)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(19U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_35)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(20U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_135)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(21U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_235)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(22U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_1235)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(23U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_45)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(24U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_145)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(25U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_245)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(26U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_1245)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(27U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_345)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(28U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_1345)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(29U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_2345)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(30U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_12345)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(31U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_6)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(32U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_16)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(33U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_26)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(34U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_126)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(35U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_36)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(36U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_136)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(37U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_236)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(38U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_1236)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(39U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_46)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(40U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_146)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(41U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_246)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(42U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_1246)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(43U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_346)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(44U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_1346)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(45U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_2346)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(46U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_12346)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(47U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_56)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(48U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_156)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(49U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_256)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(50U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_1256)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(51U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_356)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(52U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_1356)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(53U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_2356)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(54U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_12356)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(55U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(56U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_1456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(57U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_2456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(58U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_12456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(59U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_3456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(60U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_13456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(61U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_23456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(62U, 5U));
    return (1);
}

FT_TEST(test_card_game_engine_mulligan_reserve_return_123456)
{
    FT_ASSERT_EQ(1, check_mulligan_selection(63U, 5U));
    return (1);
}
