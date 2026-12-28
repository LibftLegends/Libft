#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Simulation/simulation.hpp"

struct replay_game
{
    uint64_t position;
    uint64_t count;
    ft_simulation_record entries[8];
};

static int32_t update_position(void *context, const ft_simulation_tick &tick) noexcept
{
    replay_game *game = static_cast<replay_game *>(context);

    game->position += tick.config.seed + tick.index + tick.actions.held
        + tick.actions.pressed * 2U + tick.actions.released * 3U;
    return (FT_ERR_SUCCESS);
}

static uint64_t position_hash(const void *context) noexcept
{
    const replay_game *game = static_cast<const replay_game *>(context);

    return (game->position);
}

static void record_position(void *context, const ft_simulation_record &entry) noexcept
{
    replay_game *game = static_cast<replay_game *>(context);

    if (game->count < 8U)
        game->entries[game->count] = entry;
    game->count++;
    return ;
}

static int32_t initialize_replay(ft_simulation &simulation, replay_game &game)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.update = update_position;
    callbacks.record = record_position;
    callbacks.state_hash = position_hash;
    return (simulation.initialize({4U, 7U, 13U}, callbacks, &game));
}

FT_TEST(test_engine_simulation_record_and_replay_seeded_ticks_in_order)
{
    ft_simulation original;
    ft_simulation restored;
    replay_game first = {};
    replay_game second = {};
    ft_simulation_difference difference = {};
    uint64_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_replay(original, first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_replay(restored, second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original.submit({1U, 1U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original.advance(1000000000U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original.submit({0U, 0U, 1U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original.step());
    FT_ASSERT_EQ(5U, first.count);
    FT_ASSERT_EQ(1U, first.entries[0].tick.actions.pressed);
    FT_ASSERT_EQ(0U, first.entries[1].tick.actions.pressed);
    FT_ASSERT_EQ(1U, first.entries[4].tick.actions.released);
    while (index < first.count)
    {
        FT_ASSERT_EQ(index, first.entries[index].tick.index);
        FT_ASSERT_EQ(FT_TRUE, first.entries[index].has_hash);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.replay(first.entries[index], difference));
        FT_ASSERT_EQ(first.entries[index].state_hash, second.position);
        index++;
    }
    FT_ASSERT_EQ(0U, second.count);
    FT_ASSERT_EQ(54U, first.position);
    FT_ASSERT_EQ(first.position, second.position);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.step());
    FT_ASSERT_EQ(first.position, second.position);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_midpoint_restore_keeps_time_and_pending_edges)
{
    ft_simulation original;
    ft_simulation restored;
    replay_game first = {};
    replay_game second = {};
    ft_simulation_snapshot checkpoint = {};
    ft_simulation_snapshot after = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_replay(original, first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original.advance(1125000000U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original.submit({2U, 2U, 1U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original.capture(checkpoint));
    second.position = first.position;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_replay(restored, second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.restore(checkpoint));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original.advance(125000000U, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.advance(0U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.advance(125000000U, 1U));
    FT_ASSERT_EQ(first.position, second.position);
    FT_ASSERT_EQ(3U, second.count);
    FT_ASSERT_EQ(2U, second.entries[0].tick.index);
    FT_ASSERT_EQ(2U, second.entries[0].tick.actions.pressed);
    FT_ASSERT_EQ(0U, second.entries[1].tick.actions.pressed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.capture(after));
    FT_ASSERT_EQ(5U, after.next.index);
    FT_ASSERT_EQ(0U, after.fraction);
    FT_ASSERT_EQ(0U, after.pending_ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_corrupt_snapshots_do_not_replace_live_state)
{
    ft_simulation simulation;
    replay_game game = {};
    ft_simulation_snapshot saved = {};
    ft_simulation_snapshot invalid = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_replay(simulation, game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(125000000U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.submit({1U, 2U, 4U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(saved));
    invalid = saved;
    invalid.version++;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, simulation.restore(invalid));
    invalid = saved;
    invalid.next.config.seed++;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, simulation.restore(invalid));
    invalid = saved;
    invalid.next.config.tick_rate++;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, simulation.restore(invalid));
    invalid = saved;
    invalid.next.config.content_version++;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, simulation.restore(invalid));
    invalid = saved;
    invalid.fraction = FT_SIMULATION_SECOND;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, simulation.restore(invalid));
    invalid = saved;
    invalid.next.index = UINT64_MAX;
    invalid.pending_ticks = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, simulation.restore(invalid));
    invalid = saved;
    invalid.paused = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, simulation.restore(invalid));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(125000000U, 1U));
    FT_ASSERT_EQ(1U, game.count);
    FT_ASSERT_EQ(24U, game.position);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_replay_rejects_gaps_duplicates_and_incompatibility)
{
    ft_simulation simulation;
    replay_game game = {};
    ft_simulation_record entry = {};
    ft_simulation_difference difference = {14U, 15U, 16U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_replay(simulation, game));
    entry.tick.config = {4U, 7U, 13U};
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, simulation.replay(entry, difference));
    entry.version = FT_SIMULATION_VERSION;
    entry.tick.index = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, simulation.replay(entry, difference));
    entry.tick.index = 0U;
    entry.tick.config.seed++;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, simulation.replay(entry, difference));
    entry.tick.config.seed--;
    entry.has_hash = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, simulation.replay(entry, difference));
    FT_ASSERT_EQ(0U, game.position);
    FT_ASSERT_EQ(14U, difference.tick);
    entry.has_hash = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.replay(entry, difference));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, simulation.replay(entry, difference));
    FT_ASSERT_EQ(7U, game.position);
    FT_ASSERT_EQ(1U, simulation.completed_ticks());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_replay_requires_hash_callback_for_checked_records)
{
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};
    replay_game game = {};
    ft_simulation_difference difference = {};

    callbacks.update = update_position;
    callbacks.record = record_position;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({4U, 7U, 13U}, callbacks, &game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(FT_FALSE, game.entries[0].has_hash);
    game.entries[0].tick.index = 1U;
    game.entries[0].has_hash = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, simulation.replay(game.entries[0], difference));
    FT_ASSERT_EQ(7U, game.position);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_first_divergence_requires_explicit_restore)
{
    ft_simulation simulation;
    replay_game game = {};
    ft_simulation_record entry = {};
    ft_simulation_difference difference = {};
    ft_simulation_snapshot snapshot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_replay(simulation, game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    entry = game.entries[0];
    entry.tick.index = 1U;
    entry.state_hash = 21U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, simulation.replay(entry, difference));
    FT_ASSERT_EQ(1U, difference.tick);
    FT_ASSERT_EQ(21U, difference.expected);
    FT_ASSERT_EQ(15U, difference.actual);
    FT_ASSERT_EQ(1U, simulation.completed_ticks());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, simulation.step());
    FT_ASSERT_EQ(15U, game.position);
    game.position = 7U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.restore(snapshot));
    entry.state_hash = 15U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.replay(entry, difference));
    FT_ASSERT_EQ(2U, simulation.completed_ticks());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}
