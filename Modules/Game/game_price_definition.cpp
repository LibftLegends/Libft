#include "../Concurrency/PThread/pthread_internal.hpp"
#include "game_price_definition.hpp"
#include "../IO/Printf/printf.hpp"
#include "../System/System_utils/system_utils.hpp"
#include "../Core/Errno/errno_internal.hpp"
#include <new>
#include "../Core/Basic/limits.hpp"
#include "../Concurrency/PThread/mutex.hpp"
#include "../Concurrency/PThread/recursive_mutex.hpp"

thread_local int32_t game_price_definition::_last_error = FT_ERR_SUCCESS;

game_price_definition::game_price_definition() noexcept
    : _item_id(0), _rarity(0), _base_value(0), _minimum_value(0),
      _maximum_value(0), _mutex(ft_nullptr),
      _initialised_state(FT_CLASS_STATE_UNINITIALISED)
{
    return ;
}

game_price_definition::~game_price_definition() noexcept
{
    const int32_t previous = game_price_definition::_last_error;

    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        (void)this->destroy();
    this->set_error(previous);
    return ;
}

int32_t game_price_definition::set_error(int32_t error_code) noexcept
{
    game_price_definition::_last_error = error_code;
    return (error_code);
}

int32_t game_price_definition::initialize() noexcept
{
    return (this->initialize(0, 0, 0, 0, 0));
}

int32_t game_price_definition::initialize(const game_price_definition &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
    {
        errno_abort_lifecycle(other._initialised_state, "game_price_definition::initialize(copy)",
            "source object is uninitialised");
        return (FT_ERR_INVALID_STATE);
    }
    if (&other == this)
        return (FT_ERR_SUCCESS);
    const int32_t source_error = other.get_error();
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        const int32_t destroy_error = this->destroy();
        if (destroy_error != FT_ERR_SUCCESS)
            return (destroy_error);
    }
    if (other._initialised_state == FT_CLASS_STATE_DESTROYED)
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    else
    {
        int32_t result = this->initialize();
        if (result == FT_ERR_SUCCESS)
            result = this->copy_values(other);
        if (result != FT_ERR_SUCCESS)
        {
            (void)this->destroy();
            return (this->set_error(result));
        }
    }
    this->set_error(source_error);
    return (FT_ERR_SUCCESS);
}

int32_t game_price_definition::initialize(game_price_definition &&other) noexcept
{
    return (this->move(other));
}

int32_t game_price_definition::move(game_price_definition &other) noexcept
{
    int32_t initialize_error;

    if (&other == this)
        return (FT_ERR_SUCCESS);
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
    {
        errno_abort_lifecycle(other._initialised_state, "game_price_definition::move",
            "source object is uninitialised");
        this->set_error(FT_ERR_INVALID_STATE);
        return (FT_ERR_INVALID_STATE);
    }
    if (other._mutex != ft_nullptr && other._mutex->lockState())
        return (this->set_error(FT_ERR_THREAD_BUSY));
    initialize_error = this->initialize(static_cast<const game_price_definition &>(other));
    if (initialize_error != FT_ERR_SUCCESS)
        return (initialize_error);
    if (other._initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        const int32_t source_error = other.get_error();
        const int32_t result = other.destroy();
        if (result != FT_ERR_SUCCESS)
        {
            (void)this->destroy();
            return (this->set_error(result));
        }
        this->set_error(source_error);
    }
    return (FT_ERR_SUCCESS);
}

int32_t game_price_definition::initialize(int32_t item_id, int32_t rarity, int32_t base_value,
    int32_t minimum_value, int32_t maximum_value) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        errno_abort_lifecycle(this->_initialised_state, "game_price_definition::initialize",
            "called while object is already initialised");
        return (FT_ERR_INVALID_STATE);
    }
    this->_item_id = item_id;
    this->_rarity = rarity;
    this->_base_value = base_value;
    this->_minimum_value = minimum_value;
    this->_maximum_value = maximum_value;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (this->set_error(FT_ERR_SUCCESS));
}

int32_t game_price_definition::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        this->set_error(FT_ERR_SUCCESS);
        return (FT_ERR_SUCCESS);
    }
    int32_t disable_error = FT_ERR_SUCCESS;
    if (this->_mutex != ft_nullptr)
    {
        if (this->_mutex->lockState())
            return (this->set_error(FT_ERR_THREAD_BUSY));
        disable_error = this->disable_thread_safety();
    }
    this->_item_id = 0;
    this->_rarity = 0;
    this->_base_value = 0;
    this->_minimum_value = 0;
    this->_maximum_value = 0;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    this->set_error(disable_error);
    return (disable_error);
}

int32_t game_price_definition::enable_thread_safety() noexcept
{
    pt_recursive_mutex *mutex_pointer;
    int32_t initialize_error;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::enable_thread_safety");
    if (this->_mutex != ft_nullptr)
    {
        this->set_error(FT_ERR_SUCCESS);
        return (FT_ERR_SUCCESS);
    }
    mutex_pointer = new (std::nothrow) pt_recursive_mutex();
    if (mutex_pointer == ft_nullptr)
    {
        this->set_error(FT_ERR_NO_MEMORY);
        return (FT_ERR_NO_MEMORY);
    }
    initialize_error = mutex_pointer->initialize();
    if (initialize_error != FT_ERR_SUCCESS)
    {
        delete mutex_pointer;
        this->set_error(initialize_error);
        return (initialize_error);
    }
    this->_mutex = mutex_pointer;
    this->set_error(FT_ERR_SUCCESS);
    return (FT_ERR_SUCCESS);
}

int32_t game_price_definition::disable_thread_safety() noexcept
{
    int32_t destroy_error;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::disable_thread_safety");
    if (this->_mutex == ft_nullptr)
    {
        this->set_error(FT_ERR_SUCCESS);
        return (FT_ERR_SUCCESS);
    }
    if (this->_mutex->lockState())
        return (this->set_error(FT_ERR_THREAD_BUSY));
    destroy_error = this->_mutex->destroy();
    delete this->_mutex;
    this->_mutex = ft_nullptr;
    this->set_error(destroy_error);
    return (destroy_error);
}

ft_bool game_price_definition::is_thread_safe() const noexcept
{
    return (this->_mutex != ft_nullptr);
}

int32_t game_price_definition::lock_internal(ft_bool *lock_acquired) const noexcept
{
    int32_t lock_error;

    if (lock_acquired != ft_nullptr)
        *lock_acquired = FT_FALSE;
    lock_error = pt_recursive_mutex_lock_if_not_null(this->_mutex);
    if (lock_error != FT_ERR_SUCCESS)
    {
        this->set_error(lock_error);
        return (lock_error);
    }
    if (lock_acquired != ft_nullptr && this->_mutex != ft_nullptr)
        *lock_acquired = FT_TRUE;
    this->set_error(FT_ERR_SUCCESS);
    return (FT_ERR_SUCCESS);
}

int32_t game_price_definition::unlock_internal(ft_bool lock_acquired) const noexcept
{
    if (lock_acquired == FT_FALSE)
    {
        this->set_error(FT_ERR_SUCCESS);
        return (FT_ERR_SUCCESS);
    }
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return (FT_ERR_SUCCESS);
}

int32_t game_price_definition::lock(ft_bool *lock_acquired) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::lock");
    const int32_t lock_result = this->lock_internal(lock_acquired);
    this->set_error(lock_result);
    return (lock_result);
}

void game_price_definition::unlock(ft_bool lock_acquired) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::unlock");
    (void)this->unlock_internal(lock_acquired);
    return ;
}

int32_t game_price_definition::copy_values(const game_price_definition &other) noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
            "game_price_definition::copy_values destination");
    if (other._initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(other._initialised_state,
            "game_price_definition::copy_values source");
    if (this == &other)
        return (this->set_error(FT_ERR_SUCCESS));
    ft_bool lock_acquired;
    int32_t result = other.lock_internal(&lock_acquired);
    if (result != FT_ERR_SUCCESS)
        return (this->set_error(result));
    const int32_t item_id = other._item_id;
    const int32_t rarity = other._rarity;
    const int32_t base_value = other._base_value;
    const int32_t minimum_value = other._minimum_value;
    const int32_t maximum_value = other._maximum_value;
    (void)other.unlock_internal(lock_acquired);
    result = this->lock_internal(&lock_acquired);
    if (result != FT_ERR_SUCCESS)
        return (this->set_error(result));
    this->_item_id = item_id;
    this->_rarity = rarity;
    this->_base_value = base_value;
    this->_minimum_value = minimum_value;
    this->_maximum_value = maximum_value;
    (void)this->unlock_internal(lock_acquired);
    return (this->set_error(FT_ERR_SUCCESS));
}

int32_t game_price_definition::get_item_id() const noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::get_item_id");
    ft_bool lock_acquired;
    if (this->lock_internal(&lock_acquired) != FT_ERR_SUCCESS)
        return (0);
    const int32_t value = this->_item_id;
    (void)this->unlock_internal(lock_acquired);
    this->set_error(FT_ERR_SUCCESS);
    return (value);
}

void game_price_definition::set_item_id(int32_t item_id) noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::set_item_id");
    ft_bool lock_acquired;
    if (this->lock_internal(&lock_acquired) != FT_ERR_SUCCESS)
        return ;
    this->_item_id = item_id;
    (void)this->unlock_internal(lock_acquired);
    this->set_error(FT_ERR_SUCCESS);
    return ;
}

int32_t game_price_definition::get_rarity() const noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::get_rarity");
    ft_bool lock_acquired;
    if (this->lock_internal(&lock_acquired) != FT_ERR_SUCCESS)
        return (0);
    const int32_t value = this->_rarity;
    (void)this->unlock_internal(lock_acquired);
    this->set_error(FT_ERR_SUCCESS);
    return (value);
}

void game_price_definition::set_rarity(int32_t rarity) noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::set_rarity");
    ft_bool lock_acquired;
    if (this->lock_internal(&lock_acquired) != FT_ERR_SUCCESS)
        return ;
    this->_rarity = rarity;
    (void)this->unlock_internal(lock_acquired);
    this->set_error(FT_ERR_SUCCESS);
    return ;
}

int32_t game_price_definition::get_base_value() const noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::get_base_value");
    ft_bool lock_acquired;
    if (this->lock_internal(&lock_acquired) != FT_ERR_SUCCESS)
        return (0);
    const int32_t value = this->_base_value;
    (void)this->unlock_internal(lock_acquired);
    this->set_error(FT_ERR_SUCCESS);
    return (value);
}

void game_price_definition::set_base_value(int32_t base_value) noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::set_base_value");
    ft_bool lock_acquired;
    if (this->lock_internal(&lock_acquired) != FT_ERR_SUCCESS)
        return ;
    this->_base_value = base_value;
    (void)this->unlock_internal(lock_acquired);
    this->set_error(FT_ERR_SUCCESS);
    return ;
}

int32_t game_price_definition::get_minimum_value() const noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::get_minimum_value");
    ft_bool lock_acquired;
    if (this->lock_internal(&lock_acquired) != FT_ERR_SUCCESS)
        return (0);
    const int32_t value = this->_minimum_value;
    (void)this->unlock_internal(lock_acquired);
    this->set_error(FT_ERR_SUCCESS);
    return (value);
}

void game_price_definition::set_minimum_value(int32_t minimum_value) noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::set_minimum_value");
    ft_bool lock_acquired;
    if (this->lock_internal(&lock_acquired) != FT_ERR_SUCCESS)
        return ;
    this->_minimum_value = minimum_value;
    (void)this->unlock_internal(lock_acquired);
    this->set_error(FT_ERR_SUCCESS);
    return ;
}

int32_t game_price_definition::get_maximum_value() const noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::get_maximum_value");
    ft_bool lock_acquired;
    if (this->lock_internal(&lock_acquired) != FT_ERR_SUCCESS)
        return (0);
    const int32_t value = this->_maximum_value;
    (void)this->unlock_internal(lock_acquired);
    this->set_error(FT_ERR_SUCCESS);
    return (value);
}

void game_price_definition::set_maximum_value(int32_t maximum_value) noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "game_price_definition::set_maximum_value");
    ft_bool lock_acquired;
    if (this->lock_internal(&lock_acquired) != FT_ERR_SUCCESS)
        return ;
    this->_maximum_value = maximum_value;
    (void)this->unlock_internal(lock_acquired);
    this->set_error(FT_ERR_SUCCESS);
    return ;
}


int32_t game_price_definition::get_error() const noexcept
{
    errno_abort_if_uninitialised(this->_initialised_state,
        "game_price_definition::get_error");
    return (game_price_definition::_last_error);
}

const char *game_price_definition::get_error_str() const noexcept
{
    errno_abort_if_uninitialised(this->_initialised_state,
        "game_price_definition::get_error_str");
    return (ft_strerror(game_price_definition::_last_error));
}
