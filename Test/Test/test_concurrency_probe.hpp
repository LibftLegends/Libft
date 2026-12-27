#pragma once
#include "../../Modules/Threading/concurrency.hpp"

struct concurrency_probe
{
    template <typename Owner>
    static uint8_t state(const Owner &owner) { return (owner._initialised_state); }
    static uint32_t count(const ft_countdown_latch &owner) { return (owner._count); }
    static ft_bool called(const ft_once &owner) { return (owner._called); }
    static uint32_t generation(const ft_barrier &owner) { return (owner._generation); }
    static uint32_t participants(const ft_barrier &owner) { return (owner._participant_count); }
    static uint32_t waiting(const ft_barrier &owner)
    {
        std::lock_guard<std::mutex> guard(owner._mutex);
        return (owner._waiting_count);
    }
    static ft_bool retained(const ft_thread_safe_queue<int32_t> &owner)
    {
        return (owner._queue && owner._queue->size() == 1U && owner._queue->front() == 73);
    }
};
