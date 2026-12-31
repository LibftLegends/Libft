#include "session.hpp"
#include "../../Core/Errno/errno_internal.hpp"

ft_multiplayer_session::ft_multiplayer_session() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _ready(0U), _capacity(0U), _playing(FT_FALSE)
{
    return ;
}

ft_multiplayer_session::~ft_multiplayer_session() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_multiplayer_session::initialize(ft_size_t capacity) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_multiplayer_session::initialize",
            "already initialised");
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    if (capacity > 64U)
        return (FT_ERR_OUT_OF_RANGE);
    const int32_t status = this->_players.initialize(capacity);
    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_capacity = capacity;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_multiplayer_session::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    const int32_t status = this->_players.destroy();
    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    this->_capacity = 0U;
    this->_ready = 0U;
    this->_playing = FT_FALSE;
    return (FT_ERR_SUCCESS);
}

int32_t ft_multiplayer_session::move(ft_multiplayer_session &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_multiplayer_session::move",
            "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (other._initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        const int32_t status = this->_players.move(other._players);
        if (status != FT_ERR_SUCCESS)
            return (status);
    }
    else
    {
        const int32_t status = this->destroy();
        if (status != FT_ERR_SUCCESS)
            return (status);
    }
    this->_initialised_state = other._initialised_state;
    this->_capacity = other._capacity;
    this->_ready = other._ready;
    this->_playing = other._playing;
    other._initialised_state = FT_CLASS_STATE_DESTROYED;
    other._capacity = 0U;
    other._ready = 0U;
    other._playing = FT_FALSE;
    return (FT_ERR_SUCCESS);
}

ft_size_t ft_multiplayer_session::size() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_multiplayer_session::size");
    return (this->_players.size());
}

ft_bool ft_multiplayer_session::playing() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_multiplayer_session::playing");
    return (this->_playing);
}

int32_t ft_multiplayer_session::join(uint64_t id, ft_entity_handle &player) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_multiplayer_session::join");
    if (this->_playing)
        return (FT_ERR_INVALID_STATE);
    return (this->_players.create(id, player));
}

int32_t ft_multiplayer_session::identify(ft_entity_handle player, uint64_t &id) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_multiplayer_session::identify");
    return (this->_players.resolve(player, id));
}

int32_t ft_multiplayer_session::leave(ft_entity_handle player) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_multiplayer_session::leave");
    int32_t status = this->_players.defer_remove(player);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = this->_players.commit();
    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_ready &= ~(1ULL << player.index);
    if (this->_players.size() == 0U)
        this->_playing = FT_FALSE;
    return (FT_ERR_SUCCESS);
}

int32_t ft_multiplayer_session::set_ready(ft_entity_handle player, ft_bool ready) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_multiplayer_session::set_ready");
    if (this->_playing)
        return (FT_ERR_INVALID_STATE);
    if (ready != FT_FALSE && ready != FT_TRUE)
        return (FT_ERR_INVALID_ARGUMENT);
    uint64_t id = 0U;
    const int32_t status = this->_players.resolve(player, id);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (ready)
        this->_ready |= 1ULL << player.index;
    else
        this->_ready &= ~(1ULL << player.index);
    return (FT_ERR_SUCCESS);
}

int32_t ft_multiplayer_session::start(ft_size_t minimum) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_multiplayer_session::start");
    if (minimum == 0U || minimum > this->_capacity)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->_playing || this->_players.size() < minimum)
        return (FT_ERR_INVALID_STATE);
    ft_size_t count = 0U;
    uint64_t ready = this->_ready;
    while (ready)
    {
        ready &= ready - 1U;
        ++count;
    }
    if (count != this->_players.size())
        return (FT_ERR_INVALID_STATE);
    this->_playing = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

int32_t ft_multiplayer_session::finish() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_multiplayer_session::finish");
    if (!this->_playing)
        return (FT_ERR_INVALID_STATE);
    this->_playing = FT_FALSE;
    this->_ready = 0U;
    return (FT_ERR_SUCCESS);
}
