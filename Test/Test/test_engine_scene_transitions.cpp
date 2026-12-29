#include "test_engine_scene_helpers.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"

FT_TEST(test_engine_scene_transition_commit_order_and_reentry)
{
    scene_probe probe = {};
    ft_scene_manager manager;
    ft_simulation_tick tick = {};

    probe.manager = &manager;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize(SCENE_CALLBACKS, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.commit());
    probe.request = 2U;
    tick.index = 73U;
    tick.actions.pressed = 5U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.update(tick));
    FT_ASSERT_EQ(73U, probe.tick);
    FT_ASSERT_EQ(5U, probe.pressed);
    FT_ASSERT_EQ(1U, probe.updated);
    FT_ASSERT_EQ(1U, manager.active_id());
    FT_ASSERT_EQ(2U, manager.pending_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.present());
    FT_ASSERT_EQ(1U, probe.presented);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.commit());
    FT_ASSERT_EQ(2U, manager.active_id());
    FT_ASSERT_EQ(0U, manager.pending_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.present());
    FT_ASSERT_EQ(2U, probe.presented);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.destroy());
    FT_ASSERT_EQ(7U, probe.event_count);
    FT_ASSERT_STR_EQ("CUPCRPR", probe.events);
    FT_ASSERT_EQ(0U, probe.visible[0]);
    FT_ASSERT_EQ(1U, probe.pending[0]);
    FT_ASSERT_EQ(1U, probe.visible[3]);
    FT_ASSERT_EQ(2U, probe.pending[3]);
    FT_ASSERT_EQ(2U, probe.visible[4]);
    FT_ASSERT_EQ(0U, probe.pending[4]);
    FT_ASSERT_EQ(2U, probe.released);
    FT_ASSERT_EQ(1U, probe.releases[0]);
    FT_ASSERT_EQ(2U, probe.releases[1]);
    FT_ASSERT(!probe.violation);
    return (1);
}

FT_TEST(test_engine_scene_transition_partial_failure_retains_live_scene_and_retries)
{
    scene_probe probe = {};
    ft_scene_manager manager;

    probe.manager = &manager;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize(SCENE_CALLBACKS, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.commit());
    const void *original = probe.active;

    probe.creation_status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(3U));
    FT_ASSERT_EQ(FT_ERR_IO, manager.commit());
    FT_ASSERT_EQ(1U, probe.released);
    FT_ASSERT_EQ(3U, probe.releases[0]);
    FT_ASSERT_EQ(1U, probe.visible[2]);
    FT_ASSERT_EQ(3U, probe.pending[2]);
    FT_ASSERT_EQ(1U, manager.active_id());
    FT_ASSERT_EQ(3U, manager.pending_id());
    FT_ASSERT_EQ(original, manager._active);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.update({}));
    FT_ASSERT_EQ(1U, probe.updated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.present());
    FT_ASSERT_EQ(1U, probe.presented);
    probe.creation_status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.commit());
    FT_ASSERT_EQ(3U, manager.active_id());
    FT_ASSERT_EQ(2U, probe.released);
    FT_ASSERT_EQ(1U, probe.releases[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.destroy());
    FT_ASSERT_EQ(3U, probe.released);
    FT_ASSERT(!probe.violation);
    return (1);
}

FT_TEST(test_engine_scene_transition_missing_and_aliased_candidates)
{
    scene_probe probe = {};
    ft_scene_manager manager;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize(SCENE_CALLBACKS, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(1U));
    probe.empty = FT_TRUE;
    probe.creation_status = FT_ERR_NOT_FOUND;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, manager.commit());
    probe.creation_status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, manager.commit());
    FT_ASSERT_EQ(0U, manager.active_id());
    FT_ASSERT_EQ(1U, manager.pending_id());
    probe.empty = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.commit());
    probe.alias = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, manager.commit());
    probe.creation_status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, manager.commit());
    FT_ASSERT_EQ(0U, probe.released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.cancel());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.present());
    FT_ASSERT_EQ(1U, probe.presented);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.destroy());
    FT_ASSERT_EQ(1U, probe.released);
    return (1);
}

FT_TEST(test_engine_scene_transition_allocation_failure_and_same_id_restart)
{
    scene_probe probe = {};
    ft_scene_manager manager;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize(SCENE_CALLBACKS, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(UINT64_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.commit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(UINT64_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = manager.commit();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(UINT64_MAX, manager.active_id());
    FT_ASSERT_EQ(UINT64_MAX, manager.pending_id());
    FT_ASSERT_EQ(0U, probe.released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.commit());
    FT_ASSERT_EQ(UINT64_MAX, manager.active_id());
    FT_ASSERT_EQ(0U, manager.pending_id());
    FT_ASSERT_EQ(1U, probe.released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.destroy());
    FT_ASSERT_EQ(2U, probe.released);
    return (1);
}
