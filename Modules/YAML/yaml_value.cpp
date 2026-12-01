#include "yaml.hpp"
#include "../CMA/CMA.hpp"
#include "../Basic/class_nullptr.hpp"
#include "../Errno/errno.hpp"
#include "../Errno/errno_internal.hpp"
#include "../PThread/pthread_internal.hpp"
#include "../Basic/limits.hpp"
#include "../PThread/mutex.hpp"
#include "../PThread/recursive_mutex.hpp"
#include "../Template/map.hpp"
#include "../Template/pair.hpp"
#include "../Template/vector.hpp"
#include <memory>

yaml_value::yaml_value() noexcept
    : _map(0)
{
    this->_initialised_state = FT_CLASS_STATE_UNINITIALISED;
    this->_mutex = ft_nullptr;
    this->_type = YAML_SCALAR;
    return ;
}

yaml_value::~yaml_value() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        (void)this->destroy();
    return ;
}

static int32_t yaml_first_error(int32_t first, int32_t next) noexcept
{
    if (first != FT_ERR_SUCCESS)
        return (first);
    return (next);
}

static void yaml_move_map_entry(Pair<ft_string, yaml_value*> &destination,
    Pair<ft_string, yaml_value*> &source) noexcept
{
    (void)destination.key.initialize(ft_move(source.key));
    destination.value = source.value;
    return ;
}

static int32_t yaml_copy_child(const yaml_value *source,
    std::unique_ptr<yaml_value> &destination) noexcept
{
    if (source == ft_nullptr)
        return (FT_ERR_SUCCESS);
    destination.reset(new (std::nothrow) yaml_value());
    if (!destination)
        return (FT_ERR_NO_MEMORY);
    return (destination->initialize(*source));
}

int32_t yaml_value::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state,
            "yaml_value::initialize", "initialize called while already initialised");

    int32_t status = this->_scalar.initialize();
    if (status == FT_ERR_SUCCESS)
        status = this->_list.initialize();
    if (status == FT_ERR_SUCCESS)
        status = this->_map.initialize();
    if (status == FT_ERR_SUCCESS)
        status = this->_map_keys.initialize();
    if (status != FT_ERR_SUCCESS)
    {
        (void)this->_map_keys.destroy();
        (void)this->_map.destroy();
        (void)this->_list.destroy();
        (void)this->_scalar.destroy();
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (status);
    }

    this->_type = YAML_SCALAR;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t yaml_value::prepare_transfer(const yaml_value &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "yaml_value::initialize source",
            "source is not initialised");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    const int32_t status = this->destroy();
    if (status != FT_ERR_SUCCESS || other._initialised_state == FT_CLASS_STATE_DESTROYED)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (status);
    }
    return (this->initialize());
}

int32_t yaml_value::copy_storage(const yaml_value &other) noexcept
{
    int32_t status = this->_scalar.initialize(other._scalar);
    if (status != FT_ERR_SUCCESS)
        return (status);

    const ft_size_t list_size = other._list.size();
    if (list_size != 0)
    {
        this->_list.reserve(list_size);
        status = this->_list.get_error();
        if (status != FT_ERR_SUCCESS)
            return (status);
    }
    ft_size_t index = 0;
    while (index < list_size)
    {
        std::unique_ptr<yaml_value> child;
        status = yaml_copy_child(other._list[index], child);
        if (status != FT_ERR_SUCCESS)
            return (status);
        status = this->_list.push_back(child.get());
        if (status != FT_ERR_SUCCESS)
            return (status);
        (void)child.release();
        ++index;
    }

    status = this->_map_keys.replace_from(other._map_keys);
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (other._map.visit_entries([this](const Pair<ft_string, yaml_value*> &source) noexcept
    {
        Pair<ft_string, yaml_value*> entry;
        int32_t entry_status = entry.key.initialize(source.key);
        if (entry_status != FT_ERR_SUCCESS)
            return (entry_status);
        std::unique_ptr<yaml_value> child;
        entry_status = yaml_copy_child(source.value, child);
        if (entry_status != FT_ERR_SUCCESS)
            return (entry_status);
        entry.value = child.get();
        entry_status = this->_map.insert_unique(entry, yaml_move_map_entry);
        if (entry_status == FT_ERR_SUCCESS)
            (void)child.release();
        return (entry_status);
    }));
}

int32_t yaml_value::initialize(const yaml_value &other) noexcept
{
    int32_t status = this->prepare_transfer(other);
    if (status != FT_ERR_SUCCESS || this == &other
        || this->_initialised_state == FT_CLASS_STATE_DESTROYED)
        return (status);

    ft_bool lock_acquired = FT_FALSE;
    status = other.lock(&lock_acquired);
    if (status == FT_ERR_SUCCESS)
    {
        status = this->copy_storage(other);
        if (status == FT_ERR_SUCCESS)
            this->_type = other._type;
        other.unlock(lock_acquired);
    }
    if (status != FT_ERR_SUCCESS)
        (void)this->destroy();
    return (status);
}

int32_t yaml_value::initialize(yaml_value &&other) noexcept
{
    int32_t status = this->prepare_transfer(other);
    if (status != FT_ERR_SUCCESS || this == &other
        || this->_initialised_state == FT_CLASS_STATE_DESTROYED)
        return (status);

    ft_bool lock_acquired = FT_FALSE;
    status = other.lock(&lock_acquired);
    if (status == FT_ERR_SUCCESS)
    {
        // Only the parent has an optional mutex. These private storage transfers
        // reuse heap buffers or move inline elements without allocating.
        (void)this->_scalar.move(other._scalar);
        (void)this->_list.replace_from(ft_move(other._list),
            [](yaml_value *&destination, yaml_value *&source) noexcept
        {
            destination = source;
            return ;
        });
        (void)this->_map.move_from(other._map);
        (void)this->_map_keys.replace_from(ft_move(other._map_keys),
            [](ft_string &destination, ft_string &source) noexcept
        {
            (void)destination.initialize(ft_move(source));
            return ;
        });
        this->_type = other._type;
        other._type = YAML_SCALAR;
        other.unlock(lock_acquired);
    }
    else
        (void)this->destroy();
    return (status);
}

int32_t yaml_value::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);

    int32_t status = this->disable_thread_safety();
    const ft_size_t list_size = this->_list.size();
    ft_size_t index = 0;
    while (index < list_size)
    {
        delete this->_list[index];
        ++index;
    }
    status = yaml_first_error(status, this->_map.visit_values([](yaml_value *child) noexcept -> int32_t
    {
        delete child;
        return (FT_ERR_SUCCESS);
    }));
    status = yaml_first_error(status, this->_map_keys.destroy());
    status = yaml_first_error(status, this->_map.destroy());
    status = yaml_first_error(status, this->_list.destroy());
    status = yaml_first_error(status, this->_scalar.destroy());
    this->_type = YAML_SCALAR;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (status);
}

uint32_t yaml_value::move(yaml_value &other) noexcept
{
    return (static_cast<uint32_t>(this->initialize(static_cast<yaml_value &&>(other))));
}

void yaml_value::set_type(yaml_type type) noexcept
{
    ft_bool lock_acquired;
    int32_t lock_error;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "yaml_value::set_type");
    lock_acquired = FT_FALSE;
    lock_error = this->lock(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
        return ;
    this->_type = type;
    this->unlock(lock_acquired);
    return ;
}

yaml_type yaml_value::get_type() const noexcept
{
    ft_bool lock_acquired;
    int32_t lock_error;
    yaml_type value_type;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "yaml_value::get_type");
    lock_acquired = FT_FALSE;
    lock_error = this->lock(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
        return (this->_type);
    value_type = this->_type;
    this->unlock(lock_acquired);
    return (value_type);
}

void yaml_value::set_scalar(const ft_string &value) noexcept
{
    ft_bool lock_acquired;
    int32_t lock_error;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "yaml_value::set_scalar");
    lock_acquired = FT_FALSE;
    lock_error = this->lock(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
        return ;
    if (this->_scalar.assign(value) == FT_ERR_SUCCESS)
        this->_type = YAML_SCALAR;
    this->unlock(lock_acquired);
    return ;
}

int32_t yaml_value::assign_scalar(const char *value, ft_size_t length) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "yaml_value::assign_scalar");
    ft_bool lock_acquired = FT_FALSE;
    int32_t status = this->lock(&lock_acquired);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (length == 0)
        status = this->_scalar.clear();
    else
        status = this->_scalar.assign(value, length);
    if (status == FT_ERR_SUCCESS)
        this->_type = YAML_SCALAR;
    this->unlock(lock_acquired);
    return (status);
}

const ft_string &yaml_value::get_scalar() const noexcept
{
    ft_bool lock_acquired;
    int32_t lock_error;
    const ft_string *scalar_pointer;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "yaml_value::get_scalar");
    lock_acquired = FT_FALSE;
    lock_error = this->lock(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
        return (this->_scalar);
    scalar_pointer = &this->_scalar;
    this->unlock(lock_acquired);
    return (*scalar_pointer);
}

void yaml_value::add_list_item(yaml_value *item) noexcept
{
    (void)this->try_add_list_item(item);
    return ;
}

int32_t yaml_value::try_add_list_item(yaml_value *item) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "yaml_value::try_add_list_item");
    ft_bool lock_acquired = FT_FALSE;
    int32_t status = this->lock(&lock_acquired);
    if (status != FT_ERR_SUCCESS)
        return (status);

    status = this->_list.push_back(item);
    if (status == FT_ERR_SUCCESS)
        this->_type = YAML_LIST;
    this->unlock(lock_acquired);
    return (status);
}

const ft_vector<yaml_value*> &yaml_value::get_list() const noexcept
{
    ft_bool lock_acquired;
    int32_t lock_error;
    const ft_vector<yaml_value*> *list_pointer;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "yaml_value::get_list");
    lock_acquired = FT_FALSE;
    lock_error = this->lock(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
        return (this->_list);
    list_pointer = &this->_list;
    this->unlock(lock_acquired);
    return (*list_pointer);
}

void yaml_value::add_map_item(const ft_string &key, yaml_value *value) noexcept
{
    (void)this->try_add_map_item(key, value);
    return ;
}

int32_t yaml_value::try_add_map_item(const ft_string &key, yaml_value *value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "yaml_value::try_add_map_item");
    ft_bool lock_acquired = FT_FALSE;
    int32_t status = this->lock(&lock_acquired);
    if (status != FT_ERR_SUCCESS)
        return (status);

    Pair<ft_string, yaml_value*> entry;
    status = entry.key.initialize(key);
    if (status != FT_ERR_SUCCESS)
    {
        this->unlock(lock_acquired);
        return (status);
    }
    entry.value = value;
    yaml_value *replaced = ft_nullptr;
    status = this->_map_keys.push_back(entry.key);
    if (status == FT_ERR_SUCCESS)
    {
        status = this->_map.insert_unique(entry, yaml_move_map_entry);
        if (status == FT_ERR_ALREADY_EXISTS)
        {
            status = this->_map.visit_value(entry.key,
                [&replaced, value](yaml_value *&child) noexcept -> int32_t
            {
                replaced = child;
                child = value;
                return (FT_ERR_SUCCESS);
            });
        }
        if (status != FT_ERR_SUCCESS)
            this->_map_keys.pop_back();
    }
    if (status == FT_ERR_SUCCESS)
        this->_type = YAML_MAP;
    this->unlock(lock_acquired);
    if (replaced != value)
        delete replaced;
    return (status);
}

const ft_map<ft_string, yaml_value*> &yaml_value::get_map() const noexcept
{
    ft_bool lock_acquired;
    int32_t lock_error;
    const ft_map<ft_string, yaml_value*> *map_pointer;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "yaml_value::get_map");
    lock_acquired = FT_FALSE;
    lock_error = this->lock(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
        return (this->_map);
    map_pointer = &this->_map;
    this->unlock(lock_acquired);
    return (*map_pointer);
}

const ft_vector<ft_string> &yaml_value::get_map_keys() const noexcept
{
    ft_bool lock_acquired;
    int32_t lock_error;
    const ft_vector<ft_string> *map_keys_pointer;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "yaml_value::get_map_keys");
    lock_acquired = FT_FALSE;
    lock_error = this->lock(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
        return (this->_map_keys);
    map_keys_pointer = &this->_map_keys;
    this->unlock(lock_acquired);
    return (*map_keys_pointer);
}

int32_t yaml_value::enable_thread_safety() noexcept
{
    void *memory_pointer;
    pt_recursive_mutex *mutex_pointer;
    int32_t initialize_error;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "yaml_value::enable_thread_safety");
    if (this->_mutex != ft_nullptr)
        return (FT_ERR_SUCCESS);
    memory_pointer = cma_malloc(sizeof(pt_recursive_mutex));
    if (memory_pointer == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    mutex_pointer = new(memory_pointer) pt_recursive_mutex();
    initialize_error = mutex_pointer->initialize();
    if (initialize_error != FT_ERR_SUCCESS)
    {
        mutex_pointer->~pt_recursive_mutex();
        cma_free(memory_pointer);
        return (initialize_error);
    }
    this->_mutex = mutex_pointer;
    return (FT_ERR_SUCCESS);
}

int32_t yaml_value::disable_thread_safety() noexcept
{
    int32_t destroy_error;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "yaml_value::disable_thread_safety");
    if (this->_mutex == ft_nullptr)
        return (FT_ERR_SUCCESS);
    destroy_error = this->_mutex->destroy();
    this->_mutex->~pt_recursive_mutex();
    cma_free(this->_mutex);
    this->_mutex = ft_nullptr;
    return (destroy_error);
}

ft_bool yaml_value::is_thread_safe() const noexcept
{
    return (this->_mutex != ft_nullptr);
}

int32_t yaml_value::lock(ft_bool *lock_acquired) const noexcept
{
    int32_t lock_error;

    if (lock_acquired != ft_nullptr)
        *lock_acquired = FT_FALSE;
    lock_error = pt_recursive_mutex_lock_if_not_null(this->_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (lock_error);
    if (lock_acquired != ft_nullptr)
        *lock_acquired = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

void yaml_value::unlock(ft_bool lock_acquired) const noexcept
{
    if (lock_acquired == FT_FALSE)
        return ;
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return ;
}
