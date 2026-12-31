#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Event/event.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"

static int32_t receive_event(void *context, const ft_event &) noexcept
{
    ++*static_cast<uint32_t *>(context);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_engine_event_move_listening_to_fresh)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(0U, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(1U, received);
    return (1);
}

FT_TEST(test_engine_event_move_listening_to_destroyed)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(0U, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(1U, received);
    return (1);
}

FT_TEST(test_engine_event_move_listening_to_empty)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(0U, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(1U, received);
    return (1);
}

FT_TEST(test_engine_event_move_listening_to_listening)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(0U, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(1U, received);
    return (1);
}

FT_TEST(test_engine_event_move_listening_to_queued)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(0U, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(1U, received);
    return (1);
}

FT_TEST(test_engine_event_move_listening_to_full)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.subscribe(1U, receive_event, &received));
    while (destination.pending() < FT_EVENT_CAPACITY)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(0U, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(1U, received);
    return (1);
}

FT_TEST(test_engine_event_move_queued_to_fresh)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(1U, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(2U, received);
    return (1);
}

FT_TEST(test_engine_event_move_queued_to_destroyed)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(1U, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(2U, received);
    return (1);
}

FT_TEST(test_engine_event_move_queued_to_empty)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(1U, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(2U, received);
    return (1);
}

FT_TEST(test_engine_event_move_queued_to_listening)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(1U, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(2U, received);
    return (1);
}

FT_TEST(test_engine_event_move_queued_to_queued)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(1U, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(2U, received);
    return (1);
}

FT_TEST(test_engine_event_move_queued_to_full)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.subscribe(1U, receive_event, &received));
    while (destination.pending() < FT_EVENT_CAPACITY)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(1U, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(2U, received);
    return (1);
}

FT_TEST(test_engine_event_move_full_to_fresh)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    while (source.pending() < FT_EVENT_CAPACITY)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(FT_EVENT_CAPACITY, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_EVENT_CAPACITY + 1U, received);
    return (1);
}

FT_TEST(test_engine_event_move_full_to_destroyed)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    while (source.pending() < FT_EVENT_CAPACITY)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(FT_EVENT_CAPACITY, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_EVENT_CAPACITY + 1U, received);
    return (1);
}

FT_TEST(test_engine_event_move_full_to_empty)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    while (source.pending() < FT_EVENT_CAPACITY)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(FT_EVENT_CAPACITY, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_EVENT_CAPACITY + 1U, received);
    return (1);
}

FT_TEST(test_engine_event_move_full_to_listening)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    while (source.pending() < FT_EVENT_CAPACITY)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(FT_EVENT_CAPACITY, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_EVENT_CAPACITY + 1U, received);
    return (1);
}

FT_TEST(test_engine_event_move_full_to_queued)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    while (source.pending() < FT_EVENT_CAPACITY)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(FT_EVENT_CAPACITY, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_EVENT_CAPACITY + 1U, received);
    return (1);
}

FT_TEST(test_engine_event_move_full_to_full)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, receive_event, &received));
    while (source.pending() < FT_EVENT_CAPACITY)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.subscribe(1U, receive_event, &received));
    while (destination.pending() < FT_EVENT_CAPACITY)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._listener_count);
    FT_ASSERT_EQ(0U, source._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.dispatch());
    FT_ASSERT_EQ(0U, received);
    FT_ASSERT_EQ(FT_EVENT_CAPACITY, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(FT_EVENT_CAPACITY + 1U, received);
    return (1);
}
