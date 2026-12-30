#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Event/event.hpp"

namespace
{
struct trace
{
    ft_event entries[FT_EVENT_CAPACITY * 2U];
    uint32_t count;
};

static int32_t collect(void *context, const ft_event &event) noexcept
{
    trace &log = *static_cast<trace *>(context);

    if (log.count == FT_EVENT_CAPACITY * 2U)
        return (FT_ERR_FULL);
    log.entries[log.count++] = event;
    return (FT_ERR_SUCCESS);
}

static int32_t no_context(void *context, const ft_event &) noexcept
{
    if (context != nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    return (FT_ERR_NOT_FOUND);
}

struct observer
{
    trace *log;
    uint64_t id;
    int32_t result;
};

static int32_t observe(void *context, const ft_event &event) noexcept
{
    observer &current = *static_cast<observer *>(context);
    const int32_t status = collect(current.log, {current.id, event.source, event.value});

    if (status != FT_ERR_SUCCESS)
        return (status);
    return (current.result);
}

static int32_t echo(void *context, const ft_event &event) noexcept
{
    ft_event_queue &queue = *static_cast<ft_event_queue *>(context);

    return (queue.post({event.type, event.source, event.value + FT_EVENT_CAPACITY}));
}

struct guard_state
{
    ft_event_queue *queue;
    ft_event_queue *other;
    uint32_t calls;
};

static int32_t reenter(void *context, const ft_event &) noexcept
{
    guard_state &state = *static_cast<guard_state *>(context);
    ft_event_queue &queue = *state.queue;

    ++state.calls;
    if (queue.dispatch() != FT_ERR_INVALID_STATE
        || queue.destroy() != FT_ERR_INVALID_STATE
        || queue.move(*state.other) != FT_ERR_INVALID_STATE
        || state.other->move(queue) != FT_ERR_INVALID_STATE
        || queue.move(queue) != FT_ERR_INVALID_STATE
        || queue.subscribe(2U, no_context, nullptr) != FT_ERR_INVALID_STATE
        || queue.unsubscribe(1U, reenter, context) != FT_ERR_INVALID_STATE
        || queue.pending() != 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    return (queue.post({2U, 0U, 0U}));
}
}

FT_TEST(test_engine_event_dispatch_validation_empty_and_unhandled)
{
    ft_event_queue queue;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, queue.post({0U, UINT64_MAX, UINT64_MAX}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, queue.subscribe(0U, no_context, nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, queue.subscribe(1U, nullptr, nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, queue.unsubscribe(0U, no_context, nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, queue.unsubscribe(1U, nullptr, nullptr));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, queue.unsubscribe(1U, no_context, nullptr));
    FT_ASSERT_EQ(0U, queue.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, 0U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(0U, queue.pending());
    return (1);
}

FT_TEST(test_engine_event_dispatch_copies_payload_and_resolves_current_listeners)
{
    ft_event_queue queue;
    trace log = {};
    ft_event event = {UINT64_MAX, UINT64_MAX, UINT64_MAX};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post(event));
    event = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(UINT64_MAX, collect, &log));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, 0U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(1U, log.count);
    FT_ASSERT_EQ(UINT64_MAX, log.entries[0].type);
    FT_ASSERT_EQ(UINT64_MAX, log.entries[0].source);
    FT_ASSERT_EQ(UINT64_MAX, log.entries[0].value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({UINT64_MAX, 0U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.unsubscribe(UINT64_MAX, collect, &log));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(1U, log.count);
    return (1);
}

FT_TEST(test_engine_event_dispatch_listener_capacity_and_stable_removal)
{
    ft_event_queue queue;
    trace log = {};
    observer slots[FT_EVENT_LISTENERS] = {};
    uint32_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    while (index < FT_EVENT_LISTENERS)
    {
        slots[index] = {&log, index, FT_ERR_SUCCESS};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, observe, &slots[index]));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_FULL, queue.subscribe(1U, collect, &log));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, queue.subscribe(1U, observe, &slots[1]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.unsubscribe(1U, observe, &slots[1]));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, queue.unsubscribe(1U, observe, &slots[1]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, observe, &slots[1]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, 0U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(FT_EVENT_LISTENERS, log.count);
    FT_ASSERT_EQ(0U, log.entries[0].type);
    index = 1U;
    while (index + 1U < FT_EVENT_LISTENERS)
    {
        FT_ASSERT_EQ(index + 1U, log.entries[index].type);
        ++index;
    }
    FT_ASSERT_EQ(1U, log.entries[index].type);
    return (1);
}

FT_TEST(test_engine_event_dispatch_full_ring_reused_during_delivery)
{
    ft_event_queue queue;
    trace log = {};
    uint32_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, echo, &queue));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, collect, &log));
    while (index < FT_EVENT_CAPACITY)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, 77U, index}));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_FULL, queue.post({1U, 0U, 999U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(FT_EVENT_CAPACITY, queue.pending());
    FT_ASSERT_EQ(FT_EVENT_CAPACITY, log.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.unsubscribe(1U, echo, &queue));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(0U, queue.pending());
    FT_ASSERT_EQ(2U * FT_EVENT_CAPACITY, log.count);
    index = 0U;
    while (index < log.count)
    {
        FT_ASSERT_EQ(index, log.entries[index].value);
        FT_ASSERT_EQ(77U, log.entries[index].source);
        ++index;
    }
    return (1);
}

FT_TEST(test_engine_event_dispatch_error_finishes_fanout_and_resumes_fifo_after_move)
{
    ft_event_queue queue;
    ft_event_queue moved;
    trace log = {};
    uint32_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, no_context, nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, echo, &queue));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, collect, &log));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, 0U, 0U}));
    while (++index < FT_EVENT_CAPACITY)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, 0U, index}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, queue.dispatch());
    FT_ASSERT_EQ(1U, log.count);
    FT_ASSERT_EQ(FT_EVENT_CAPACITY, queue.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.unsubscribe(1U, echo, &queue));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.unsubscribe(1U, no_context, nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.move(queue));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.dispatch());
    FT_ASSERT_EQ(FT_EVENT_CAPACITY + 1U, log.count);
    index = 0U;
    while (index < log.count)
    {
        FT_ASSERT_EQ(index, log.entries[index].value);
        ++index;
    }
    return (1);
}

FT_TEST(test_engine_event_dispatch_first_error_wins_and_other_queue_is_independent)
{
    ft_event_queue queue;
    ft_event_queue other;
    trace log = {};
    observer first = {&log, 7U, FT_ERR_NO_MEMORY};
    observer second = {&log, 9U, FT_ERR_IO};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, observe, &first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, observe, &second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.post({1U, 2U, 3U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, 4U, 5U}));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, queue.dispatch());
    FT_ASSERT_EQ(0U, queue.pending());
    FT_ASSERT_EQ(1U, other.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.dispatch());
    FT_ASSERT_EQ(2U, log.count);
    FT_ASSERT_EQ(7U, log.entries[0].type);
    FT_ASSERT_EQ(9U, log.entries[1].type);
    return (1);
}

FT_TEST(test_engine_event_dispatch_callback_guards_and_recovery)
{
    ft_event_queue queue;
    ft_event_queue other;
    guard_state state = {&queue, &other, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.post({3U, 0U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, reenter, &state));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, 0U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(1U, other.pending());
    FT_ASSERT_EQ(1U, queue.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.unsubscribe(1U, reenter, &state));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(0U, queue.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.destroy());
    return (1);
}
