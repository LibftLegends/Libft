#include "simulation.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/Errno/errno_internal.hpp"

ft_simulation::ft_simulation() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _state{}, _callbacks{},
      _context(ft_nullptr), _failure(FT_ERR_SUCCESS), _dispatching(FT_FALSE)
{
    return ;
}

ft_simulation::~ft_simulation() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_simulation::initialize(const ft_simulation_config &config,
    const ft_simulation_callbacks &callbacks, void *context) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_simulation::initialize",
            "already initialised");
    if (config.tick_rate == 0U || config.tick_rate > FT_SIMULATION_SECOND
        || callbacks.update == ft_nullptr)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_INVALID_ARGUMENT);
    }
    this->_state.version = FT_SIMULATION_VERSION;
    this->_state.next.config = config;
    this->_callbacks = callbacks;
    this->_context = context;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_simulation::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    if (this->_dispatching == FT_TRUE)
        return (FT_ERR_INVALID_STATE);
    this->_state = {};
    this->_callbacks = {};
    this->_context = ft_nullptr;
    this->_failure = FT_ERR_SUCCESS;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_simulation::move(ft_simulation &other) noexcept
{
    int32_t status;

    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_simulation::move",
            "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (this->_dispatching == FT_TRUE || other._dispatching == FT_TRUE)
        return (FT_ERR_INVALID_STATE);
    status = this->destroy();
    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_state = other._state;
    this->_callbacks = other._callbacks;
    this->_context = other._context;
    this->_failure = other._failure;
    this->_initialised_state = other._initialised_state;
    return (other.destroy());
}

int32_t ft_simulation::ready() const noexcept
{
    if (this->_dispatching == FT_TRUE)
        return (FT_ERR_INVALID_STATE);
    return (this->_failure);
}

ft_bool ft_simulation::compatible(const ft_simulation_config &config) const noexcept
{
    const ft_simulation_config &current = this->_state.next.config;

    if (config.seed != current.seed || config.tick_rate != current.tick_rate
        || config.content_version != current.content_version)
        return (FT_FALSE);
    return (FT_TRUE);
}

int32_t ft_simulation::submit(const ft_simulation_actions &actions) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_simulation::submit");
    const int32_t status = this->ready();

    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_state.next.actions.held = actions.held;
    this->_state.next.actions.pressed |= actions.pressed;
    this->_state.next.actions.released |= actions.released;
    return (FT_ERR_SUCCESS);
}

int32_t ft_simulation::set_paused(ft_bool paused) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_simulation::set_paused");
    const int32_t status = this->ready();

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (paused != FT_FALSE && paused != FT_TRUE)
        return (FT_ERR_INVALID_ARGUMENT);
    this->_state.paused = paused;
    return (FT_ERR_SUCCESS);
}

int32_t ft_simulation::advance(uint64_t elapsed_nanoseconds,
    uint64_t maximum_ticks) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_simulation::advance");
    int32_t status = this->ready();

    if (status != FT_ERR_SUCCESS || this->_state.paused == FT_TRUE)
        return (status);
    // Split whole seconds before multiplying. The rate is at most one tick per ns.
    const uint64_t rate = this->_state.next.config.tick_rate;
    const uint64_t scaled = (elapsed_nanoseconds % FT_SIMULATION_SECOND) * rate
        + this->_state.fraction;
    const uint64_t due = (elapsed_nanoseconds / FT_SIMULATION_SECOND) * rate
        + scaled / FT_SIMULATION_SECOND;

    if (due > UINT64_MAX - this->_state.next.index - this->_state.pending_ticks)
        return (FT_ERR_OUT_OF_RANGE);
    this->_state.pending_ticks += due;
    this->_state.fraction = scaled % FT_SIMULATION_SECOND;
    while (this->_state.pending_ticks != 0U && maximum_ticks != 0U)
    {
        status = this->execute(ft_nullptr, ft_nullptr);
        if (status != FT_ERR_SUCCESS)
            return (status);
        maximum_ticks--;
    }
    return (FT_ERR_SUCCESS);
}

int32_t ft_simulation::dispatch(const ft_simulation_tick &tick) noexcept
{
    int32_t status = FT_ERR_SUCCESS;

    if (this->_callbacks.input != ft_nullptr)
        status = this->_callbacks.input(this->_context, tick);
    if (status == FT_ERR_SUCCESS)
        status = this->_callbacks.update(this->_context, tick);
    if (status == FT_ERR_SUCCESS && this->_callbacks.physics != ft_nullptr)
        status = this->_callbacks.physics(this->_context, tick);
    if (status == FT_ERR_SUCCESS && this->_callbacks.events != ft_nullptr)
        status = this->_callbacks.events(this->_context, tick);
    if (status == FT_ERR_SUCCESS && this->_callbacks.commit != ft_nullptr)
        status = this->_callbacks.commit(this->_context, tick);
    return (status);
}

int32_t ft_simulation::execute(const ft_simulation_record *playback,
    ft_simulation_difference *difference) noexcept
{
    ft_simulation_record entry = {};

    if (this->_state.next.index == UINT64_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    entry.version = FT_SIMULATION_VERSION;
    entry.tick = this->_state.next;
    if (playback != ft_nullptr)
        entry.tick.actions = playback->tick.actions;
    this->_dispatching = FT_TRUE;
    this->_failure = this->dispatch(entry.tick);
    if (this->_failure == FT_ERR_SUCCESS && this->_callbacks.state_hash != ft_nullptr)
    {
        entry.has_hash = FT_TRUE;
        entry.state_hash = this->_callbacks.state_hash(this->_context);
        if (playback != ft_nullptr && playback->has_hash == FT_TRUE
            && playback->state_hash != entry.state_hash)
        {
            *difference = {entry.tick.index, playback->state_hash, entry.state_hash};
            this->_failure = FT_ERR_INVALID_STATE;
        }
    }
    if (this->_failure == FT_ERR_SUCCESS)
    {
        this->_state.next.index++;
        this->_state.next.actions = {entry.tick.actions.held, 0U, 0U};
        if (this->_state.pending_ticks != 0U)
            this->_state.pending_ticks--;
        if (playback == ft_nullptr && this->_callbacks.record != ft_nullptr)
            this->_callbacks.record(this->_context, entry);
    }
    this->_dispatching = FT_FALSE;
    return (this->_failure);
}

int32_t ft_simulation::step() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_simulation::step");
    const int32_t status = this->ready();

    if (status != FT_ERR_SUCCESS)
        return (status);
    return (this->execute(ft_nullptr, ft_nullptr));
}

uint64_t ft_simulation::completed_ticks() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_simulation::completed_ticks");
    return (this->_state.next.index);
}

int32_t ft_simulation::capture(ft_simulation_snapshot &snapshot) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_simulation::capture");
    const int32_t status = this->ready();

    if (status != FT_ERR_SUCCESS)
        return (status);
    snapshot = this->_state;
    return (FT_ERR_SUCCESS);
}

int32_t ft_simulation::restore(const ft_simulation_snapshot &snapshot) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_simulation::restore");
    if (this->_dispatching == FT_TRUE)
        return (FT_ERR_INVALID_STATE);
    if (snapshot.version != FT_SIMULATION_VERSION
        || this->compatible(snapshot.next.config) == FT_FALSE)
        return (FT_ERR_CONFIGURATION);
    if (snapshot.fraction >= FT_SIMULATION_SECOND
        || snapshot.pending_ticks > UINT64_MAX - snapshot.next.index
        || (snapshot.paused != FT_TRUE && snapshot.paused != FT_FALSE))
        return (FT_ERR_INVALID_ARGUMENT);
    this->_state = snapshot;
    this->_failure = FT_ERR_SUCCESS;
    return (FT_ERR_SUCCESS);
}

int32_t ft_simulation::replay(const ft_simulation_record &entry,
    ft_simulation_difference &difference) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_simulation::replay");
    const int32_t status = this->ready();

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (entry.version != FT_SIMULATION_VERSION
        || this->compatible(entry.tick.config) == FT_FALSE
        || (entry.has_hash == FT_TRUE && this->_callbacks.state_hash == ft_nullptr))
        return (FT_ERR_CONFIGURATION);
    if (entry.tick.index != this->_state.next.index
        || (entry.has_hash != FT_TRUE && entry.has_hash != FT_FALSE))
        return (FT_ERR_INVALID_ARGUMENT);
    // Callbacks may reuse the caller's record slot during dispatch.
    const ft_simulation_record recorded = entry;

    return (this->execute(&recorded, &difference));
}
