#include "test_engine_scene_helpers.hpp"

struct scene_session
{
    scene_probe probe;
    ft_scene_manager manager;
    ft_simulation simulation;
    ft_simulation_record records[4];
    uint64_t before_commit[4];
};

static int32_t run_scene_update(void *context, const ft_simulation_tick &tick) noexcept
{
    scene_session &session = *static_cast<scene_session *>(context);

    session.probe.request = 0U;
    if ((tick.actions.pressed & 1U) != 0U)
        session.probe.request = 2U;
    return (session.manager.update(tick));
}

static int32_t run_scene_commit(void *context, const ft_simulation_tick &tick) noexcept
{
    scene_session &session = *static_cast<scene_session *>(context);

    if (tick.index >= 4U)
        return (FT_ERR_OUT_OF_RANGE);
    session.before_commit[tick.index] = session.manager.active_id();
    return (session.manager.commit());
}

static uint64_t scene_hash(const void *context) noexcept
{
    return (static_cast<const scene_session *>(context)->manager.active_id());
}

static void record_scene(void *context, const ft_simulation_record &entry) noexcept
{
    if (entry.tick.index < 4U)
        static_cast<scene_session *>(context)->records[entry.tick.index] = entry;
    return ;
}

static int32_t start_session(scene_session &session)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.update = run_scene_update;
    callbacks.commit = run_scene_commit;
    callbacks.state_hash = scene_hash;
    callbacks.record = record_scene;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.manager.initialize(SCENE_CALLBACKS, &session.probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.manager.request(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.manager.commit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.simulation.initialize({100U, 17U, 1U}, callbacks, &session));
    return (1);
}

FT_TEST(test_engine_scene_simulation_commit_before_hash_and_replay)
{
    scene_session live = {};
    scene_session replay = {};
    ft_simulation_difference difference = {};

    FT_ASSERT_EQ(1, start_session(live));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.simulation.advance(15000000U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.simulation.submit({1U, 1U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.simulation.advance(25000000U, 4U));
    FT_ASSERT_EQ(4U, live.simulation.completed_ticks());
    FT_ASSERT_EQ(1U, live.before_commit[1]);
    FT_ASSERT_EQ(2U, live.before_commit[2]);
    FT_ASSERT_EQ(1U, live.records[0].state_hash);
    FT_ASSERT_EQ(2U, live.records[1].state_hash);
    FT_ASSERT_EQ(0U, live.records[2].tick.actions.pressed);
    FT_ASSERT_EQ(1U, live.probe.released);
    FT_ASSERT_EQ(1, start_session(replay));
    ft_size_t index = 0U;

    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, replay.simulation.replay(live.records[index], difference));
        FT_ASSERT_EQ(live.before_commit[index], replay.before_commit[index]);
        FT_ASSERT_EQ(live.records[index].state_hash, replay.manager.active_id());
        ++index;
    }
    FT_ASSERT_STR_EQ(live.probe.events, replay.probe.events);
    FT_ASSERT_EQ(1U, replay.probe.released);
    return (1);
}

FT_TEST(test_engine_scene_simulation_failed_commit_stops_tick_and_preserves_scene)
{
    scene_session session = {};

    FT_ASSERT_EQ(1, start_session(session));
    session.probe.creation_status = FT_ERR_NOT_FOUND;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.simulation.submit({1U, 1U, 0U}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, session.simulation.step());
    FT_ASSERT_EQ(0U, session.simulation.completed_ticks());
    FT_ASSERT_EQ(0U, session.records[0].version);
    FT_ASSERT_EQ(1U, session.manager.active_id());
    FT_ASSERT_EQ(2U, session.manager.pending_id());
    FT_ASSERT_EQ(1U, session.probe.released);
    FT_ASSERT_EQ(2U, session.probe.releases[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.manager.present());
    FT_ASSERT_EQ(1U, session.probe.presented);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, session.simulation.step());
    FT_ASSERT_EQ(1U, session.probe.released);
    return (1);
}
