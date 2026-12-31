#include "test_engine_scene_helpers.hpp"
#include "test_lifecycle_guard_fixture.hpp"

enum scene_state
{
    SCENE_FRESH,
    SCENE_DESTROYED,
    SCENE_INVALID,
    SCENE_EMPTY,
    SCENE_PENDING,
    SCENE_ACTIVE,
    SCENE_TRANSITION
};

static int32_t prepare_scene(ft_scene_manager &manager, scene_probe &probe,
    scene_state state)
{
    if (state == SCENE_FRESH)
        return (1);
    if (state == SCENE_INVALID)
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, manager.initialize({}, nullptr));
        return (1);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize(SCENE_CALLBACKS, &probe));
    if (state == SCENE_DESTROYED)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.destroy());
    if (state == SCENE_ACTIVE || state == SCENE_TRANSITION)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(1U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.commit());
    }
    if (state == SCENE_PENDING || state == SCENE_TRANSITION)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.request(2U));
    return (1);
}

static int32_t check_scene_transfer(scene_state from, scene_state to)
{
    scene_probe incoming = {};
    scene_probe previous = {};
    ft_scene_manager source;
    ft_scene_manager destination;

    FT_ASSERT_EQ(1, prepare_scene(source, incoming, from));
    FT_ASSERT_EQ(1, prepare_scene(destination, previous, to));
    if (from == SCENE_FRESH)
    {
        FT_ASSERT_EQ(1, test_guard_abort([&]()
        {
            (void)destination.move(source);
            return ;
        }));
        FT_ASSERT_EQ(0U, previous.released);
        return (1);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._active == nullptr);
    FT_ASSERT_EQ(0U, incoming.released);
    if (to == SCENE_ACTIVE || to == SCENE_TRANSITION)
    {
        FT_ASSERT_EQ(1U, previous.released);
        FT_ASSERT_EQ(1U, previous.releases[0]);
    }
    else
        FT_ASSERT_EQ(0U, previous.released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(SCENE_CALLBACKS, &previous));
    FT_ASSERT_EQ(0U, source.active_id());
    FT_ASSERT_EQ(0U, source.pending_id());
    if (from == SCENE_DESTROYED || from == SCENE_INVALID)
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(SCENE_CALLBACKS, &incoming));
    }
    uint64_t active = 0U;
    uint64_t pending = 0U;
    ft_size_t releases = 0U;

    if (from == SCENE_ACTIVE || from == SCENE_TRANSITION)
    {
        active = 1U;
        ++releases;
    }
    if (from == SCENE_PENDING || from == SCENE_TRANSITION)
    {
        pending = 2U;
        ++releases;
    }
    FT_ASSERT_EQ(active, destination.active_id());
    FT_ASSERT_EQ(pending, destination.pending_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.commit());
    if (pending)
        active = pending;
    FT_ASSERT_EQ(active, destination.active_id());
    FT_ASSERT_EQ(0U, destination.pending_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(releases, incoming.released);
    if (releases != 0U)
        FT_ASSERT_EQ(active, incoming.releases[releases - 1U]);
    FT_ASSERT(incoming.active == nullptr);
    FT_ASSERT(previous.active == nullptr);
    return (1);
}

FT_TEST(test_engine_scene_move_fresh_to_fresh)
{
    return (check_scene_transfer(SCENE_FRESH, SCENE_FRESH));
}

FT_TEST(test_engine_scene_move_fresh_to_destroyed)
{
    return (check_scene_transfer(SCENE_FRESH, SCENE_DESTROYED));
}

FT_TEST(test_engine_scene_move_fresh_to_invalid)
{
    return (check_scene_transfer(SCENE_FRESH, SCENE_INVALID));
}

FT_TEST(test_engine_scene_move_fresh_to_empty)
{
    return (check_scene_transfer(SCENE_FRESH, SCENE_EMPTY));
}

FT_TEST(test_engine_scene_move_fresh_to_pending)
{
    return (check_scene_transfer(SCENE_FRESH, SCENE_PENDING));
}

FT_TEST(test_engine_scene_move_fresh_to_active)
{
    return (check_scene_transfer(SCENE_FRESH, SCENE_ACTIVE));
}

FT_TEST(test_engine_scene_move_fresh_to_transition)
{
    return (check_scene_transfer(SCENE_FRESH, SCENE_TRANSITION));
}

FT_TEST(test_engine_scene_move_destroyed_to_fresh)
{
    return (check_scene_transfer(SCENE_DESTROYED, SCENE_FRESH));
}

FT_TEST(test_engine_scene_move_destroyed_to_destroyed)
{
    return (check_scene_transfer(SCENE_DESTROYED, SCENE_DESTROYED));
}

FT_TEST(test_engine_scene_move_destroyed_to_invalid)
{
    return (check_scene_transfer(SCENE_DESTROYED, SCENE_INVALID));
}

FT_TEST(test_engine_scene_move_destroyed_to_empty)
{
    return (check_scene_transfer(SCENE_DESTROYED, SCENE_EMPTY));
}

FT_TEST(test_engine_scene_move_destroyed_to_pending)
{
    return (check_scene_transfer(SCENE_DESTROYED, SCENE_PENDING));
}

FT_TEST(test_engine_scene_move_destroyed_to_active)
{
    return (check_scene_transfer(SCENE_DESTROYED, SCENE_ACTIVE));
}

FT_TEST(test_engine_scene_move_destroyed_to_transition)
{
    return (check_scene_transfer(SCENE_DESTROYED, SCENE_TRANSITION));
}

FT_TEST(test_engine_scene_move_invalid_to_fresh)
{
    return (check_scene_transfer(SCENE_INVALID, SCENE_FRESH));
}

FT_TEST(test_engine_scene_move_invalid_to_destroyed)
{
    return (check_scene_transfer(SCENE_INVALID, SCENE_DESTROYED));
}

FT_TEST(test_engine_scene_move_invalid_to_invalid)
{
    return (check_scene_transfer(SCENE_INVALID, SCENE_INVALID));
}

FT_TEST(test_engine_scene_move_invalid_to_empty)
{
    return (check_scene_transfer(SCENE_INVALID, SCENE_EMPTY));
}

FT_TEST(test_engine_scene_move_invalid_to_pending)
{
    return (check_scene_transfer(SCENE_INVALID, SCENE_PENDING));
}

FT_TEST(test_engine_scene_move_invalid_to_active)
{
    return (check_scene_transfer(SCENE_INVALID, SCENE_ACTIVE));
}

FT_TEST(test_engine_scene_move_invalid_to_transition)
{
    return (check_scene_transfer(SCENE_INVALID, SCENE_TRANSITION));
}

FT_TEST(test_engine_scene_move_empty_to_fresh)
{
    return (check_scene_transfer(SCENE_EMPTY, SCENE_FRESH));
}

FT_TEST(test_engine_scene_move_empty_to_destroyed)
{
    return (check_scene_transfer(SCENE_EMPTY, SCENE_DESTROYED));
}

FT_TEST(test_engine_scene_move_empty_to_invalid)
{
    return (check_scene_transfer(SCENE_EMPTY, SCENE_INVALID));
}

FT_TEST(test_engine_scene_move_empty_to_empty)
{
    return (check_scene_transfer(SCENE_EMPTY, SCENE_EMPTY));
}

FT_TEST(test_engine_scene_move_empty_to_pending)
{
    return (check_scene_transfer(SCENE_EMPTY, SCENE_PENDING));
}

FT_TEST(test_engine_scene_move_empty_to_active)
{
    return (check_scene_transfer(SCENE_EMPTY, SCENE_ACTIVE));
}

FT_TEST(test_engine_scene_move_empty_to_transition)
{
    return (check_scene_transfer(SCENE_EMPTY, SCENE_TRANSITION));
}

FT_TEST(test_engine_scene_move_pending_to_fresh)
{
    return (check_scene_transfer(SCENE_PENDING, SCENE_FRESH));
}

FT_TEST(test_engine_scene_move_pending_to_destroyed)
{
    return (check_scene_transfer(SCENE_PENDING, SCENE_DESTROYED));
}

FT_TEST(test_engine_scene_move_pending_to_invalid)
{
    return (check_scene_transfer(SCENE_PENDING, SCENE_INVALID));
}

FT_TEST(test_engine_scene_move_pending_to_empty)
{
    return (check_scene_transfer(SCENE_PENDING, SCENE_EMPTY));
}

FT_TEST(test_engine_scene_move_pending_to_pending)
{
    return (check_scene_transfer(SCENE_PENDING, SCENE_PENDING));
}

FT_TEST(test_engine_scene_move_pending_to_active)
{
    return (check_scene_transfer(SCENE_PENDING, SCENE_ACTIVE));
}

FT_TEST(test_engine_scene_move_pending_to_transition)
{
    return (check_scene_transfer(SCENE_PENDING, SCENE_TRANSITION));
}

FT_TEST(test_engine_scene_move_active_to_fresh)
{
    return (check_scene_transfer(SCENE_ACTIVE, SCENE_FRESH));
}

FT_TEST(test_engine_scene_move_active_to_destroyed)
{
    return (check_scene_transfer(SCENE_ACTIVE, SCENE_DESTROYED));
}

FT_TEST(test_engine_scene_move_active_to_invalid)
{
    return (check_scene_transfer(SCENE_ACTIVE, SCENE_INVALID));
}

FT_TEST(test_engine_scene_move_active_to_empty)
{
    return (check_scene_transfer(SCENE_ACTIVE, SCENE_EMPTY));
}

FT_TEST(test_engine_scene_move_active_to_pending)
{
    return (check_scene_transfer(SCENE_ACTIVE, SCENE_PENDING));
}

FT_TEST(test_engine_scene_move_active_to_active)
{
    return (check_scene_transfer(SCENE_ACTIVE, SCENE_ACTIVE));
}

FT_TEST(test_engine_scene_move_active_to_transition)
{
    return (check_scene_transfer(SCENE_ACTIVE, SCENE_TRANSITION));
}

FT_TEST(test_engine_scene_move_transition_to_fresh)
{
    return (check_scene_transfer(SCENE_TRANSITION, SCENE_FRESH));
}

FT_TEST(test_engine_scene_move_transition_to_destroyed)
{
    return (check_scene_transfer(SCENE_TRANSITION, SCENE_DESTROYED));
}

FT_TEST(test_engine_scene_move_transition_to_invalid)
{
    return (check_scene_transfer(SCENE_TRANSITION, SCENE_INVALID));
}

FT_TEST(test_engine_scene_move_transition_to_empty)
{
    return (check_scene_transfer(SCENE_TRANSITION, SCENE_EMPTY));
}

FT_TEST(test_engine_scene_move_transition_to_pending)
{
    return (check_scene_transfer(SCENE_TRANSITION, SCENE_PENDING));
}

FT_TEST(test_engine_scene_move_transition_to_active)
{
    return (check_scene_transfer(SCENE_TRANSITION, SCENE_ACTIVE));
}

FT_TEST(test_engine_scene_move_transition_to_transition)
{
    return (check_scene_transfer(SCENE_TRANSITION, SCENE_TRANSITION));
}
