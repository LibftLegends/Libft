#ifndef FT_ENGINE_EVENT_HPP
# define FT_ENGINE_EVENT_HPP

#include "../../Core/Errno/errno.hpp"

constexpr uint32_t FT_EVENT_CAPACITY = 128U;
constexpr uint32_t FT_EVENT_LISTENERS = 32U;

struct ft_event
{
    uint64_t type;
    uint64_t source;
    uint64_t value;
};

typedef int32_t (*ft_event_handler)(void *context, const ft_event &event) noexcept;

// Single-threaded. Events are copied. Subscriber contexts are borrowed.
class ft_event_queue
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        struct listener
        {
            uint64_t type;
            ft_event_handler handler;
            void *context;
        };

        uint8_t _initialised_state;
        ft_bool _dispatching;
        uint32_t _head;
        uint32_t _count;
        uint32_t _listener_count;
        ft_event _events[FT_EVENT_CAPACITY];
        listener _listeners[FT_EVENT_LISTENERS];

        uint32_t find(uint64_t type, ft_event_handler handler, void *context) const noexcept;

    public:
        ft_event_queue() noexcept;
        ~ft_event_queue() noexcept;
        ft_event_queue(const ft_event_queue &other) = delete;
        ft_event_queue(ft_event_queue &&other) = delete;
        ft_event_queue &operator=(const ft_event_queue &other) = delete;
        ft_event_queue &operator=(ft_event_queue &&other) = delete;

        int32_t initialize() noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_event_queue &other) noexcept;
        int32_t subscribe(uint64_t type, ft_event_handler handler, void *context) noexcept;
        int32_t unsubscribe(uint64_t type, ft_event_handler handler, void *context) noexcept;
        int32_t post(const ft_event &event) noexcept;
        uint32_t pending() const noexcept;
        // Deliver the entry batch. Finish the current event on error, then stop.
        int32_t dispatch() noexcept;
};

#endif
