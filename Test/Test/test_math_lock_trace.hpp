#pragma once
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cstring>

namespace
{
// a/b are attempts, A/B are acquisitions, 1/2 are releases.
struct math_lock_trace
{
    static inline thread_local math_lock_trace *active{};
    math_lock_trace *parent = active;
    decltype(pt_recursive_mutex_attempt_for_test) prior_attempt = pt_recursive_mutex_attempt_for_test;
    decltype(pt_recursive_mutex_transition_for_test) prior_event = pt_recursive_mutex_transition_for_test;
    const pt_recursive_mutex *first;
    const pt_recursive_mutex *second;
    const pt_recursive_mutex *target;
    uint32_t occurrence;
    int32_t error;
    char events[64]{};
    uint32_t used = 0;
    bool stopped = false;

    void record(char event)
    {
        if (used < sizeof(events) - 1)
            events[used++] = event;
    }

    math_lock_trace(const pt_recursive_mutex *one, const pt_recursive_mutex *two,
        const pt_recursive_mutex *selected, int32_t failure = FT_ERR_INTERNAL,
        uint32_t ordinal = 1) : first(one), second(two), target(selected),
        occurrence(ordinal), error(failure)
    {
        if (target == ft_nullptr)
            occurrence = 0;
        active = this;
        pt_recursive_mutex_attempt_for_test = [](const pt_recursive_mutex *mutex) -> int32_t
        {
            auto &trace = *active;
            if (mutex == trace.first)
                trace.record('a');
            else if (mutex == trace.second)
                trace.record('b');
            if (mutex == trace.target && trace.occurrence && --trace.occurrence == 0)
                return (trace.error);
            return (FT_ERR_SUCCESS);
        };
        pt_recursive_mutex_transition_for_test = [](const pt_recursive_mutex *mutex, bool locked)
        {
            auto &trace = *active;
            if (mutex == trace.first && locked)
                trace.record('A');
            else if (mutex == trace.first)
                trace.record('1');
            else if (mutex == trace.second && locked)
                trace.record('B');
            else if (mutex == trace.second)
                trace.record('2');
        };
    }

    void stop()
    {
        if (stopped)
            return ;
        pt_recursive_mutex_attempt_for_test = prior_attempt;
        pt_recursive_mutex_transition_for_test = prior_event;
        active = parent;
        stopped = true;
    }

    bool matches(const char *expected)
    {
        stop();
        return (occurrence == 0 && !std::strcmp(events, expected));
    }

    ~math_lock_trace()
    {
        stop();
    }
};
}
