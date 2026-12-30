// Compare the ring and subscriber array against a deque and ordered list.
#include "../../Modules/Engine/Event/event.hpp"
#include <algorithm>
#include <cstdio>
#include <deque>
#include <random>
#include <vector>

struct subscription
{
    uint64_t type;
    uint64_t id;
};
struct model
{
    ft_event_queue *queue;
    std::deque<ft_event> waiting;
    std::vector<subscription> handlers;
    std::vector<uint64_t> trace;
};
struct token
{
    model *state;
    uint64_t id;
};

static int32_t receive(model &state, uint64_t id, ft_event event)
{
    state.trace.push_back(event.type);
    state.trace.push_back(id);
    state.trace.push_back(event.source);
    state.trace.push_back(event.value);
    // A follow-up post takes precedence over the injected handler error.
    if ((event.value + id) % 13U == 0U)
    {
        const ft_event next = {event.type % 6U + 1U, id, event.value + 1U};

        if (state.queue)
            return (state.queue->post(next));
        if (state.waiting.size() == FT_EVENT_CAPACITY)
            return (FT_ERR_FULL);
        state.waiting.push_back(next);
        return (FT_ERR_SUCCESS);
    }
    if ((event.value + id) % 23U == 0U)
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
}

static int32_t collect(void *context, const ft_event &event) noexcept
{
    token &current = *static_cast<token *>(context);

    return (receive(*current.state, current.id, event));
}

static int32_t dispatch(model &state)
{
    ft_size_t remaining = state.waiting.size();

    while (remaining)
    {
        const ft_event current = state.waiting.front();
        state.waiting.pop_front();
        ft_size_t index = 0U;
        int32_t result = FT_ERR_SUCCESS;

        while (index < state.handlers.size())
        {
            const subscription entry = state.handlers[index++];

            if (entry.type != current.type)
                continue;
            const int32_t status = receive(state, entry.id, current);

            if (result == FT_ERR_SUCCESS)
                result = status;
        }
        if (result != FT_ERR_SUCCESS)
            return (result);
        --remaining;
    }
    return (FT_ERR_SUCCESS);
}

int main()
{
    ft_event_queue first;
    ft_event_queue second;
    model expected = {};
    model actual = {};
    token contexts[12] = {};
    std::mt19937_64 generator(20261230U);

    actual.queue = &first;
    if (first.initialize() != FT_ERR_SUCCESS)
        return (1);
    uint32_t step = 0U;
    while (step < 1000000U)
    {
        const uint64_t kind = generator() % 100U;
        const uint64_t type = 1U + generator() % 6U;
        const uint64_t id = generator() % 12U;
        contexts[id] = {&actual, id};
        int32_t target = FT_ERR_SUCCESS;
        int32_t result = FT_ERR_SUCCESS;

        if (kind < 68U)
        {
            const ft_event event = {type, generator(), generator()};
            result = actual.queue->post(event);
            if (expected.waiting.size() < FT_EVENT_CAPACITY)
                expected.waiting.push_back(event);
            else
                target = FT_ERR_FULL;
        }
        else if (kind < 81U)
        {
            target = dispatch(expected);
            result = actual.queue->dispatch();
        }
        else if (kind < 99U)
        {
            auto found = std::find_if(expected.handlers.begin(), expected.handlers.end(),
                [type, id](subscription sub) { return (sub.type == type && sub.id == id); });

            if (kind < 90U)
            {
                result = actual.queue->subscribe(type, collect, &contexts[id]);
                if (found != expected.handlers.end())
                    target = FT_ERR_ALREADY_EXISTS;
                else if (expected.handlers.size() == FT_EVENT_LISTENERS)
                    target = FT_ERR_FULL;
                else
                    expected.handlers.push_back({type, id});
            }
            else
            {
                result = actual.queue->unsubscribe(type, collect, &contexts[id]);
                if (found == expected.handlers.end())
                    target = FT_ERR_NOT_FOUND;
                else
                    expected.handlers.erase(found);
            }
        }
        else
        {
            ft_event_queue *next = &first;
            if (actual.queue == &first)
                next = &second;
            result = next->move(*actual.queue);
            actual.queue = next;
        }
        if (result != target || actual.trace != expected.trace
            || actual.queue->pending() != expected.waiting.size())
        {
            std::printf("Mismatch at operation %u\n", step);
            return (1);
        }
        actual.trace.clear();
        expected.trace.clear();
        ++step;
    }
    std::puts("1000000 model operations matched");
    return (0);
}
