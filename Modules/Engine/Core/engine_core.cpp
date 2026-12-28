#include "engine.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/Errno/errno_internal.hpp"

ft_engine::ft_engine() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _callbacks{},
      _context(ft_nullptr), _completed_steps(0U), _failure(FT_ERR_SUCCESS),
      _stopped(FT_FALSE), _stepping(FT_FALSE)
{
    return ;
}

ft_engine::~ft_engine() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_engine::initialize(const ft_engine_callbacks &callbacks, void *context) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_engine::initialize",
            "already initialised");
    if (callbacks.update == ft_nullptr)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_INVALID_ARGUMENT);
    }
    this->_callbacks = callbacks;
    this->_context = context;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_engine::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    if (this->_stepping == FT_TRUE)
        return (FT_ERR_INVALID_STATE);
    this->_callbacks = {};
    this->_context = ft_nullptr;
    this->_completed_steps = 0U;
    this->_failure = FT_ERR_SUCCESS;
    this->_stopped = FT_FALSE;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_engine::move(ft_engine &other) noexcept
{
    int32_t status;

    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_engine::move",
            "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (this->_stepping == FT_TRUE || other._stepping == FT_TRUE)
        return (FT_ERR_INVALID_STATE);
    status = this->destroy();
    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_initialised_state = other._initialised_state;
    this->_callbacks = other._callbacks;
    this->_context = other._context;
    this->_completed_steps = other._completed_steps;
    this->_failure = other._failure;
    this->_stopped = other._stopped;
    return (other.destroy());
}

int32_t ft_engine::advance() noexcept
{
    const uint64_t tick = this->_completed_steps;
    int32_t status;

    if (tick == UINT64_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    if (this->_callbacks.poll != ft_nullptr)
    {
        status = this->_callbacks.poll(*this, this->_context, tick);
        if (status != FT_ERR_SUCCESS || this->_stopped == FT_TRUE)
            return (status);
    }
    status = this->_callbacks.update(*this, this->_context, tick);
    if (status != FT_ERR_SUCCESS)
        return (status);
    // Presentation observes the committed update, even on the final tick.
    this->_completed_steps++;
    if (this->_callbacks.present != ft_nullptr)
        return (this->_callbacks.present(*this, this->_context, tick));
    return (FT_ERR_SUCCESS);
}

int32_t ft_engine::step() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_engine::step");
    if (this->_stepping == FT_TRUE)
        return (FT_ERR_INVALID_STATE);
    if (this->_stopped == FT_TRUE)
        return (this->_failure);
    this->_stepping = FT_TRUE;
    this->_failure = this->advance();
    this->_stepping = FT_FALSE;
    if (this->_failure != FT_ERR_SUCCESS)
        this->_stopped = FT_TRUE;
    return (this->_failure);
}

int32_t ft_engine::run(uint64_t maximum_steps) noexcept
{
    int32_t status;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_engine::run");
    if (this->_stepping == FT_TRUE)
        return (FT_ERR_INVALID_STATE);
    while (maximum_steps != 0U && this->_stopped == FT_FALSE)
    {
        status = this->step();
        if (status != FT_ERR_SUCCESS)
            return (status);
        maximum_steps--;
    }
    return (this->_failure);
}

int32_t ft_engine::run() noexcept
{
    return (this->run(UINT64_MAX));
}

int32_t ft_engine::request_stop() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_engine::request_stop");
    this->_stopped = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

ft_bool ft_engine::is_stopped() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_engine::is_stopped");
    return (this->_stopped);
}

uint64_t ft_engine::completed_steps() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_engine::completed_steps");
    return (this->_completed_steps);
}
