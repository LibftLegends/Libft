#include "test_card_game_engine_snapshot_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

template <typename Apply>
static int32_t check_failed_application(card_game_engine &engine,
    uint64_t expected_hash, ft_size_t call, ft_size_t bytes, Apply apply)
{
    uint64_t before = 0U;
    uint64_t after = 0U;
    std::vector<uint8_t> original;
    std::vector<uint8_t> current;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&before));
    FT_ASSERT_NEQ(expected_hash, before);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.serialize_snapshot(original));
    FT_ASSERT_EQ(1, check_snapshot_allocation(call, bytes, apply));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.serialize_snapshot(current));
    FT_ASSERT(original == current);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, apply());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&after));
    FT_ASSERT_EQ(expected_hash, after);
    return (1);
}

static int32_t check_snapshot_rollback(ft_size_t call)
{
    card_game_engine engine;
    card_game_snapshot target;
    uint64_t expected = 0U;

    FT_ASSERT_EQ(1, populate_snapshot_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_snapshot(&target));
    FT_ASSERT_EQ(1, check_snapshot_records(target));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&expected));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.modify_player_health(0U, -3));
    FT_ASSERT_EQ(1, check_failed_application(engine, expected, call,
        SNAPSHOT_STAGE_BYTES[call - 1U], [&]()
    {
        return (engine.apply_snapshot(target));
    }));
    FT_ASSERT_EQ(1, check_snapshot_records(target));
    return (1);
}

static int32_t check_delta_rollback(ft_size_t call)
{
    card_game_engine engine;
    card_game_snapshot baseline;
    card_game_delta change;
    uint64_t expected = 0U;

    FT_ASSERT_EQ(1, populate_snapshot_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_snapshot(&baseline));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.modify_player_health(0U, -3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&expected));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.create_delta(baseline, &change));
    FT_ASSERT_EQ(1U, change.changed_player_mask);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.apply_snapshot(baseline));
    FT_ASSERT_EQ(1, check_failed_application(engine, expected, call,
        SNAPSHOT_STAGE_BYTES[call - 1U], [&]()
    {
        return (engine.apply_delta(change));
    }));
    FT_ASSERT_EQ(1, check_snapshot_records(change));
    return (1);
}

static int32_t check_restore_rollback(ft_size_t call, ft_size_t bytes)
{
    card_game_engine engine;
    std::vector<uint8_t> wire;
    uint64_t expected = 0U;

    FT_ASSERT_EQ(1, populate_snapshot_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&expected));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.serialize_snapshot(wire));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.modify_player_health(0U, -3));
    FT_ASSERT_EQ(1, check_failed_application(engine, expected, call, bytes, [&]()
    {
        return (engine.restore_snapshot(wire.data(), wire.size()));
    }));
    return (1);
}

FT_TEST(test_card_game_engine_apply_snapshot_before_state_denied_candidate)
{
    FT_ASSERT_EQ(1, check_snapshot_rollback(1U));
    return (1);
}

FT_TEST(test_card_game_engine_apply_delta_before_state_denied_candidate)
{
    FT_ASSERT_EQ(1, check_delta_rollback(1U));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_before_state_denied_candidate)
{
    FT_ASSERT_EQ(1, check_restore_rollback(9U, SNAPSHOT_STAGE_BYTES[0]));
    return (1);
}

FT_TEST(test_card_game_engine_apply_snapshot_before_state_denied_events)
{
    FT_ASSERT_EQ(1, check_snapshot_rollback(2U));
    return (1);
}

FT_TEST(test_card_game_engine_apply_delta_before_state_denied_events)
{
    FT_ASSERT_EQ(1, check_delta_rollback(2U));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_decode_denied_events)
{
    FT_ASSERT_EQ(1, check_restore_rollback(1U, SNAPSHOT_STAGE_BYTES[1]));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_before_state_denied_events)
{
    FT_ASSERT_EQ(1, check_restore_rollback(10U, SNAPSHOT_STAGE_BYTES[1]));
    return (1);
}

FT_TEST(test_card_game_engine_apply_snapshot_before_state_denied_host_intents)
{
    FT_ASSERT_EQ(1, check_snapshot_rollback(3U));
    return (1);
}

FT_TEST(test_card_game_engine_apply_delta_before_state_denied_host_intents)
{
    FT_ASSERT_EQ(1, check_delta_rollback(3U));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_decode_denied_host_intents)
{
    FT_ASSERT_EQ(1, check_restore_rollback(2U, SNAPSHOT_STAGE_BYTES[2]));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_before_state_denied_host_intents)
{
    FT_ASSERT_EQ(1, check_restore_rollback(11U, SNAPSHOT_STAGE_BYTES[2]));
    return (1);
}

FT_TEST(test_card_game_engine_apply_snapshot_before_state_denied_zone_entries)
{
    FT_ASSERT_EQ(1, check_snapshot_rollback(4U));
    return (1);
}

FT_TEST(test_card_game_engine_apply_delta_before_state_denied_zone_entries)
{
    FT_ASSERT_EQ(1, check_delta_rollback(4U));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_decode_denied_zone_entries)
{
    FT_ASSERT_EQ(1, check_restore_rollback(3U, SNAPSHOT_STAGE_BYTES[3]));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_before_state_denied_zone_entries)
{
    FT_ASSERT_EQ(1, check_restore_rollback(12U, SNAPSHOT_STAGE_BYTES[3]));
    return (1);
}

FT_TEST(test_card_game_engine_apply_snapshot_before_state_denied_pools)
{
    FT_ASSERT_EQ(1, check_snapshot_rollback(5U));
    return (1);
}

FT_TEST(test_card_game_engine_apply_delta_before_state_denied_pools)
{
    FT_ASSERT_EQ(1, check_delta_rollback(5U));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_decode_denied_pools)
{
    FT_ASSERT_EQ(1, check_restore_rollback(4U, SNAPSHOT_STAGE_BYTES[4]));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_before_state_denied_pools)
{
    FT_ASSERT_EQ(1, check_restore_rollback(13U, SNAPSHOT_STAGE_BYTES[4]));
    return (1);
}

FT_TEST(test_card_game_engine_apply_snapshot_before_state_denied_units)
{
    FT_ASSERT_EQ(1, check_snapshot_rollback(6U));
    return (1);
}

FT_TEST(test_card_game_engine_apply_delta_before_state_denied_units)
{
    FT_ASSERT_EQ(1, check_delta_rollback(6U));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_decode_denied_units)
{
    FT_ASSERT_EQ(1, check_restore_rollback(5U, SNAPSHOT_STAGE_BYTES[5]));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_before_state_denied_units)
{
    FT_ASSERT_EQ(1, check_restore_rollback(14U, SNAPSHOT_STAGE_BYTES[5]));
    return (1);
}

FT_TEST(test_card_game_engine_apply_snapshot_before_state_denied_allowances)
{
    FT_ASSERT_EQ(1, check_snapshot_rollback(7U));
    return (1);
}

FT_TEST(test_card_game_engine_apply_delta_before_state_denied_allowances)
{
    FT_ASSERT_EQ(1, check_delta_rollback(7U));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_decode_denied_allowances)
{
    FT_ASSERT_EQ(1, check_restore_rollback(6U, SNAPSHOT_STAGE_BYTES[6]));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_before_state_denied_allowances)
{
    FT_ASSERT_EQ(1, check_restore_rollback(15U, SNAPSHOT_STAGE_BYTES[6]));
    return (1);
}

FT_TEST(test_card_game_engine_apply_snapshot_before_state_denied_choices)
{
    FT_ASSERT_EQ(1, check_snapshot_rollback(8U));
    return (1);
}

FT_TEST(test_card_game_engine_apply_delta_before_state_denied_choices)
{
    FT_ASSERT_EQ(1, check_delta_rollback(8U));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_decode_denied_choices)
{
    FT_ASSERT_EQ(1, check_restore_rollback(7U, SNAPSHOT_STAGE_BYTES[7]));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_before_state_denied_choices)
{
    FT_ASSERT_EQ(1, check_restore_rollback(16U, SNAPSHOT_STAGE_BYTES[7]));
    return (1);
}

FT_TEST(test_card_game_engine_apply_snapshot_before_state_denied_usage_limits)
{
    FT_ASSERT_EQ(1, check_snapshot_rollback(9U));
    return (1);
}

FT_TEST(test_card_game_engine_apply_delta_before_state_denied_usage_limits)
{
    FT_ASSERT_EQ(1, check_delta_rollback(9U));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_decode_denied_usage_limits)
{
    FT_ASSERT_EQ(1, check_restore_rollback(8U, SNAPSHOT_STAGE_BYTES[8]));
    return (1);
}

FT_TEST(test_card_game_engine_restore_snapshot_before_state_denied_usage_limits)
{
    FT_ASSERT_EQ(1, check_restore_rollback(17U, SNAPSHOT_STAGE_BYTES[8]));
    return (1);
}

#endif
