#include "class_istringstream.hpp"
#include "../Basic/basic.hpp"
#include "../PThread/pthread_internal.hpp"
#include <new>
#include "../PThread/mutex.hpp"
#include "../PThread/recursive_mutex.hpp"

ft_istringstream::ft_istringstream() noexcept
: ft_istream(), _buffer()
{
    return ;
}

ft_istringstream::~ft_istringstream() noexcept
{
    const int32_t previous_error = ft_istream::_last_error;
    (void)this->destroy();
    ft_istream::_last_error = previous_error;
    return ;
}

int32_t ft_istringstream::initialize(const ft_string &string) noexcept
{
    const int32_t stream_initialize_error = ft_istream::initialize();
    if (stream_initialize_error != FT_ERR_SUCCESS)
        return (stream_initialize_error);
    const int32_t buffer_initialize_error = this->_buffer.initialize(string);
    if (buffer_initialize_error != FT_ERR_SUCCESS)
    {
        (void)ft_istream::destroy();
        return (ft_istream::set_error(buffer_initialize_error));
    }
    return (FT_ERR_SUCCESS);
}

int32_t ft_istringstream::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    const int32_t stream_destroy_error = ft_istream::destroy();
    const int32_t buffer_destroy_error = this->_buffer.destroy();
    if (stream_destroy_error != FT_ERR_SUCCESS)
        return (ft_istream::set_error(stream_destroy_error));
    return (ft_istream::set_error(buffer_destroy_error));
}

int32_t ft_istringstream::move(ft_istringstream &other) noexcept
{
    errno_abort_if_uninitialised(other._initialised_state, "ft_istringstream::move");
    if (&other == this)
        return (FT_ERR_SUCCESS);
    const int32_t source_error = ft_istream::_last_error;
    const int32_t destroy_error = this->destroy();
    if (destroy_error != FT_ERR_SUCCESS)
        return (destroy_error);
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    if (other._initialised_state == FT_CLASS_STATE_DESTROYED)
    {
        ft_istream::_last_error = source_error;
        return (FT_ERR_SUCCESS);
    }
    pt_recursive_mutex *source_mutex = other._mutex;
    const int32_t lock_error = pt_recursive_mutex_lock_if_not_null(source_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (ft_istream::set_error(lock_error));
    const int32_t buffer_move_error = this->_buffer.move(other._buffer);
    if (buffer_move_error == FT_ERR_SUCCESS)
        this->take_stream_state(other);
    (void)pt_recursive_mutex_unlock_if_not_null(source_mutex);
    if (buffer_move_error != FT_ERR_SUCCESS)
        return (ft_istream::set_error(buffer_move_error));
    ft_istream::_last_error = source_error;
    return (FT_ERR_SUCCESS);
}

ssize_t ft_istringstream::do_read(char *buffer, ft_size_t count)
{
    const int64_t result = this->_buffer.read(buffer, count);
    if (result < 0)
        (void)ft_istream::set_error(this->_buffer.get_error());
    return (ft_platform_cast<ssize_t>(result));
}

void ft_istringstream::require_initialised(const char *method_name) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, method_name);
    return ;
}

int32_t ft_istringstream::copy_remaining(ft_string &value) const noexcept
{
    const int32_t lock_error = pt_recursive_mutex_lock_if_not_null(this->_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (ft_istream::set_error(lock_error));
    const int32_t result = this->_buffer.get_string(value);
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return (ft_istream::set_error(result));
}

ft_string *ft_istringstream::get_string() const
{
    this->require_initialised("ft_istringstream::get_string");
    ft_string *value = new (std::nothrow) ft_string();
    if (value == ft_nullptr)
    {
        (void)ft_istream::set_error(FT_ERR_NO_MEMORY);
        return (ft_nullptr);
    }
    const int32_t initialize_error = value->initialize();
    if (initialize_error != FT_ERR_SUCCESS || this->copy_remaining(*value) != FT_ERR_SUCCESS)
    {
        delete value;
        if (initialize_error != FT_ERR_SUCCESS)
            (void)ft_istream::set_error(initialize_error);
        return (ft_nullptr);
    }
    return (value);
}

ft_istringstream &operator>>(ft_istringstream &input, int32_t &value)
{
    input.require_initialised("ft_istringstream::operator>>(int32_t &)");
    ft_string content;
    const int32_t initialize_error = content.initialize();
    if (initialize_error != FT_ERR_SUCCESS)
        (void)input.set_error(initialize_error);
    else if (input.copy_remaining(content) == FT_ERR_SUCCESS)
        value = ft_atoi(content.c_str());
    return (input);
}

ft_istringstream &operator>>(ft_istringstream &input, ft_string &value)
{
    input.require_initialised("ft_istringstream::operator>>(ft_string &)");
    ft_string content;
    const int32_t initialize_error = content.initialize();
    if (initialize_error != FT_ERR_SUCCESS)
        (void)input.set_error(initialize_error);
    else if (input.copy_remaining(content) == FT_ERR_SUCCESS)
        (void)input.set_error(value.initialize(static_cast<ft_string &&>(content)));
    return (input);
}
