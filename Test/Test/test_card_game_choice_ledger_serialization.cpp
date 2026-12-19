#include "test_card_game_choice_ledger_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

static const uint32_t CHOICE_WIRE_BYTES = 12U + 2U * FT_CARD_GAME_CHOICE_RECORD_BYTES;

static int32_t make_choice_wire(uint8_t *wire)
{
    card_game_choice_ledger source;
    uint32_t id = 0U;
    uint32_t size = 0U;

    FT_ASSERT_EQ(1, populate_choice(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.open(2U, CARD_GAME_CHOICE_MODE, 7U, 0U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_option(id, {4U, 1U, 2U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize(wire, CHOICE_WIRE_BYTES, &size));
    FT_ASSERT_EQ(CHOICE_WIRE_BYTES, size);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_serialize_null_output_empty)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    uint32_t size = 79U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.serialize(ft_nullptr, CHOICE_WIRE_BYTES, &size));
    FT_ASSERT_EQ(79U, size);
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

FT_TEST(test_card_game_choice_ledger_serialize_null_size_empty)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    uint8_t wire[CHOICE_WIRE_BYTES]{71U};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.serialize(wire, sizeof(wire), ft_nullptr));
    FT_ASSERT_EQ(71U, wire[0]);
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

FT_TEST(test_card_game_choice_ledger_serialize_null_output_populated)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint32_t size = 79U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.serialize(ft_nullptr, CHOICE_WIRE_BYTES, &size));
    FT_ASSERT_EQ(79U, size);
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_serialize_null_size_populated)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{71U};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.serialize(wire, sizeof(wire), ft_nullptr));
    FT_ASSERT_EQ(71U, wire[0]);
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_serialize_one_byte_short)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[12U + FT_CARD_GAME_CHOICE_RECORD_BYTES]{71U};
    uint32_t size = 79U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.serialize(wire, sizeof(wire) - 1U, &size));
    FT_ASSERT_EQ(79U, size);
    FT_ASSERT_EQ(71U, wire[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.serialize(wire, sizeof(wire), &size));
    FT_ASSERT_EQ(sizeof(wire), size);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_bad_magic)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[0] = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_unsupported_version)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[4] = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_too_many_choices)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[8] = 1U;
    wire[9] = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_short_record)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire) - 1U));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_invalid_kind)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[20] = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_too_many_options)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[24] = FT_CARD_GAME_MAX_CHOICE_OPTIONS + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_invalid_resolved_flag)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[44] = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_zero_id)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[12] = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_pending_with_selection)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[40] = 3U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_resolved_without_selection)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[44] = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_zero_option)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[48] = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_unknown_default)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[36] = 5U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_unknown_selection)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[40] = 5U;
    wire[44] = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_duplicate_option)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[60] = wire[48];
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_deserialize_duplicate_id)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    uint8_t wire[CHOICE_WIRE_BYTES]{};
    FT_ASSERT_EQ(1, make_choice_wire(wire));
    wire[12U + FT_CARD_GAME_CHOICE_RECORD_BYTES] = wire[12];
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, sizeof(wire)));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

#endif
