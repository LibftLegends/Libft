#include "../test_internal.hpp"
#include "../../Modules/CardGame/card_game.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

// Give players matching decks with distinct physical IDs. Compare an
// engine-owned stream with a caller-owned stream across consecutive shuffles.
static int32_t check_shuffle_streams(uint32_t owner, uint32_t size, uint64_t seed)
{
    card_game_engine engine;
    card_game_deck_card internal{};
    card_game_deck_card external{};
    const uint32_t other = 1U - owner;
    uint64_t stream = seed;
    uint64_t state;
    uint32_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize({3U, 6U, 20U, 5U, 10U, 10U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_card(
        {1U, CARD_GAME_CREATURE, 1U, 2, 3, CARD_GAME_NO_EFFECT}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_card(
        {2U, CARD_GAME_CREATURE, 1U, 3, 2, CARD_GAME_NO_EFFECT}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.set_random_seed(seed));
    while (index < size)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_push_bottom_instance(owner,
            100U + index, 1U + index % 2U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_push_bottom_instance(other,
            200U + index, 1U + index % 2U));
        ++index;
    }
    uint32_t round = 0U;
    while (round < 3U)
    {
        const uint64_t before = stream;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.shuffle_deck(other, &stream));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_random_state(&state));
        FT_ASSERT_EQ(before, state);
        if (size > 1U)
            FT_ASSERT_NEQ(before, stream);
        else
            FT_ASSERT_EQ(before, stream);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.shuffle_deck(owner));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_random_state(&state));
        FT_ASSERT_EQ(stream, state);
        uint32_t count;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_deck_count(owner, &count));
        FT_ASSERT_EQ(size, count);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_deck_count(other, &count));
        FT_ASSERT_EQ(size, count);
        ft_bool seen[32] = {};
        index = 0U;
        while (index < size)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_inspect(owner, index, &internal));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_inspect(other, index, &external));
            FT_ASSERT(internal.instance_id >= 100U);
            const uint32_t slot = internal.instance_id - 100U;
            FT_ASSERT(slot < size);
            FT_ASSERT_EQ(FT_FALSE, seen[slot]);
            seen[slot] = FT_TRUE;
            FT_ASSERT_EQ(200U + slot, external.instance_id);
            FT_ASSERT_EQ(1U + slot % 2U, internal.card_id);
            FT_ASSERT_EQ(internal.card_id, external.card_id);
            ++index;
        }
        ++round;
    }
    return (1);
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_0_one)
{
    return (check_shuffle_streams(0U, 0U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_0_even)
{
    return (check_shuffle_streams(0U, 0U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_0_high)
{
    return (check_shuffle_streams(0U, 0U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_0_low)
{
    return (check_shuffle_streams(0U, 0U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_0_alternating)
{
    return (check_shuffle_streams(0U, 0U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_0_max)
{
    return (check_shuffle_streams(0U, 0U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_1_one)
{
    return (check_shuffle_streams(0U, 1U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_1_even)
{
    return (check_shuffle_streams(0U, 1U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_1_high)
{
    return (check_shuffle_streams(0U, 1U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_1_low)
{
    return (check_shuffle_streams(0U, 1U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_1_alternating)
{
    return (check_shuffle_streams(0U, 1U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_1_max)
{
    return (check_shuffle_streams(0U, 1U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_2_one)
{
    return (check_shuffle_streams(0U, 2U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_2_even)
{
    return (check_shuffle_streams(0U, 2U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_2_high)
{
    return (check_shuffle_streams(0U, 2U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_2_low)
{
    return (check_shuffle_streams(0U, 2U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_2_alternating)
{
    return (check_shuffle_streams(0U, 2U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_2_max)
{
    return (check_shuffle_streams(0U, 2U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_3_one)
{
    return (check_shuffle_streams(0U, 3U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_3_even)
{
    return (check_shuffle_streams(0U, 3U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_3_high)
{
    return (check_shuffle_streams(0U, 3U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_3_low)
{
    return (check_shuffle_streams(0U, 3U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_3_alternating)
{
    return (check_shuffle_streams(0U, 3U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_3_max)
{
    return (check_shuffle_streams(0U, 3U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_4_one)
{
    return (check_shuffle_streams(0U, 4U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_4_even)
{
    return (check_shuffle_streams(0U, 4U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_4_high)
{
    return (check_shuffle_streams(0U, 4U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_4_low)
{
    return (check_shuffle_streams(0U, 4U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_4_alternating)
{
    return (check_shuffle_streams(0U, 4U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_4_max)
{
    return (check_shuffle_streams(0U, 4U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_5_one)
{
    return (check_shuffle_streams(0U, 5U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_5_even)
{
    return (check_shuffle_streams(0U, 5U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_5_high)
{
    return (check_shuffle_streams(0U, 5U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_5_low)
{
    return (check_shuffle_streams(0U, 5U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_5_alternating)
{
    return (check_shuffle_streams(0U, 5U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_5_max)
{
    return (check_shuffle_streams(0U, 5U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_7_one)
{
    return (check_shuffle_streams(0U, 7U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_7_even)
{
    return (check_shuffle_streams(0U, 7U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_7_high)
{
    return (check_shuffle_streams(0U, 7U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_7_low)
{
    return (check_shuffle_streams(0U, 7U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_7_alternating)
{
    return (check_shuffle_streams(0U, 7U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_7_max)
{
    return (check_shuffle_streams(0U, 7U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_8_one)
{
    return (check_shuffle_streams(0U, 8U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_8_even)
{
    return (check_shuffle_streams(0U, 8U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_8_high)
{
    return (check_shuffle_streams(0U, 8U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_8_low)
{
    return (check_shuffle_streams(0U, 8U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_8_alternating)
{
    return (check_shuffle_streams(0U, 8U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_8_max)
{
    return (check_shuffle_streams(0U, 8U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_9_one)
{
    return (check_shuffle_streams(0U, 9U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_9_even)
{
    return (check_shuffle_streams(0U, 9U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_9_high)
{
    return (check_shuffle_streams(0U, 9U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_9_low)
{
    return (check_shuffle_streams(0U, 9U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_9_alternating)
{
    return (check_shuffle_streams(0U, 9U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_9_max)
{
    return (check_shuffle_streams(0U, 9U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_15_one)
{
    return (check_shuffle_streams(0U, 15U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_15_even)
{
    return (check_shuffle_streams(0U, 15U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_15_high)
{
    return (check_shuffle_streams(0U, 15U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_15_low)
{
    return (check_shuffle_streams(0U, 15U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_15_alternating)
{
    return (check_shuffle_streams(0U, 15U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_15_max)
{
    return (check_shuffle_streams(0U, 15U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_16_one)
{
    return (check_shuffle_streams(0U, 16U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_16_even)
{
    return (check_shuffle_streams(0U, 16U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_16_high)
{
    return (check_shuffle_streams(0U, 16U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_16_low)
{
    return (check_shuffle_streams(0U, 16U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_16_alternating)
{
    return (check_shuffle_streams(0U, 16U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_16_max)
{
    return (check_shuffle_streams(0U, 16U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_32_one)
{
    return (check_shuffle_streams(0U, 32U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_32_even)
{
    return (check_shuffle_streams(0U, 32U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_32_high)
{
    return (check_shuffle_streams(0U, 32U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_32_low)
{
    return (check_shuffle_streams(0U, 32U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_32_alternating)
{
    return (check_shuffle_streams(0U, 32U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p0_size_32_max)
{
    return (check_shuffle_streams(0U, 32U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_0_one)
{
    return (check_shuffle_streams(1U, 0U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_0_even)
{
    return (check_shuffle_streams(1U, 0U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_0_high)
{
    return (check_shuffle_streams(1U, 0U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_0_low)
{
    return (check_shuffle_streams(1U, 0U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_0_alternating)
{
    return (check_shuffle_streams(1U, 0U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_0_max)
{
    return (check_shuffle_streams(1U, 0U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_1_one)
{
    return (check_shuffle_streams(1U, 1U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_1_even)
{
    return (check_shuffle_streams(1U, 1U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_1_high)
{
    return (check_shuffle_streams(1U, 1U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_1_low)
{
    return (check_shuffle_streams(1U, 1U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_1_alternating)
{
    return (check_shuffle_streams(1U, 1U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_1_max)
{
    return (check_shuffle_streams(1U, 1U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_2_one)
{
    return (check_shuffle_streams(1U, 2U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_2_even)
{
    return (check_shuffle_streams(1U, 2U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_2_high)
{
    return (check_shuffle_streams(1U, 2U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_2_low)
{
    return (check_shuffle_streams(1U, 2U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_2_alternating)
{
    return (check_shuffle_streams(1U, 2U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_2_max)
{
    return (check_shuffle_streams(1U, 2U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_3_one)
{
    return (check_shuffle_streams(1U, 3U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_3_even)
{
    return (check_shuffle_streams(1U, 3U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_3_high)
{
    return (check_shuffle_streams(1U, 3U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_3_low)
{
    return (check_shuffle_streams(1U, 3U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_3_alternating)
{
    return (check_shuffle_streams(1U, 3U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_3_max)
{
    return (check_shuffle_streams(1U, 3U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_4_one)
{
    return (check_shuffle_streams(1U, 4U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_4_even)
{
    return (check_shuffle_streams(1U, 4U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_4_high)
{
    return (check_shuffle_streams(1U, 4U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_4_low)
{
    return (check_shuffle_streams(1U, 4U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_4_alternating)
{
    return (check_shuffle_streams(1U, 4U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_4_max)
{
    return (check_shuffle_streams(1U, 4U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_5_one)
{
    return (check_shuffle_streams(1U, 5U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_5_even)
{
    return (check_shuffle_streams(1U, 5U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_5_high)
{
    return (check_shuffle_streams(1U, 5U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_5_low)
{
    return (check_shuffle_streams(1U, 5U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_5_alternating)
{
    return (check_shuffle_streams(1U, 5U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_5_max)
{
    return (check_shuffle_streams(1U, 5U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_7_one)
{
    return (check_shuffle_streams(1U, 7U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_7_even)
{
    return (check_shuffle_streams(1U, 7U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_7_high)
{
    return (check_shuffle_streams(1U, 7U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_7_low)
{
    return (check_shuffle_streams(1U, 7U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_7_alternating)
{
    return (check_shuffle_streams(1U, 7U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_7_max)
{
    return (check_shuffle_streams(1U, 7U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_8_one)
{
    return (check_shuffle_streams(1U, 8U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_8_even)
{
    return (check_shuffle_streams(1U, 8U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_8_high)
{
    return (check_shuffle_streams(1U, 8U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_8_low)
{
    return (check_shuffle_streams(1U, 8U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_8_alternating)
{
    return (check_shuffle_streams(1U, 8U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_8_max)
{
    return (check_shuffle_streams(1U, 8U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_9_one)
{
    return (check_shuffle_streams(1U, 9U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_9_even)
{
    return (check_shuffle_streams(1U, 9U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_9_high)
{
    return (check_shuffle_streams(1U, 9U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_9_low)
{
    return (check_shuffle_streams(1U, 9U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_9_alternating)
{
    return (check_shuffle_streams(1U, 9U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_9_max)
{
    return (check_shuffle_streams(1U, 9U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_15_one)
{
    return (check_shuffle_streams(1U, 15U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_15_even)
{
    return (check_shuffle_streams(1U, 15U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_15_high)
{
    return (check_shuffle_streams(1U, 15U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_15_low)
{
    return (check_shuffle_streams(1U, 15U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_15_alternating)
{
    return (check_shuffle_streams(1U, 15U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_15_max)
{
    return (check_shuffle_streams(1U, 15U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_16_one)
{
    return (check_shuffle_streams(1U, 16U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_16_even)
{
    return (check_shuffle_streams(1U, 16U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_16_high)
{
    return (check_shuffle_streams(1U, 16U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_16_low)
{
    return (check_shuffle_streams(1U, 16U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_16_alternating)
{
    return (check_shuffle_streams(1U, 16U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_16_max)
{
    return (check_shuffle_streams(1U, 16U, UINT64_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_32_one)
{
    return (check_shuffle_streams(1U, 32U, 1U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_32_even)
{
    return (check_shuffle_streams(1U, 32U, 2U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_32_high)
{
    return (check_shuffle_streams(1U, 32U, 1ULL << 63U));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_32_low)
{
    return (check_shuffle_streams(1U, 32U, UINT32_MAX));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_32_alternating)
{
    return (check_shuffle_streams(1U, 32U, 0xAAAAAAAAAAAAAAAAULL));
}

FT_TEST(test_card_game_engine_shuffle_streams_p1_size_32_max)
{
    return (check_shuffle_streams(1U, 32U, UINT64_MAX));
}
