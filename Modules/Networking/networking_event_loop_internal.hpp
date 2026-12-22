#ifndef NETWORKING_EVENT_LOOP_INTERNAL_HPP
# define NETWORKING_EVENT_LOOP_INTERNAL_HPP

#ifndef LIBFT_INTERNAL_HEADERS
# error "This is a libft internal header. Define LIBFT_INTERNAL_HEADERS only when building libft internals."
#endif

#include "networking.hpp"
#include <atomic>

#ifdef _WIN32
constexpr int32_t NW_WINDOWS_STACK_INTERESTS_PER_DIRECTION = 96;

int32_t nw_poll_unique_interests(int32_t *read_descriptors, int32_t read_count,
    int32_t *write_descriptors, int32_t write_count, int32_t timeout_milliseconds);
#endif

int32_t event_loop_wait_for_socket(event_loop *loop, int32_t socket_descriptor,
    ft_bool wait_for_write, int32_t timeout_milliseconds) noexcept;
int32_t event_loop_wait_for_socket_interruptible(event_loop *loop, int32_t socket_descriptor,
    ft_bool wait_for_write, int32_t timeout_milliseconds,
    const std::atomic<uint32_t> &epoch, uint32_t expected_epoch) noexcept;

#endif
