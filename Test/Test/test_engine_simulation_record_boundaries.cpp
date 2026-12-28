#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Simulation/simulation.hpp"

struct replay_slot
{
    ft_simulation_record entry;
    uint64_t value;
    uint64_t calls;
    ft_bool clear_slot;
};

static int32_t overwrite_record(void *context, const ft_simulation_tick &tick) noexcept
{
    replay_slot *slot = static_cast<replay_slot *>(context);

    slot->calls++;
    slot->value += tick.actions.held;
    if (slot->clear_slot == FT_TRUE)
        slot->entry = {};
    else
        slot->entry.state_hash = slot->value + 1U;
    return (FT_ERR_SUCCESS);
}

static uint64_t slot_hash(const void *context) noexcept
{
    const replay_slot *slot = static_cast<const replay_slot *>(context);

    return (slot->value);
}

static int32_t start_replay(ft_simulation &simulation, replay_slot &slot)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.update = overwrite_record;
    callbacks.state_hash = slot_hash;
    slot.entry.version = FT_SIMULATION_VERSION;
    slot.entry.tick.config = {30U, 55U, 99U};
    slot.entry.tick.actions = {13U, 7U, 1U};
    slot.entry.has_hash = FT_TRUE;
    slot.entry.state_hash = 13U;
    return (simulation.initialize(slot.entry.tick.config, callbacks, &slot));
}

FT_TEST(test_engine_simulation_cleared_record_still_detects_divergence)
{
    ft_simulation simulation;
    ft_simulation_difference difference = {};
    replay_slot slot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_replay(simulation, slot));
    slot.clear_slot = FT_TRUE;
    slot.entry.state_hash = 12U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, simulation.replay(slot.entry, difference));
    FT_ASSERT_EQ(0U, slot.entry.version);
    FT_ASSERT_EQ(0U, simulation.completed_ticks());
    FT_ASSERT_EQ(0U, difference.tick);
    FT_ASSERT_EQ(12U, difference.expected);
    FT_ASSERT_EQ(13U, difference.actual);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, simulation.step());
    FT_ASSERT_EQ(1U, slot.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    slot = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_replay(simulation, slot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.replay(slot.entry, difference));
    FT_ASSERT_EQ(1U, simulation.completed_ticks());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_reused_record_does_not_create_false_mismatch)
{
    ft_simulation simulation;
    ft_simulation_difference difference = {2U, 3U, 5U};
    replay_slot slot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_replay(simulation, slot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.replay(slot.entry, difference));
    FT_ASSERT_EQ(14U, slot.entry.state_hash);
    FT_ASSERT_EQ(1U, simulation.completed_ticks());
    FT_ASSERT_EQ(2U, difference.tick);
    FT_ASSERT_EQ(3U, difference.expected);
    FT_ASSERT_EQ(5U, difference.actual);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

static int32_t verify_bad_record(ft_simulation &simulation, replay_slot &slot,
    int32_t expected)
{
    ft_simulation_difference difference = {11U, 12U, 13U};
    ft_simulation_snapshot after = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.submit({7U, 3U, 2U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(50000000U, 0U));
    FT_ASSERT_EQ(expected, simulation.replay(slot.entry, difference));
    FT_ASSERT_EQ(0U, slot.calls);
    FT_ASSERT_EQ(11U, difference.tick);
    FT_ASSERT_EQ(12U, difference.expected);
    FT_ASSERT_EQ(13U, difference.actual);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(after));
    FT_ASSERT_EQ(0U, after.next.index);
    FT_ASSERT_EQ(7U, after.next.actions.held);
    FT_ASSERT_EQ(3U, after.next.actions.pressed);
    FT_ASSERT_EQ(2U, after.next.actions.released);
    FT_ASSERT_EQ(1U, after.pending_ticks);
    FT_ASSERT_EQ(500000000U, after.fraction);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(7U, slot.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_replay_future_version_preserves_pending_work)
{
    ft_simulation simulation;
    replay_slot slot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_replay(simulation, slot));
    slot.entry.version++;
    return (verify_bad_record(simulation, slot, FT_ERR_CONFIGURATION));
}

FT_TEST(test_engine_simulation_replay_wrong_rate_preserves_pending_work)
{
    ft_simulation simulation;
    replay_slot slot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_replay(simulation, slot));
    slot.entry.tick.config.tick_rate++;
    return (verify_bad_record(simulation, slot, FT_ERR_CONFIGURATION));
}

FT_TEST(test_engine_simulation_replay_wrong_content_preserves_pending_work)
{
    ft_simulation simulation;
    replay_slot slot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_replay(simulation, slot));
    slot.entry.tick.config.content_version++;
    return (verify_bad_record(simulation, slot, FT_ERR_CONFIGURATION));
}

FT_TEST(test_engine_simulation_replay_wrong_seed_preserves_pending_work)
{
    ft_simulation simulation;
    replay_slot slot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_replay(simulation, slot));
    slot.entry.tick.config.seed++;
    return (verify_bad_record(simulation, slot, FT_ERR_CONFIGURATION));
}

FT_TEST(test_engine_simulation_replay_bad_hash_flag_preserves_pending_work)
{
    ft_simulation simulation;
    replay_slot slot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_replay(simulation, slot));
    slot.entry.has_hash = 255U;
    return (verify_bad_record(simulation, slot, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_engine_simulation_replay_last_index_preserves_pending_work)
{
    ft_simulation simulation;
    replay_slot slot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_replay(simulation, slot));
    slot.entry.tick.index = UINT64_MAX;
    return (verify_bad_record(simulation, slot, FT_ERR_INVALID_ARGUMENT));
}

FT_TEST(test_engine_simulation_replay_while_paused_consumes_exactly_one_due_tick)
{
    ft_simulation simulation;
    replay_slot slot = {};
    ft_simulation_snapshot after = {};
    ft_simulation_difference difference = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_replay(simulation, slot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(150000000U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.submit({88U, 2U, 5U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.replay(slot.entry, difference));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(after));
    FT_ASSERT_EQ(1U, after.next.index);
    FT_ASSERT_EQ(3U, after.pending_ticks);
    FT_ASSERT_EQ(500000000U, after.fraction);
    FT_ASSERT_EQ(FT_TRUE, after.paused);
    FT_ASSERT_EQ(13U, after.next.actions.held);
    FT_ASSERT_EQ(0U, after.next.actions.pressed);
    FT_ASSERT_EQ(0U, after.next.actions.released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(0U, 3U));
    FT_ASSERT_EQ(1U, slot.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_max_tick_replay_rejected_before_callbacks)
{
    ft_simulation simulation;
    ft_simulation_snapshot snapshot = {};
    replay_slot slot = {};
    ft_simulation_difference difference = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_replay(simulation, slot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    snapshot.next.index = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.restore(snapshot));
    slot.entry.tick.index = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, simulation.replay(slot.entry, difference));
    FT_ASSERT_EQ(0U, slot.calls);
    FT_ASSERT_EQ(UINT64_MAX, simulation.completed_ticks());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_unchecked_record_ignores_unused_hash)
{
    ft_simulation simulation;
    ft_simulation_difference difference = {};
    replay_slot slot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_replay(simulation, slot));
    slot.entry.has_hash = FT_FALSE;
    slot.entry.state_hash = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.replay(slot.entry, difference));
    FT_ASSERT_EQ(1U, simulation.completed_ticks());
    FT_ASSERT_EQ(13U, slot.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}
