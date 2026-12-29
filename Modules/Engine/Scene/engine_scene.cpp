#include "scene.hpp"
#include "../../Core/Errno/errno_internal.hpp"

ft_scene_manager::ft_scene_manager() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _callbacks{}, _context(nullptr),
      _active(nullptr), _active_id(0U), _pending_id(0U), _dispatching(FT_FALSE)
{
    return ;
}

ft_scene_manager::~ft_scene_manager() noexcept
{
    (void)this->destroy();
    return ;
}

void ft_scene_manager::reset() noexcept
{
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    this->_callbacks = {};
    this->_context = nullptr;
    this->_active = nullptr;
    this->_active_id = 0U;
    this->_pending_id = 0U;
    this->_dispatching = FT_FALSE;
    return ;
}

int32_t ft_scene_manager::initialize(const ft_scene_callbacks &callbacks, void *context) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_scene_manager::initialize",
            "already initialised");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    if (callbacks.create == nullptr || callbacks.release == nullptr || callbacks.update == nullptr)
    {
        this->reset();
        return (FT_ERR_INVALID_ARGUMENT);
    }
    this->_callbacks = callbacks;
    this->_context = context;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_scene_manager::destroy() noexcept
{
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    if (this->_active != nullptr)
    {
        this->_dispatching = FT_TRUE;
        this->_callbacks.release(this->_context, this->_active);
    }
    this->reset();
    return (FT_ERR_SUCCESS);
}

int32_t ft_scene_manager::move(ft_scene_manager &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_scene_manager::move",
            "uninitialised source");
    if (this->_dispatching || other._dispatching)
        return (FT_ERR_INVALID_STATE);
    if (this == &other)
        return (FT_ERR_SUCCESS);
    // Destination cleanup must not consume or replace the incoming scene.
    other._dispatching = FT_TRUE;
    const int32_t status = this->destroy();
    other._dispatching = FT_FALSE;
    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_initialised_state = other._initialised_state;
    this->_callbacks = other._callbacks;
    this->_context = other._context;
    this->_active = other._active;
    this->_active_id = other._active_id;
    this->_pending_id = other._pending_id;
    other.reset();
    return (FT_ERR_SUCCESS);
}

int32_t ft_scene_manager::request(uint64_t scene_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_scene_manager::request");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    if (scene_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->_pending_id != 0U && this->_pending_id != scene_id)
        return (FT_ERR_ALREADY_EXISTS);
    this->_pending_id = scene_id;
    return (FT_ERR_SUCCESS);
}

int32_t ft_scene_manager::cancel() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_scene_manager::cancel");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    this->_pending_id = 0U;
    return (FT_ERR_SUCCESS);
}

int32_t ft_scene_manager::commit() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_scene_manager::commit");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    if (this->_pending_id == 0U)
        return (FT_ERR_SUCCESS);
    void *candidate = nullptr;

    this->_dispatching = FT_TRUE;
    int32_t status = this->_callbacks.create(this->_context, this->_pending_id, candidate);

    if (candidate == this->_active)
        candidate = nullptr;
    if (status == FT_ERR_SUCCESS && candidate == nullptr)
        status = FT_ERR_INVALID_STATE;
    if (status == FT_ERR_SUCCESS)
    {
        void *previous = this->_active;

        this->_active = candidate;
        this->_active_id = this->_pending_id;
        this->_pending_id = 0U;
        if (previous != nullptr)
            this->_callbacks.release(this->_context, previous);
    }
    else if (candidate != nullptr)
        this->_callbacks.release(this->_context, candidate);
    this->_dispatching = FT_FALSE;
    return (status);
}

int32_t ft_scene_manager::update(const ft_simulation_tick &tick) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_scene_manager::update");
    if (this->_dispatching || this->_active == nullptr)
        return (FT_ERR_INVALID_STATE);
    uint64_t requested_id = 0U;

    this->_dispatching = FT_TRUE;
    const int32_t status = this->_callbacks.update(this->_context, this->_active, tick, requested_id);
    this->_dispatching = FT_FALSE;
    if (status != FT_ERR_SUCCESS || requested_id == 0U)
        return (status);
    return (this->request(requested_id));
}

int32_t ft_scene_manager::present() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_scene_manager::present");
    if (this->_dispatching || this->_active == nullptr)
        return (FT_ERR_INVALID_STATE);
    if (this->_callbacks.present == nullptr)
        return (FT_ERR_SUCCESS);
    this->_dispatching = FT_TRUE;
    const int32_t status = this->_callbacks.present(this->_context, this->_active);
    this->_dispatching = FT_FALSE;
    return (status);
}

uint64_t ft_scene_manager::active_id() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_scene_manager::active_id");
    return (this->_active_id);
}

uint64_t ft_scene_manager::pending_id() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_scene_manager::pending_id");
    return (this->_pending_id);
}
