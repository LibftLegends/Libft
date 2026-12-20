#include "test_card_game_engine_snapshot_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

template <typename State, typename Capture>
static int32_t check_preserved_output(State &output, ft_size_t call,
    Capture capture)
{
    FT_ASSERT_EQ(1, check_snapshot_records(output));
    const auto *events = output.events;
    const auto *intents = output.host_intents._records;
    const auto *entries = output.zones.entries;
    const auto *pools = output.resources.pools;
    const auto *units = output.resources.units;
    const auto *allowances = output.allowances.allowances;
    const auto *choices = output.choices.choices;
    const auto *limits = output.usage_limits.limits;
    const uint64_t event_sequence = output.event_sequence;
    const uint64_t intent_sequence = output.next_host_intent_sequence;

    FT_ASSERT_EQ(1, check_snapshot_allocation(call, SNAPSHOT_STAGE_BYTES[call - 1U],
        capture));
    FT_ASSERT(events == output.events);
    FT_ASSERT(intents == output.host_intents._records);
    FT_ASSERT(entries == output.zones.entries);
    FT_ASSERT(pools == output.resources.pools);
    FT_ASSERT(units == output.resources.units);
    FT_ASSERT(allowances == output.allowances.allowances);
    FT_ASSERT(choices == output.choices.choices);
    FT_ASSERT(limits == output.usage_limits.limits);
    FT_ASSERT_EQ(event_sequence, output.event_sequence);
    FT_ASSERT_EQ(intent_sequence, output.next_host_intent_sequence);
    FT_ASSERT_EQ(1, check_snapshot_records(output));
    return (1);
}

static int32_t check_capture_failure(ft_size_t call)
{
    card_game_engine engine;
    card_game_snapshot output;

    FT_ASSERT_EQ(1, populate_snapshot_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_snapshot(&output));
    const uint64_t sequence = output.state_sequence;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.modify_player_health(0U, -3));
    FT_ASSERT_EQ(1, check_preserved_output(output, call, [&]()
    {
        return (engine.get_snapshot(&output));
    }));
    FT_ASSERT_EQ(sequence, output.state_sequence);
    FT_ASSERT_EQ(20U, output.players[0].health);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_snapshot(&output));
    FT_ASSERT(output.state_sequence > sequence);
    FT_ASSERT_EQ(17U, output.players[0].health);
    FT_ASSERT_EQ(1, check_snapshot_records(output));
    return (1);
}

static int32_t check_delta_failure(ft_size_t call)
{
    card_game_engine engine;
    card_game_snapshot baseline;
    card_game_delta output;

    FT_ASSERT_EQ(1, populate_snapshot_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_snapshot(&baseline));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.modify_player_health(0U, -1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.create_delta(baseline, &output));
    const uint64_t target = output.target_state_sequence;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.modify_player_health(1U, -2));
    FT_ASSERT_EQ(1, check_preserved_output(output, call, [&]()
    {
        return (engine.create_delta(baseline, &output));
    }));
    FT_ASSERT_EQ(baseline.state_sequence, output.base_state_sequence);
    FT_ASSERT_EQ(target, output.target_state_sequence);
    FT_ASSERT_EQ(1U, output.changed_player_mask);
    FT_ASSERT_EQ(19U, output.players[0].health);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.create_delta(baseline, &output));
    FT_ASSERT(output.target_state_sequence > target);
    FT_ASSERT_EQ(3U, output.changed_player_mask);
    FT_ASSERT_EQ(18U, output.players[1].health);
    FT_ASSERT_EQ(1, check_snapshot_records(output));
    return (1);
}

FT_TEST(test_card_game_engine_get_snapshot_denied_candidate)
{
    FT_ASSERT_EQ(1, check_capture_failure(1U));
    return (1);
}

FT_TEST(test_card_game_engine_create_delta_denied_candidate)
{
    FT_ASSERT_EQ(1, check_delta_failure(1U));
    return (1);
}

FT_TEST(test_card_game_engine_get_snapshot_denied_events)
{
    FT_ASSERT_EQ(1, check_capture_failure(2U));
    return (1);
}

FT_TEST(test_card_game_engine_create_delta_denied_events)
{
    FT_ASSERT_EQ(1, check_delta_failure(2U));
    return (1);
}

FT_TEST(test_card_game_engine_get_snapshot_denied_host_intents)
{
    FT_ASSERT_EQ(1, check_capture_failure(3U));
    return (1);
}

FT_TEST(test_card_game_engine_create_delta_denied_host_intents)
{
    FT_ASSERT_EQ(1, check_delta_failure(3U));
    return (1);
}

FT_TEST(test_card_game_engine_get_snapshot_denied_zone_entries)
{
    FT_ASSERT_EQ(1, check_capture_failure(4U));
    return (1);
}

FT_TEST(test_card_game_engine_create_delta_denied_zone_entries)
{
    FT_ASSERT_EQ(1, check_delta_failure(4U));
    return (1);
}

FT_TEST(test_card_game_engine_get_snapshot_denied_pools)
{
    FT_ASSERT_EQ(1, check_capture_failure(5U));
    return (1);
}

FT_TEST(test_card_game_engine_create_delta_denied_pools)
{
    FT_ASSERT_EQ(1, check_delta_failure(5U));
    return (1);
}

FT_TEST(test_card_game_engine_get_snapshot_denied_units)
{
    FT_ASSERT_EQ(1, check_capture_failure(6U));
    return (1);
}

FT_TEST(test_card_game_engine_create_delta_denied_units)
{
    FT_ASSERT_EQ(1, check_delta_failure(6U));
    return (1);
}

FT_TEST(test_card_game_engine_get_snapshot_denied_allowances)
{
    FT_ASSERT_EQ(1, check_capture_failure(7U));
    return (1);
}

FT_TEST(test_card_game_engine_create_delta_denied_allowances)
{
    FT_ASSERT_EQ(1, check_delta_failure(7U));
    return (1);
}

FT_TEST(test_card_game_engine_get_snapshot_denied_choices)
{
    FT_ASSERT_EQ(1, check_capture_failure(8U));
    return (1);
}

FT_TEST(test_card_game_engine_create_delta_denied_choices)
{
    FT_ASSERT_EQ(1, check_delta_failure(8U));
    return (1);
}

FT_TEST(test_card_game_engine_get_snapshot_denied_usage_limits)
{
    FT_ASSERT_EQ(1, check_capture_failure(9U));
    return (1);
}

FT_TEST(test_card_game_engine_create_delta_denied_usage_limits)
{
    FT_ASSERT_EQ(1, check_delta_failure(9U));
    return (1);
}

#endif
