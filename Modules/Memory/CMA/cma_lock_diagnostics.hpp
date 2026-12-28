#ifndef CMA_LOCK_DIAGNOSTICS_HPP
# define CMA_LOCK_DIAGNOSTICS_HPP

# include "../../Core/Basic/basic.hpp"

static const ft_size_t CMA_LOCK_DIAGNOSTIC_NAME_CAPACITY = 24U;

struct cma_lock_diagnostic
{
    uint64_t timestamp_nanoseconds;
    uint64_t wait_nanoseconds;
    uint64_t owner_hold_nanoseconds;
    uint32_t waiting_thread;
    uint32_t owner_thread;
    char waiting_name[CMA_LOCK_DIAGNOSTIC_NAME_CAPACITY];
    char owner_name[CMA_LOCK_DIAGNOSTIC_NAME_CAPACITY];
};

void cma_set_lock_diagnostics(ft_bool enabled) noexcept;
void cma_set_lock_diagnostic_thread_name(const char *name) noexcept;
ft_size_t cma_drain_lock_diagnostics(cma_lock_diagnostic *samples,
    ft_size_t capacity) noexcept;

#endif
