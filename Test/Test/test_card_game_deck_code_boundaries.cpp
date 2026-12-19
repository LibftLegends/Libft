#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_deck_code.hpp"
#include "../../Modules/CardGame/card_game_rng.hpp"

static card_game_deck simple_deck()
{
    card_game_deck deck{};

    deck.profile_id = 2U;
    deck.format_id = 4U;
    deck.corpus_version = 9U;
    deck.zone_count = 1U;
    deck.zones[0].zone_id = CARD_GAME_DECK_ZONE_MAIN;
    deck.zones[0].entry_count = 1U;
    deck.zones[0].entries[0] = {10U, 0U, 2U};
    return (deck);
}

static int32_t check_rejected_deck(const card_game_deck &deck)
{
    ft_string text;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("original"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, card_game_deck_encode(deck, &text));
    FT_ASSERT_EQ(8U, text.size());
    FT_ASSERT_EQ(0, ft_strcmp("original", text.c_str()));
    return (1);
}

static int32_t check_rejected_text(const ft_string &text)
{
    const card_game_deck expected = simple_deck();
    card_game_deck output = expected;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, card_game_deck_decode(text, &output));
    FT_ASSERT_EQ(0, ft_memcmp(&expected, &output, sizeof(expected)));
    return (1);
}

FT_TEST(test_card_game_deck_code_encode_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, card_game_deck_encode(simple_deck(), ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_deck_code_encode_fresh_output)
{
    ft_string text;

    ft_string sibling;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sibling.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_deck_encode(simple_deck(), &sibling));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_deck_encode(simple_deck(), &text));
    FT_ASSERT_EQ(0, ft_strcmp("AQIECQABAQEKApLWVtk", text.c_str()));
    FT_ASSERT_EQ(0, ft_strcmp(sibling.c_str(), text.c_str()));
    return (1);
}

FT_TEST(test_card_game_deck_code_decode_fresh_input)
{
    ft_string text;

    const card_game_deck expected = simple_deck();
    card_game_deck output = expected;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)card_game_deck_decode(text, &output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_memcmp(&expected, &output, sizeof(expected)));
    return (1);
}

FT_TEST(test_card_game_deck_code_encode_destroyed_output)
{
    ft_string text;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.destroy());
    ft_string sibling;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sibling.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_deck_encode(simple_deck(), &sibling));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, card_game_deck_encode(simple_deck(), &text));
    FT_ASSERT_EQ(0, ft_strcmp("AQIECQABAQEKApLWVtk", text.c_str()));
    FT_ASSERT_EQ(0, ft_strcmp(sibling.c_str(), text.c_str()));
    return (1);
}

FT_TEST(test_card_game_deck_code_decode_destroyed_input)
{
    ft_string text;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.destroy());
    const card_game_deck expected = simple_deck();
    card_game_deck output = expected;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)card_game_deck_decode(text, &output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_memcmp(&expected, &output, sizeof(expected)));
    return (1);
}

FT_TEST(test_card_game_deck_code_encode_excess_zones)
{
    card_game_deck deck = simple_deck();

    deck.zone_count = FT_CARD_GAME_DECK_CODE_MAX_ZONES + 1U;
    FT_ASSERT_EQ(1, check_rejected_deck(deck));
    return (1);
}

FT_TEST(test_card_game_deck_code_encode_duplicate_zone)
{
    card_game_deck deck = simple_deck();

    deck.zone_count = 2U;
    deck.zones[1] = deck.zones[0];
    FT_ASSERT_EQ(1, check_rejected_deck(deck));
    return (1);
}

FT_TEST(test_card_game_deck_code_encode_excess_entries)
{
    card_game_deck deck = simple_deck();

    deck.zones[0].entry_count = FT_CARD_GAME_DECK_CODE_MAX_ENTRIES + 1U;
    FT_ASSERT_EQ(1, check_rejected_deck(deck));
    return (1);
}

FT_TEST(test_card_game_deck_code_encode_zero_definition)
{
    card_game_deck deck = simple_deck();

    deck.zones[0].entries[0].definition_id = 0U;
    FT_ASSERT_EQ(1, check_rejected_deck(deck));
    return (1);
}

FT_TEST(test_card_game_deck_code_encode_zero_quantity)
{
    card_game_deck deck = simple_deck();

    deck.zones[0].entries[0].quantity = 0U;
    FT_ASSERT_EQ(1, check_rejected_deck(deck));
    return (1);
}

FT_TEST(test_card_game_deck_code_encode_unknown_flags)
{
    card_game_deck deck = simple_deck();

    deck.flags = 2U;
    FT_ASSERT_EQ(1, check_rejected_deck(deck));
    return (1);
}

FT_TEST(test_card_game_deck_code_encode_duplicate_printing)
{
    card_game_deck deck = simple_deck();

    deck.flags = CARD_GAME_DECK_FLAG_PRINTINGS;
    deck.zones[0].entries[0].printing_id = 11U;
    deck.zones[0].entry_count = 2U;
    deck.zones[0].entries[1] = deck.zones[0].entries[0];
    FT_ASSERT_EQ(1, check_rejected_deck(deck));
    return (1);
}

FT_TEST(test_card_game_deck_code_encode_duplicate_definition)
{
    card_game_deck deck = simple_deck();

    deck.zones[0].entry_count = 2U;
    deck.zones[0].entries[1] = {10U, 12U, 1U};
    FT_ASSERT_EQ(1, check_rejected_deck(deck));
    return (1);
}

FT_TEST(test_card_game_deck_code_decode_null_output)
{
    ft_string text;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("AQIECQABAQEKApLWVtk"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, card_game_deck_decode(text, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_deck_code_decode_oversized)
{
    ft_string text;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize(FT_CARD_GAME_DECK_CODE_MAX_TEXT_BYTES + 1U, 'A'));
    FT_ASSERT_EQ(1, check_rejected_text(text));
    return (1);
}

FT_TEST(test_card_game_deck_code_decode_invalid_alphabet)
{
    ft_string text;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("!QIECQABAQEKApLWVtk"));
    FT_ASSERT_EQ(1, check_rejected_text(text));
    return (1);
}

FT_TEST(test_card_game_deck_code_decode_unsupported_revision)
{
    ft_string text;

    // Payload before the valid little-endian CRC32C: 2 2 4 9 0 1 1 1 10 2
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("AgIECQABAQEKAowsQIE"));
    FT_ASSERT_EQ(1, check_rejected_text(text));
    return (1);
}

FT_TEST(test_card_game_deck_code_decode_duplicate_zone)
{
    ft_string text;

    // Payload before the valid little-endian CRC32C: 1 2 4 9 0 2 1 1 10 1 1 1 11 1
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("AQIECQACAQEKAQEBCwGqXOnR"));
    FT_ASSERT_EQ(1, check_rejected_text(text));
    return (1);
}

FT_TEST(test_card_game_deck_code_decode_unsorted_entries)
{
    ft_string text;

    // Payload before the valid little-endian CRC32C: 1 2 4 9 0 1 1 2 11 1 10 1
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("AQIECQABAQILAQoBOzky0A"));
    FT_ASSERT_EQ(1, check_rejected_text(text));
    return (1);
}

FT_TEST(test_card_game_deck_code_decode_duplicate_entry)
{
    ft_string text;

    // Payload before the valid little-endian CRC32C: 1 2 4 9 0 1 1 2 10 1 10 1
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("AQIECQABAQIKAQoBg5N3DQ"));
    FT_ASSERT_EQ(1, check_rejected_text(text));
    return (1);
}

FT_TEST(test_card_game_deck_code_hash_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, card_game_deck_hash(simple_deck(), ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_deck_code_hash_invalid_input_preserves_output)
{
    card_game_deck deck = simple_deck();
    card_game_deck_hash_value output{};

    deck.zones[0].entries[0].quantity = 0U;
    ft_memset(output.bytes, 0xA5, sizeof(output.bytes));
    const card_game_deck_hash_value previous = output;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, card_game_deck_hash(deck, &output));
    FT_ASSERT_EQ(0, ft_memcmp(&previous, &output, sizeof(output)));
    return (1);
}

FT_TEST(test_card_game_random_next_seeded)
{
    uint64_t state = 0x123456789abcdef1ULL;

    FT_ASSERT_EQ(0x7016343d3c81661cULL, card_game_random_next(&state));
    FT_ASSERT_EQ(0x69cf1fdabcd68fccULL, state);
    return (1);
}

FT_TEST(test_card_game_random_next_zero)
{
    uint64_t state = 0U;

    FT_ASSERT_EQ(0U, card_game_random_next(&state));
    FT_ASSERT_EQ(0U, state);
    return (1);
}
