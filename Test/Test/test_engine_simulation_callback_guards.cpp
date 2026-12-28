#include "test_engine_simulation_callback_helpers.hpp"

static int32_t verify_guard(uint32_t phase, simulation_attempt attempt)
{
    ft_simulation active;
    ft_simulation other;
    ft_simulation_snapshot after = {};
    ft_simulation_callbacks callbacks = {guard_input, guard_update,
        guard_physics, guard_events, guard_commit, guard_hash, guard_record};
    simulation_dispatch_probe probe = {};
    ft_bool rejected = FT_FALSE;

    probe.active = &active;
    probe.other = &other;
    probe.target = phase;
    probe.attempt = attempt;
    probe.rejected = &rejected;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, active.initialize({10U, 3U, 4U}, callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize({20U, 5U, 6U}, callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, active.capture(probe.saved));
    probe.entry.version = FT_SIMULATION_VERSION;
    probe.entry.tick = probe.saved.next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, active.submit({1U, 2U, 4U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, active.advance(250000000U, 1U));
    FT_ASSERT_EQ(FT_TRUE, rejected);
    FT_ASSERT_EQ(123457U, probe.order);
    FT_ASSERT_EQ(12345U, probe.entry.state_hash);
    FT_ASSERT_EQ(2U, probe.entry.tick.actions.pressed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, active.capture(after));
    FT_ASSERT_EQ(1U, after.next.index);
    FT_ASSERT_EQ(1U, after.pending_ticks);
    FT_ASSERT_EQ(500000000U, after.fraction);
    FT_ASSERT_EQ(1U, after.next.actions.held);
    FT_ASSERT_EQ(0U, after.next.actions.pressed);
    FT_ASSERT_EQ(FT_FALSE, after.paused);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.capture(after));
    FT_ASSERT_EQ(0U, after.next.index);
    FT_ASSERT_EQ(20U, after.next.config.tick_rate);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, active.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_input_callback_rejects_dispatch)
{
    return (verify_guard(1U, TRY_DISPATCH));
}

FT_TEST(test_engine_simulation_input_callback_rejects_input)
{
    return (verify_guard(1U, TRY_INPUT));
}

FT_TEST(test_engine_simulation_input_callback_rejects_snapshot)
{
    return (verify_guard(1U, TRY_SNAPSHOT));
}

FT_TEST(test_engine_simulation_input_callback_rejects_replay)
{
    return (verify_guard(1U, TRY_REPLAY));
}

FT_TEST(test_engine_simulation_input_callback_rejects_cleanup)
{
    return (verify_guard(1U, TRY_CLEANUP));
}

FT_TEST(test_engine_simulation_input_callback_rejects_transfer)
{
    return (verify_guard(1U, TRY_TRANSFER));
}

FT_TEST(test_engine_simulation_update_callback_rejects_dispatch)
{
    return (verify_guard(2U, TRY_DISPATCH));
}

FT_TEST(test_engine_simulation_update_callback_rejects_input)
{
    return (verify_guard(2U, TRY_INPUT));
}

FT_TEST(test_engine_simulation_update_callback_rejects_snapshot)
{
    return (verify_guard(2U, TRY_SNAPSHOT));
}

FT_TEST(test_engine_simulation_update_callback_rejects_replay)
{
    return (verify_guard(2U, TRY_REPLAY));
}

FT_TEST(test_engine_simulation_update_callback_rejects_cleanup)
{
    return (verify_guard(2U, TRY_CLEANUP));
}

FT_TEST(test_engine_simulation_update_callback_rejects_transfer)
{
    return (verify_guard(2U, TRY_TRANSFER));
}

FT_TEST(test_engine_simulation_physics_callback_rejects_dispatch)
{
    return (verify_guard(3U, TRY_DISPATCH));
}

FT_TEST(test_engine_simulation_physics_callback_rejects_input)
{
    return (verify_guard(3U, TRY_INPUT));
}

FT_TEST(test_engine_simulation_physics_callback_rejects_snapshot)
{
    return (verify_guard(3U, TRY_SNAPSHOT));
}

FT_TEST(test_engine_simulation_physics_callback_rejects_replay)
{
    return (verify_guard(3U, TRY_REPLAY));
}

FT_TEST(test_engine_simulation_physics_callback_rejects_cleanup)
{
    return (verify_guard(3U, TRY_CLEANUP));
}

FT_TEST(test_engine_simulation_physics_callback_rejects_transfer)
{
    return (verify_guard(3U, TRY_TRANSFER));
}

FT_TEST(test_engine_simulation_events_callback_rejects_dispatch)
{
    return (verify_guard(4U, TRY_DISPATCH));
}

FT_TEST(test_engine_simulation_events_callback_rejects_input)
{
    return (verify_guard(4U, TRY_INPUT));
}

FT_TEST(test_engine_simulation_events_callback_rejects_snapshot)
{
    return (verify_guard(4U, TRY_SNAPSHOT));
}

FT_TEST(test_engine_simulation_events_callback_rejects_replay)
{
    return (verify_guard(4U, TRY_REPLAY));
}

FT_TEST(test_engine_simulation_events_callback_rejects_cleanup)
{
    return (verify_guard(4U, TRY_CLEANUP));
}

FT_TEST(test_engine_simulation_events_callback_rejects_transfer)
{
    return (verify_guard(4U, TRY_TRANSFER));
}

FT_TEST(test_engine_simulation_commit_callback_rejects_dispatch)
{
    return (verify_guard(5U, TRY_DISPATCH));
}

FT_TEST(test_engine_simulation_commit_callback_rejects_input)
{
    return (verify_guard(5U, TRY_INPUT));
}

FT_TEST(test_engine_simulation_commit_callback_rejects_snapshot)
{
    return (verify_guard(5U, TRY_SNAPSHOT));
}

FT_TEST(test_engine_simulation_commit_callback_rejects_replay)
{
    return (verify_guard(5U, TRY_REPLAY));
}

FT_TEST(test_engine_simulation_commit_callback_rejects_cleanup)
{
    return (verify_guard(5U, TRY_CLEANUP));
}

FT_TEST(test_engine_simulation_commit_callback_rejects_transfer)
{
    return (verify_guard(5U, TRY_TRANSFER));
}

FT_TEST(test_engine_simulation_hash_callback_rejects_dispatch)
{
    return (verify_guard(6U, TRY_DISPATCH));
}

FT_TEST(test_engine_simulation_hash_callback_rejects_input)
{
    return (verify_guard(6U, TRY_INPUT));
}

FT_TEST(test_engine_simulation_hash_callback_rejects_snapshot)
{
    return (verify_guard(6U, TRY_SNAPSHOT));
}

FT_TEST(test_engine_simulation_hash_callback_rejects_replay)
{
    return (verify_guard(6U, TRY_REPLAY));
}

FT_TEST(test_engine_simulation_hash_callback_rejects_cleanup)
{
    return (verify_guard(6U, TRY_CLEANUP));
}

FT_TEST(test_engine_simulation_hash_callback_rejects_transfer)
{
    return (verify_guard(6U, TRY_TRANSFER));
}

FT_TEST(test_engine_simulation_record_callback_rejects_dispatch)
{
    return (verify_guard(7U, TRY_DISPATCH));
}

FT_TEST(test_engine_simulation_record_callback_rejects_input)
{
    return (verify_guard(7U, TRY_INPUT));
}

FT_TEST(test_engine_simulation_record_callback_rejects_snapshot)
{
    return (verify_guard(7U, TRY_SNAPSHOT));
}

FT_TEST(test_engine_simulation_record_callback_rejects_replay)
{
    return (verify_guard(7U, TRY_REPLAY));
}

FT_TEST(test_engine_simulation_record_callback_rejects_cleanup)
{
    return (verify_guard(7U, TRY_CLEANUP));
}

FT_TEST(test_engine_simulation_record_callback_rejects_transfer)
{
    return (verify_guard(7U, TRY_TRANSFER));
}
