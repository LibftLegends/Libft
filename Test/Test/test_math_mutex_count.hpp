#pragma once
#include "../../Modules/PThread/recursive_mutex.hpp"

namespace
{
struct math_mutex_count
{
    static inline thread_local math_mutex_count *current{};
    math_mutex_count *prior = current;
    decltype(pt_recursive_mutex_transition_for_test) previous = pt_recursive_mutex_transition_for_test;
    const pt_recursive_mutex *target;
    uint32_t acquired = 0;
    uint32_t released = 0;

    explicit math_mutex_count(const pt_recursive_mutex *mutex) : target(mutex)
    {
        current = this;
        pt_recursive_mutex_transition_for_test = [](const pt_recursive_mutex *source, bool locked)
        {
            if (source != current->target)
                return ;
            if (locked)
                ++current->acquired;
            else
                ++current->released;
        };
    }

    ~math_mutex_count()
    {
        pt_recursive_mutex_transition_for_test = previous;
        current = prior;
    }
};
}
