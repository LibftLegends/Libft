#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Multiplayer/Session/session.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"

enum session_state
{
    SESSION_FRESH,
    SESSION_FAILED,
    SESSION_DESTROYED,
    SESSION_EMPTY,
    SESSION_JOINED,
    SESSION_READY,
    SESSION_PLAYING
};

static int32_t prepare(ft_multiplayer_session &session, session_state state, ft_entity_handle &player)
{
    if (state == SESSION_FRESH)
        return (1);
    if (state == SESSION_FAILED)
    {
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, session.initialize(65U));
        return (1);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(2U));
    if (state == SESSION_DESTROYED)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    if (state >= SESSION_JOINED)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, session.join(12U, player));
    if (state >= SESSION_READY)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_ready(player, FT_TRUE));
    if (state == SESSION_PLAYING)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, session.start(1U));
    return (1);
}

static int32_t verify_session_move(session_state from, session_state to)
{
    ft_multiplayer_session source;
    ft_multiplayer_session destination;
    ft_entity_handle player = {};
    ft_entity_handle previous = {};
    uint64_t id = 0U;

    FT_ASSERT_EQ(1, prepare(source, from, player));
    FT_ASSERT_EQ(1, prepare(destination, to, previous));
    if (from == SESSION_FRESH)
    {
        FT_ASSERT_EQ(1, test_guard_abort([&]()
        {
            (void)destination.move(source);
            return ;
        }));
        if (to >= SESSION_JOINED)
            FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.identify(previous, id));
        return (1);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.identify(player, id));
    if (from < SESSION_EMPTY)
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U));
    }
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.identify(previous, id));
    if (from >= SESSION_JOINED)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.identify(player, id));
        FT_ASSERT_EQ(12U, id);
        FT_ASSERT_EQ(1U, destination.size());
    }
    else
        FT_ASSERT_EQ(0U, destination.size());
    FT_ASSERT_EQ(from == SESSION_PLAYING, destination.playing());
    if (from == SESSION_READY)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.start(1U));
    else
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, destination.start(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(2U));
    FT_ASSERT_EQ(0U, destination.size());
    FT_ASSERT_EQ(FT_FALSE, destination.playing());
    return (1);
}

FT_TEST(test_multiplayer_session_move_fresh_to_fresh)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FRESH, SESSION_FRESH));
    return (1);
}

FT_TEST(test_multiplayer_session_move_fresh_to_failed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FRESH, SESSION_FAILED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_fresh_to_destroyed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FRESH, SESSION_DESTROYED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_fresh_to_empty)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FRESH, SESSION_EMPTY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_fresh_to_joined)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FRESH, SESSION_JOINED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_fresh_to_ready)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FRESH, SESSION_READY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_fresh_to_playing)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FRESH, SESSION_PLAYING));
    return (1);
}

FT_TEST(test_multiplayer_session_move_failed_to_fresh)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FAILED, SESSION_FRESH));
    return (1);
}

FT_TEST(test_multiplayer_session_move_failed_to_failed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FAILED, SESSION_FAILED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_failed_to_destroyed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FAILED, SESSION_DESTROYED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_failed_to_empty)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FAILED, SESSION_EMPTY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_failed_to_joined)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FAILED, SESSION_JOINED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_failed_to_ready)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FAILED, SESSION_READY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_failed_to_playing)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_FAILED, SESSION_PLAYING));
    return (1);
}

FT_TEST(test_multiplayer_session_move_destroyed_to_fresh)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_DESTROYED, SESSION_FRESH));
    return (1);
}

FT_TEST(test_multiplayer_session_move_destroyed_to_failed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_DESTROYED, SESSION_FAILED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_destroyed_to_destroyed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_DESTROYED, SESSION_DESTROYED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_destroyed_to_empty)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_DESTROYED, SESSION_EMPTY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_destroyed_to_joined)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_DESTROYED, SESSION_JOINED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_destroyed_to_ready)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_DESTROYED, SESSION_READY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_destroyed_to_playing)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_DESTROYED, SESSION_PLAYING));
    return (1);
}

FT_TEST(test_multiplayer_session_move_empty_to_fresh)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_EMPTY, SESSION_FRESH));
    return (1);
}

FT_TEST(test_multiplayer_session_move_empty_to_failed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_EMPTY, SESSION_FAILED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_empty_to_destroyed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_EMPTY, SESSION_DESTROYED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_empty_to_empty)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_EMPTY, SESSION_EMPTY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_empty_to_joined)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_EMPTY, SESSION_JOINED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_empty_to_ready)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_EMPTY, SESSION_READY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_empty_to_playing)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_EMPTY, SESSION_PLAYING));
    return (1);
}

FT_TEST(test_multiplayer_session_move_joined_to_fresh)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_JOINED, SESSION_FRESH));
    return (1);
}

FT_TEST(test_multiplayer_session_move_joined_to_failed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_JOINED, SESSION_FAILED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_joined_to_destroyed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_JOINED, SESSION_DESTROYED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_joined_to_empty)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_JOINED, SESSION_EMPTY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_joined_to_joined)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_JOINED, SESSION_JOINED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_joined_to_ready)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_JOINED, SESSION_READY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_joined_to_playing)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_JOINED, SESSION_PLAYING));
    return (1);
}

FT_TEST(test_multiplayer_session_move_ready_to_fresh)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_READY, SESSION_FRESH));
    return (1);
}

FT_TEST(test_multiplayer_session_move_ready_to_failed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_READY, SESSION_FAILED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_ready_to_destroyed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_READY, SESSION_DESTROYED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_ready_to_empty)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_READY, SESSION_EMPTY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_ready_to_joined)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_READY, SESSION_JOINED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_ready_to_ready)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_READY, SESSION_READY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_ready_to_playing)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_READY, SESSION_PLAYING));
    return (1);
}

FT_TEST(test_multiplayer_session_move_playing_to_fresh)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_PLAYING, SESSION_FRESH));
    return (1);
}

FT_TEST(test_multiplayer_session_move_playing_to_failed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_PLAYING, SESSION_FAILED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_playing_to_destroyed)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_PLAYING, SESSION_DESTROYED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_playing_to_empty)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_PLAYING, SESSION_EMPTY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_playing_to_joined)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_PLAYING, SESSION_JOINED));
    return (1);
}

FT_TEST(test_multiplayer_session_move_playing_to_ready)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_PLAYING, SESSION_READY));
    return (1);
}

FT_TEST(test_multiplayer_session_move_playing_to_playing)
{
    FT_ASSERT_EQ(1, verify_session_move(SESSION_PLAYING, SESSION_PLAYING));
    return (1);
}
