#include "test_engine_scene_helpers.hpp"
#include "test_lifecycle_guard_fixture.hpp"

FT_TEST(test_engine_scene_move_live_destination_guards_both_owners)
{
    scene_probe incoming = {};
    scene_probe previous = {};
    ft_scene_manager source;
    ft_scene_manager destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(SCENE_CALLBACKS, &incoming));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(SCENE_CALLBACKS, &previous));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.commit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.request(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.commit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.request(4U));
    previous.manager = &destination;
    previous.incoming = &source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1U, previous.released);
    FT_ASSERT_EQ(3U, previous.releases[0]);
    FT_ASSERT(!previous.violation);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._active == nullptr);
    FT_ASSERT_EQ(1U, destination.active_id());
    FT_ASSERT_EQ(2U, destination.pending_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.commit());
    FT_ASSERT_EQ(1U, incoming.released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.present());
    FT_ASSERT_EQ(2U, incoming.presented);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(SCENE_CALLBACKS, &previous));
    FT_ASSERT_EQ(0U, source.active_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(2U, incoming.released);
    return (1);
}

FT_TEST(test_engine_scene_move_source_and_destination_states)
{
    scene_probe probe = {};
    ft_scene_manager source;
    ft_scene_manager destination;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.move(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(SCENE_CALLBACKS, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(0U, destination.active_id());
    FT_ASSERT_EQ(7U, destination.pending_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.commit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(destination));
    FT_ASSERT_EQ(7U, source.active_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(destination));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(1U, probe.released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    ft_scene_manager fresh;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, fresh.move(destination));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, fresh._initialised_state);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.initialize({}, nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(SCENE_CALLBACKS, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    return (1);
}

static void restart_in_release(void *context, void *scene) noexcept
{
    scene_probe &probe = *static_cast<scene_probe *>(context);

    probe.creation_status = probe.incoming->initialize(SCENE_CALLBACKS, context);
    release_scene(context, scene);
    return ;
}

FT_TEST(test_engine_scene_cleanup_cannot_restart_destroyed_source)
{
    scene_probe probe = {};
    ft_scene_manager source;
    ft_scene_manager destination;
    ft_scene_callbacks callbacks = SCENE_CALLBACKS;

    callbacks.release = restart_in_release;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(SCENE_CALLBACKS, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.request(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.commit());
    probe.incoming = &source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.creation_status);
    FT_ASSERT_EQ(1U, probe.released);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(SCENE_CALLBACKS, &probe));
    FT_ASSERT_EQ(0U, source.active_id());
    return (1);
}
