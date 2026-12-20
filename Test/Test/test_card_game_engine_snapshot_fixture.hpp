#ifndef TEST_CARD_GAME_ENGINE_SNAPSHOT_FIXTURE_HPP
# define TEST_CARD_GAME_ENGINE_SNAPSHOT_FIXTURE_HPP

#include "../test_internal.hpp"
#include "../../Modules/CardGame/card_game.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_cma_failure_injection.hpp"

#ifdef LIBFT_TEST_BUILD

inline int32_t queue_snapshot_intent(const card_game_engine &,
    const card_game_effect_context &, card_game_operation_buffer &operations,
    void *) noexcept
{
    card_game_host_intent intent{};

    intent.type_id = 701U;
    intent.version = 1U;
    intent.field_count = 1U;
    intent.fields[0] = {CARD_GAME_HOST_INTENT_U32, 77U};
    return (operations.append_host_intent(intent));
}

inline int32_t populate_snapshot_engine(card_game_engine &engine)
{
    const card_game_rules rules{3U, 4U, 20U, 5U, 10U, 10U};
    const card_game_card_type_definition type{4U, 1U << 21U, 3U};
    const card_game_card_definition card{1U, CARD_GAME_CREATURE,
        0U, 2, 3, CARD_GAME_NO_EFFECT};
    const card_game_zone_definition zone{21U, 8U, 1U << 4U, FT_TRUE};
    card_game_host_intent_definition intent{};
    uint32_t id = 0U;

    intent.type_id = 701U;
    intent.version = 1U;
    intent.field_count = 1U;
    intent.field_types[0] = CARD_GAME_HOST_INTENT_U32;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(rules));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_card_type(type));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_card_with_type(card, type.type_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_zone(zone));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_host_intent_type(intent));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_effect_callback(
        queue_snapshot_intent, ft_nullptr, 901U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.emit_event(901U, 1U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.resolve_events());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.zone_push_top(0U, 21U, 1U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_resource_pool(1U, 2U, 9U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.add_resource_units(1U, 2U, 4U,
        0U, 0U, FT_FALSE, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.grant_action_allowance(
        0U, 1U, 0U, 1U, 0U, 0U, 0U, 0U, 0U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.open_choice(0U, CARD_GAME_CHOICE_MODE,
        100U, 7U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.add_choice_option(id, {7U, 1U, 2U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_usage_limit(11U, 1U,
        CARD_GAME_USAGE_TURN, 1U, 3U, CARD_GAME_USAGE_ON_ATTEMPT, 0U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.emit_event(902U, 1U, 0U));
    return (1);
}

// Allocation order for this fixture with one record in each collection.
static constexpr ft_size_t SNAPSHOT_STAGE_BYTES[] = {
    sizeof(card_game_snapshot),
    sizeof(card_game_event),
    sizeof(card_game_host_intent_record),
    sizeof(card_game_zone_entry),
    sizeof(card_game_resource_pool),
    sizeof(card_game_resource_unit),
    sizeof(card_game_action_allowance),
    sizeof(card_game_choice),
    sizeof(card_game_usage_limit)
};

template <typename Operation>
static int32_t check_snapshot_allocation(ft_size_t call, ft_size_t bytes,
    Operation operation)
{
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, call));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = operation();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(call, controller.allocation_attempts);
    FT_ASSERT_EQ(bytes, controller.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    return (1);
}

template <typename State>
static int32_t check_snapshot_records(const State &state)
{
    uint32_t count = 0U;
    card_game_host_intent_record record{};

    FT_ASSERT_EQ(1U, state.event_count);
    FT_ASSERT_EQ(902U, state.events[0].event_type);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.host_intents.get_count(&count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.host_intents.get_record(0U, &record));
    FT_ASSERT_EQ(77U, record.intent.fields[0].value);
    FT_ASSERT_EQ(record.sequence + 1U, state.next_host_intent_sequence);
    FT_ASSERT_EQ(1U, state.zones.entry_count);
    FT_ASSERT_EQ(1U, state.zones.entries[0].card_id);
    FT_ASSERT_EQ(1U, state.resources.pool_count);
    FT_ASSERT_EQ(4U, state.resources.pools[0].current_amount);
    FT_ASSERT_EQ(1U, state.resources.unit_count);
    FT_ASSERT_EQ(4U, state.resources.units[0].amount);
    FT_ASSERT_EQ(1U, state.allowances.count);
    FT_ASSERT_EQ(1U, state.allowances.allowances[0].remaining_uses);
    FT_ASSERT_EQ(1U, state.choices.count);
    FT_ASSERT_EQ(7U, state.choices.choices[0].default_option_id);
    FT_ASSERT_EQ(1U, state.usage_limits.count);
    FT_ASSERT_EQ(11U, state.usage_limits.limits[0].key_id);
    return (1);
}

#endif
#endif
