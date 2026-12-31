#include "input.hpp"
#include "../../Core/Errno/errno_internal.hpp"

static ft_bool same_control(ft_input_control left, ft_input_control right) noexcept
{
    return (left.device == right.device && left.instance == right.instance
        && left.code == right.code);
}

ft_input::ft_input() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _bindings{}, _count(0U),
      _actions{}, _active{}
{
    return ;
}

ft_input::~ft_input() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_input::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_input::initialize",
            "already initialised");
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_input::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    this->_count = 0U;
    this->_actions = {};
    this->_active = {};
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_input::move(ft_input &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_input::move",
            "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    const int32_t status = this->destroy();

    if (status != FT_ERR_SUCCESS)
        return (status);
    while (this->_count < other._count)
    {
        this->_bindings[this->_count] = other._bindings[this->_count];
        ++this->_count;
    }
    this->_actions = other._actions;
    this->_active = other._active;
    this->_initialised_state = other._initialised_state;
    return (other.destroy());
}

uint32_t ft_input::find(ft_input_control control, uint32_t action) const noexcept
{
    uint32_t index = 0U;

    while (index < this->_count)
    {
        if (this->_bindings[index].action == action
            && same_control(this->_bindings[index].control, control))
            break ;
        ++index;
    }
    return (index);
}

// Aggregate before deriving edges so overlapping sources never pulse an action.
void ft_input::refresh() noexcept
{
    uint64_t held = 0U;
    uint32_t index = 0U;

    while (index < this->_count)
    {
        if (this->_bindings[index].down)
            held |= 1ULL << this->_bindings[index].action;
        ++index;
    }
    this->_actions.pressed |= held & ~this->_actions.held;
    this->_actions.released |= this->_actions.held & ~held;
    this->_actions.held = held;
    return ;
}

int32_t ft_input::bind(ft_input_control control, uint32_t action) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::bind");
    if (control.device > FT_INPUT_TOUCH || action >= FT_INPUT_ACTIONS)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->find(control, action) < this->_count)
        return (FT_ERR_SUCCESS);
    if (this->_count == FT_INPUT_BINDINGS)
        return (FT_ERR_FULL);
    ft_bool down = FT_FALSE;
    uint32_t index = 0U;

    while (index < this->_count)
    {
        if (same_control(this->_bindings[index].control, control))
        {
            down = this->_bindings[index].down;
            break ;
        }
        ++index;
    }
    this->_bindings[this->_count++] = {control, action, down};
    this->refresh();
    return (FT_ERR_SUCCESS);
}

int32_t ft_input::unbind(ft_input_control control, uint32_t action) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::unbind");
    if (control.device > FT_INPUT_TOUCH || action >= FT_INPUT_ACTIONS)
        return (FT_ERR_INVALID_ARGUMENT);
    const uint32_t index = this->find(control, action);

    if (index == this->_count)
        return (FT_ERR_NOT_FOUND);
    --this->_count;
    this->_bindings[index] = this->_bindings[this->_count];
    this->refresh();
    return (FT_ERR_SUCCESS);
}

int32_t ft_input::feed(ft_input_event event) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::feed");
    if (event.control.device > FT_INPUT_TOUCH || event.down > FT_TRUE)
        return (FT_ERR_INVALID_ARGUMENT);
    uint32_t index = 0U;

    while (index < this->_count)
    {
        if (same_control(this->_bindings[index].control, event.control))
        {
            if (event.down && !this->_bindings[index].down)
                this->_active = {event.control.device, event.control.instance};
            this->_bindings[index].down = event.down;
        }
        ++index;
    }
    this->refresh();
    return (FT_ERR_SUCCESS);
}

int32_t ft_input::sample(ft_input_device device, uint32_t instance,
    const uint32_t *down_codes, ft_size_t count) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::sample");
    if (device > FT_INPUT_TOUCH || (count != 0U && down_codes == nullptr))
        return (FT_ERR_INVALID_ARGUMENT);
    uint32_t index = 0U;

    while (index < this->_count)
    {
        const ft_input_control &control = this->_bindings[index].control;

        if (control.device == device && control.instance == instance)
        {
            ft_size_t position = 0U;

            while (position < count && down_codes[position] != control.code)
                ++position;
            if (position < count && !this->_bindings[index].down)
                this->_active = {device, instance};
            this->_bindings[index].down = position < count;
        }
        ++index;
    }
    this->refresh();
    return (FT_ERR_SUCCESS);
}

int32_t ft_input::disconnect(ft_input_device device, uint32_t instance) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::disconnect");
    const int32_t status = this->sample(device, instance, nullptr, 0U);

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (this->_active.device == device && this->_active.instance == instance)
    {
        this->_active = {};
        uint32_t index = 0U;
        while (index < this->_count)
        {
            const binding &entry = this->_bindings[index];

            if (entry.down)
            {
                this->_active = {entry.control.device, entry.control.instance};
                break ;
            }
            ++index;
        }
    }
    return (FT_ERR_SUCCESS);
}

void ft_input::release_all() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::release_all");
    uint32_t index = 0U;

    while (index < this->_count)
    {
        this->_bindings[index].down = FT_FALSE;
        ++index;
    }
    this->refresh();
    return ;
}

int32_t ft_input::is_held(uint32_t action, ft_bool &value) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::is_held");
    if (action >= FT_INPUT_ACTIONS)
        return (FT_ERR_INVALID_ARGUMENT);
    value = (this->_actions.held & (1ULL << action)) != 0U;
    return (FT_ERR_SUCCESS);
}

int32_t ft_input::was_pressed(uint32_t action, ft_bool &value) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::was_pressed");
    if (action >= FT_INPUT_ACTIONS)
        return (FT_ERR_INVALID_ARGUMENT);
    value = (this->_actions.pressed & (1ULL << action)) != 0U;
    return (FT_ERR_SUCCESS);
}

int32_t ft_input::was_released(uint32_t action, ft_bool &value) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::was_released");
    if (action >= FT_INPUT_ACTIONS)
        return (FT_ERR_INVALID_ARGUMENT);
    value = (this->_actions.released & (1ULL << action)) != 0U;
    return (FT_ERR_SUCCESS);
}

ft_simulation_actions ft_input::pending() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::pending");
    return (this->_actions);
}

ft_input_source ft_input::active_source() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::active_source");
    return (this->_active);
}

int32_t ft_input::pointer_motion(uint32_t instance, int32_t delta_x,
    int32_t delta_y, int32_t threshold) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::pointer_motion");
    if (threshold < 1)
        return (FT_ERR_INVALID_ARGUMENT);
    if (delta_x >= threshold || delta_x <= -threshold
        || delta_y >= threshold || delta_y <= -threshold)
        this->_active = {FT_INPUT_MOUSE, instance};
    return (FT_ERR_SUCCESS);
}

ft_simulation_actions ft_input::consume() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::consume");
    const ft_simulation_actions snapshot = this->_actions;

    this->_actions.pressed = 0U;
    this->_actions.released = 0U;
    return (snapshot);
}

int32_t ft_input::submit(ft_simulation &simulation) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_input::submit");
    const int32_t status = simulation.submit(this->_actions);

    if (status == FT_ERR_SUCCESS)
    {
        this->_actions.pressed = 0U;
        this->_actions.released = 0U;
    }
    return (status);
}
