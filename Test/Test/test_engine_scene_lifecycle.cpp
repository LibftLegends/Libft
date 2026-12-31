#include "test_engine_scene_helpers.hpp"
#include "test_lifecycle_guard_fixture.hpp"

static int32_t check_scene_guards(ft_scene_manager &manager)
{
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)manager.request(1U);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)manager.cancel();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)manager.commit();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)manager.update({});
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)manager.present();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)manager.active_id();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)manager.pending_id();
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_scene_lifecycle_guards)
{
    scene_probe probe = {};
    ft_scene_manager manager;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, manager._initialised_state);
    FT_ASSERT_EQ(1, check_scene_guards(manager));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)manager.move(manager);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize(SCENE_CALLBACKS, &probe));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)manager.initialize(SCENE_CALLBACKS, &probe);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.destroy());
    FT_ASSERT_EQ(1, check_scene_guards(manager));
    return (1);
}

FT_TEST(test_engine_scene_lifecycle_failed_setup_retry_and_headless_cleanup)
{
    scene_probe probe = {};
    {
        ft_scene_manager manager;
        ft_scene_callbacks callbacks = SCENE_CALLBACKS;

        callbacks.create = nullptr;
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, manager.initialize(callbacks, &probe));
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, manager._initialised_state);
        callbacks = SCENE_CALLBACKS;
        callbacks.update = nullptr;
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, manager.initialize(callbacks, &probe));
        callbacks = SCENE_CALLBACKS;
        callbacks.release = nullptr;
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, manager.initialize(callbacks, &probe));
        callbacks = SCENE_CALLBACKS;
        callbacks.present = nullptr;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize(callbacks, &probe));
        callbacks.create = nullptr;
        FT_ASSERT_EQ(0U, manager.active_id());
        FT_ASSERT_EQ(0U, manager.pending_id());
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, manager.update({}));
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, manager.present());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.commit());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.cancel());
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, manager.request(0U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(4U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(4U));
        FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, manager.request(5U));
        FT_ASSERT_EQ(4U, manager.pending_id());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.cancel());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.commit());
        FT_ASSERT_EQ(0U, probe.event_count);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(8U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.commit());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.present());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(9U));
    }
    FT_ASSERT_STR_EQ("CR", probe.events);
    FT_ASSERT_EQ(1U, probe.released);
    FT_ASSERT_EQ(8U, probe.releases[0]);
    return (1);
}

FT_TEST(test_engine_scene_update_and_present_failures_preserve_requests)
{
    scene_probe probe = {};
    ft_scene_manager manager;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize(SCENE_CALLBACKS, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.commit());
    probe.request = 2U;
    probe.update_status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, manager.update({}));
    FT_ASSERT_EQ(0U, manager.pending_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(3U));
    probe.update_status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, manager.update({}));
    FT_ASSERT_EQ(3U, manager.pending_id());
    probe.request = 3U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.update({}));
    probe.present_status = FT_ERR_OUT_OF_RANGE;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, manager.present());
    FT_ASSERT_EQ(3U, manager.pending_id());
    FT_ASSERT_EQ(1U, manager.active_id());
    probe.present_status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.present());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.commit());
    FT_ASSERT_EQ(3U, manager.active_id());
    FT_ASSERT(!probe.violation);
    return (1);
}

FT_TEST(test_engine_scene_invalid_and_moved_guards_allow_clean_restart)
{
    scene_probe probe = {};
    ft_scene_manager manager;
    ft_scene_manager owner;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, manager.initialize({}, nullptr));
    FT_ASSERT_EQ(1, check_scene_guards(manager));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize(SCENE_CALLBACKS, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(UINT64_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(manager));
    FT_ASSERT_EQ(1, check_scene_guards(manager));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize(SCENE_CALLBACKS, &probe));
    FT_ASSERT_EQ(0U, manager.active_id());
    FT_ASSERT_EQ(0U, manager.pending_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.commit());
    FT_ASSERT_EQ(UINT64_MAX, owner.active_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1U, probe.released);
    FT_ASSERT_EQ(UINT64_MAX, probe.releases[0]);
    return (1);
}
