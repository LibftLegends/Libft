#include "event.hpp"
#include "../../Core/Errno/errno_internal.hpp"

ft_event_queue::ft_event_queue() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _dispatching(FT_FALSE),
      _head(0U), _count(0U), _listener_count(0U), _events{}, _listeners{}
{
    return ;
}

ft_event_queue::~ft_event_queue() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_event_queue::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_event_queue::initialize",
            "already initialised");
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_event_queue::destroy() noexcept
{
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    while (this->_listener_count != 0U)
    {
        --this->_listener_count;
        this->_listeners[this->_listener_count] = {};
    }
    this->_head = 0U;
    this->_count = 0U;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_event_queue::move(ft_event_queue &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_event_queue::move",
            "uninitialised source");
    if (other._dispatching)
        return (FT_ERR_INVALID_STATE);
    if (this == &other)
        return (FT_ERR_SUCCESS);
    const int32_t status = this->destroy();

    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_initialised_state = other._initialised_state;
    while (this->_count < other._count)
    {
        this->_events[this->_count] =
            other._events[(other._head + this->_count) % FT_EVENT_CAPACITY];
        ++this->_count;
    }
    while (this->_listener_count < other._listener_count)
    {
        this->_listeners[this->_listener_count] = other._listeners[this->_listener_count];
        ++this->_listener_count;
    }
    return (other.destroy());
}

uint32_t ft_event_queue::find(uint64_t type, ft_event_handler handler,
    void *context) const noexcept
{
    uint32_t index = 0U;

    while (index < this->_listener_count)
    {
        const listener &entry = this->_listeners[index];

        if (entry.type == type && entry.handler == handler && entry.context == context)
            break ;
        ++index;
    }
    return (index);
}

int32_t ft_event_queue::subscribe(uint64_t type, ft_event_handler handler,
    void *context) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_event_queue::subscribe");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    if (!type || !handler)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->find(type, handler, context) != this->_listener_count)
        return (FT_ERR_ALREADY_EXISTS);
    if (this->_listener_count == FT_EVENT_LISTENERS)
        return (FT_ERR_FULL);
    this->_listeners[this->_listener_count] = {type, handler, context};
    ++this->_listener_count;
    return (FT_ERR_SUCCESS);
}

int32_t ft_event_queue::unsubscribe(uint64_t type, ft_event_handler handler,
    void *context) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_event_queue::unsubscribe");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    if (!type || !handler)
        return (FT_ERR_INVALID_ARGUMENT);
    uint32_t index = this->find(type, handler, context);

    if (index == this->_listener_count)
        return (FT_ERR_NOT_FOUND);
    --this->_listener_count;
    while (index < this->_listener_count)
    {
        this->_listeners[index] = this->_listeners[index + 1U];
        ++index;
    }
    this->_listeners[index] = {};
    return (FT_ERR_SUCCESS);
}

int32_t ft_event_queue::post(const ft_event &event) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_event_queue::post");
    if (!event.type)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->_count == FT_EVENT_CAPACITY)
        return (FT_ERR_FULL);
    this->_events[(this->_head + this->_count) % FT_EVENT_CAPACITY] = event;
    ++this->_count;
    return (FT_ERR_SUCCESS);
}

uint32_t ft_event_queue::pending() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_event_queue::pending");
    return (this->_count);
}

int32_t ft_event_queue::dispatch() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_event_queue::dispatch");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    uint32_t remaining = this->_count;
    int32_t status = FT_ERR_SUCCESS;

    this->_dispatching = FT_TRUE;
    while (remaining && status == FT_ERR_SUCCESS)
    {
        // A callback can immediately reuse the slot, even in a full queue.
        const ft_event event = this->_events[this->_head];
        uint32_t index = 0U;

        this->_head = (this->_head + 1U) % FT_EVENT_CAPACITY;
        --this->_count;
        --remaining;
        while (index < this->_listener_count)
        {
            const listener &entry = this->_listeners[index];

            if (entry.type == event.type)
            {
                const int32_t result = entry.handler(entry.context, event);

                if (status == FT_ERR_SUCCESS)
                    status = result;
            }
            ++index;
        }
    }
    this->_dispatching = FT_FALSE;
    return (status);
}
