#pragma once
#include "../../Modules/Threading/cancellation.hpp"

struct cancellation_probe
{
    template <typename Owner>
    static uint8_t state(const Owner &owner) { return (owner._initialised_state); }
    static pt_recursive_mutex *mutex(const ft_cancellation_state &owner) { return (owner._mutex); }
    static ft_cancellation_state *owned(const ft_cancellation_source &owner) { return (owner._state); }
};
