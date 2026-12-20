#include "test_card_game_replay_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

// Fixed little-endian fixture layout, independent of the current writer.
static void finish_replay_wire(uint8_t *wire, uint32_t length)
{
    uint32_t checksum = 2166136261U;
    uint32_t index = 0U;

    while (index < length - 4U)
    {
        checksum ^= wire[index];
        checksum *= 16777619U;
        ++index;
    }
    while (index < length)
    {
        wire[index] = static_cast<uint8_t>(checksum & 255U);
        checksum >>= 8U;
        ++index;
    }
    return ;
}

static uint32_t make_replay_wire(uint8_t (&wire)[544], uint8_t version,
    uint8_t count)
{
    static const uint32_t widths[] = {0U, 120U, 120U, 120U, 124U, 128U,
        136U, 140U, 144U, 152U, 216U, 220U};
    if (version < 1U || version > 11U || count > 2U)
        return (0U);
    const uint32_t length = 88U + count * widths[version];

    ft_bzero(wire, sizeof(wire));
    wire[0] = 0x32U;
    wire[1] = 0x47U;
    wire[2] = 0x52U;
    wire[3] = 0x43U;
    wire[4] = version;
    wire[8] = 1U;
    wire[12] = 2U;
    wire[16] = 3U;
    wire[20] = 44U;
    wire[44] = CARD_GAME_REPLAY_FULL_INFORMATION;
    wire[52] = count;
    if (count == 2U)
    {
        wire[56] = 1U;
        wire[60] = 2U;
        wire[64] = 1U;
        wire[68] = 71U;
        wire[76] = 99U;
    }
    uint32_t index = 0U;
    while (index < count)
    {
        uint8_t *record = wire + 84U + index * widths[version];
        record[0] = static_cast<uint8_t>(index + 1U);
        record[16] = 1U;
        record[20] = CARD_GAME_INTENT_END_TURN;
        if (index == 0U && version >= 3U && version <= 5U)
        {
            record[20] = CARD_GAME_INTENT_DRAW_CARD;
            if (version >= 4U)
                record[32] = 3U;
            if (version == 5U)
                record[36] = 2U;
        }
        if (index == 0U && version == 6U)
        {
            record[20] = CARD_GAME_INTENT_CHOOSE_OPTION;
            record[24] = 7U;
            record[28] = 5U;
            record[40] = 83U;
        }
        if (index == 0U && version == 7U)
        {
            ft_memset(record + 16U, 255, 4U);
            record[20] = CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES;
            record[40] = 83U;
            record[136] = 2U;
        }
        if (index == 0U && version >= 8U)
        {
            record[20] = CARD_GAME_INTENT_PLAY_CARD;
            record[24] = 15U;
            record[28] = 17U;
            if (version >= 10U)
            {
                record[20] = CARD_GAME_INTENT_PLAY_EFFECT;
                record[32] = 19U;
                record[152] = 81U;
                if (version == 10U)
                    record[36] = 23U;
                else
                    record[216] = 23U;
            }
        }
        if (version >= 9U)
            record[144] = 29U;
        ++index;
    }
    finish_replay_wire(wire, length);
    return (length);
}

static int32_t check_legacy_replay(uint8_t version, const char *path)
{
    uint8_t wire[544]{};
    uint8_t count = 1U;
    card_game_replay replay;
    card_game_replay_event event{};
    card_game_replay_result result{};

    if (path != ft_nullptr)
        count = 2U;
    const uint32_t length = make_replay_wire(wire, version, count);
    if (path == ft_nullptr)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, replay.deserialize(wire, length));
    else
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path,
            reinterpret_cast<const char *>(wire), length));
        const int32_t status = replay.load_file(path);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    }
    FT_ASSERT_EQ(count, replay.event_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replay.get_event(0U, &event));
    FT_ASSERT_EQ(1U, event.sequence);
    FT_ASSERT_EQ(0U, event.request_id);
    if (version < 9U)
        FT_ASSERT_EQ(0U, event.session_id);
    else
        FT_ASSERT_EQ(29U, event.session_id);
    if (version < 8U)
        FT_ASSERT_EQ(0U, event.source_instance_id);
    else
        FT_ASSERT_EQ(17U, event.source_instance_id);
    if (version == 3U)
        FT_ASSERT_EQ(1U, event.draw_count);
    else if (version == 4U || version == 5U)
        FT_ASSERT_EQ(3U, event.draw_count);
    else
        FT_ASSERT_EQ(0U, event.draw_count);
    if (version == 5U)
        FT_ASSERT_EQ(2U, event.required_discard_count);
    else
        FT_ASSERT_EQ(0U, event.required_discard_count);
    if (version == 6U || version == 7U)
        FT_ASSERT_EQ(83U, event.authoritative_epoch);
    else
        FT_ASSERT_EQ(0U, event.authoritative_epoch);
    if (version == 7U)
        FT_ASSERT_EQ(2U, event.result_value);
    else
        FT_ASSERT_EQ(0U, event.result_value);
    if (version >= 10U)
    {
        FT_ASSERT_EQ(CARD_GAME_INTENT_PLAY_EFFECT, event.command_type);
        FT_ASSERT_EQ(23U, event.destination_zone_id);
        FT_ASSERT_EQ(81U, event.play_payload[0]);
    }
    else
    {
        FT_ASSERT_EQ(0U, event.destination_zone_id);
        FT_ASSERT_EQ(0U, event.play_payload[0]);
    }
    if (count == 2U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, replay.get_event(1U, &event));
        FT_ASSERT_EQ(2U, event.sequence);
        FT_ASSERT_EQ(CARD_GAME_INTENT_END_TURN, event.command_type);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, replay.get_result(&result));
        FT_ASSERT_EQ(2U, result.outcome);
        FT_ASSERT_EQ(1U, result.winner_player_id);
        FT_ASSERT_EQ(71U, result.final_state_hash);
        FT_ASSERT_EQ(99U, result.duration_epoch);
    }
    else
        FT_ASSERT_EQ(FT_ERR_NOT_FOUND, replay.get_result(&result));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_legacy_v1)
{
    FT_ASSERT_EQ(1, check_legacy_replay(1U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_replay_load_file_legacy_v1)
{
    FT_ASSERT_EQ(1, check_legacy_replay(1U, "tmp/card_game_legacy_v1.bin"));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_legacy_v2)
{
    FT_ASSERT_EQ(1, check_legacy_replay(2U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_replay_load_file_legacy_v2)
{
    FT_ASSERT_EQ(1, check_legacy_replay(2U, "tmp/card_game_legacy_v2.bin"));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_legacy_v3)
{
    FT_ASSERT_EQ(1, check_legacy_replay(3U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_replay_load_file_legacy_v3)
{
    FT_ASSERT_EQ(1, check_legacy_replay(3U, "tmp/card_game_legacy_v3.bin"));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_legacy_v4)
{
    FT_ASSERT_EQ(1, check_legacy_replay(4U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_replay_load_file_legacy_v4)
{
    FT_ASSERT_EQ(1, check_legacy_replay(4U, "tmp/card_game_legacy_v4.bin"));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_legacy_v5)
{
    FT_ASSERT_EQ(1, check_legacy_replay(5U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_replay_load_file_legacy_v5)
{
    FT_ASSERT_EQ(1, check_legacy_replay(5U, "tmp/card_game_legacy_v5.bin"));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_legacy_v6)
{
    FT_ASSERT_EQ(1, check_legacy_replay(6U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_replay_load_file_legacy_v6)
{
    FT_ASSERT_EQ(1, check_legacy_replay(6U, "tmp/card_game_legacy_v6.bin"));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_legacy_v7)
{
    FT_ASSERT_EQ(1, check_legacy_replay(7U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_replay_load_file_legacy_v7)
{
    FT_ASSERT_EQ(1, check_legacy_replay(7U, "tmp/card_game_legacy_v7.bin"));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_legacy_v8)
{
    FT_ASSERT_EQ(1, check_legacy_replay(8U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_replay_load_file_legacy_v8)
{
    FT_ASSERT_EQ(1, check_legacy_replay(8U, "tmp/card_game_legacy_v8.bin"));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_legacy_v9)
{
    FT_ASSERT_EQ(1, check_legacy_replay(9U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_replay_load_file_legacy_v9)
{
    FT_ASSERT_EQ(1, check_legacy_replay(9U, "tmp/card_game_legacy_v9.bin"));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_legacy_v10)
{
    FT_ASSERT_EQ(1, check_legacy_replay(10U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_replay_load_file_legacy_v10)
{
    FT_ASSERT_EQ(1, check_legacy_replay(10U, "tmp/card_game_legacy_v10.bin"));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_legacy_v11)
{
    FT_ASSERT_EQ(1, check_legacy_replay(11U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_replay_load_file_legacy_v11)
{
    FT_ASSERT_EQ(1, check_legacy_replay(11U, "tmp/card_game_legacy_v11.bin"));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_wrong_magic_fresh)
{
    card_game_replay owner;

    uint8_t wire[544]{};
    const uint32_t length = make_replay_wire(wire, 11U, 1U);
    wire[0] = 0U;
    finish_replay_wire(wire, length);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, length));
    FT_ASSERT(owner._events == ft_nullptr);
    FT_ASSERT_EQ(1, populate_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_wrong_magic_live)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    uint8_t wire[544]{};
    const uint32_t length = make_replay_wire(wire, 11U, 1U);
    wire[0] = 0U;
    finish_replay_wire(wire, length);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, length));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_unsupported_version_fresh)
{
    card_game_replay owner;

    uint8_t wire[544]{};
    const uint32_t length = make_replay_wire(wire, 11U, 1U);
    wire[4] = 13U;
    finish_replay_wire(wire, length);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, length));
    FT_ASSERT(owner._events == ft_nullptr);
    FT_ASSERT_EQ(1, populate_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_unsupported_version_live)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    uint8_t wire[544]{};
    const uint32_t length = make_replay_wire(wire, 11U, 1U);
    wire[4] = 13U;
    finish_replay_wire(wire, length);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, length));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_mismatched_count_fresh)
{
    card_game_replay owner;

    uint8_t wire[544]{};
    const uint32_t length = make_replay_wire(wire, 11U, 1U);
    wire[52] = 2U;
    finish_replay_wire(wire, length);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, length));
    FT_ASSERT(owner._events == ft_nullptr);
    FT_ASSERT_EQ(1, populate_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_mismatched_count_live)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    uint8_t wire[544]{};
    const uint32_t length = make_replay_wire(wire, 11U, 1U);
    wire[52] = 2U;
    finish_replay_wire(wire, length);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, length));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_invalid_result_flag_fresh)
{
    card_game_replay owner;

    uint8_t wire[544]{};
    const uint32_t length = make_replay_wire(wire, 11U, 1U);
    wire[56] = 2U;
    finish_replay_wire(wire, length);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, length));
    FT_ASSERT(owner._events == ft_nullptr);
    FT_ASSERT_EQ(1, populate_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_invalid_result_flag_live)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    uint8_t wire[544]{};
    const uint32_t length = make_replay_wire(wire, 11U, 1U);
    wire[56] = 2U;
    finish_replay_wire(wire, length);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, length));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_checksum_mismatch_live)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    uint8_t wire[544]{};
    const uint32_t length = make_replay_wire(wire, 11U, 1U);
    wire[8] = 9U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, length));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_short_record_valid_checksum)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    uint8_t wire[544]{};
    const uint32_t length = make_replay_wire(wire, 11U, 1U) - 1U;
    finish_replay_wire(wire, length);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.deserialize(wire, length));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

#endif
