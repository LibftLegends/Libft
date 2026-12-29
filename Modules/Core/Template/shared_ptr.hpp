#ifndef SHARED_PTR_HPP
#define SHARED_PTR_HPP

#include "../Errno/errno.hpp"
#include "../Errno/errno_lifecycle.hpp"
#include "../Basic/class_nullptr.hpp"
#include "../Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex_helpers.hpp"
#include "pointer_allocation.hpp"
#include <atomic>
#include <cstdint>
#include <new>
#include <utility>

template <typename ManagedType>
class ft_sharedptr
{
    private:
        ManagedType                *_managed_pointer;
        std::atomic<ft_size_t>     *_reference_count;
        ft_size_t                  _array_size;
        ft_bool                    _is_array_type;
        mutable pt_recursive_mutex *_mutex;
        uint8_t                    _initialised_state;
        static thread_local int32_t _last_error;

        static int32_t set_error(int32_t error_code) noexcept;
        int32_t lock_internal(ft_bool *lock_acquired) const noexcept;
        void unlock_internal(ft_bool lock_acquired) const noexcept;
        int32_t lock_pair(const ft_sharedptr &other, pt_recursive_mutex *&first,
            pt_recursive_mutex *&second) const noexcept;
        void destroy_storage() noexcept;
        template <typename Visit>
        int32_t visit_retained_impl(Visit &visit) const noexcept;
        static void release_storage(ManagedType *pointer,
            std::atomic<ft_size_t> *reference_count, ft_bool is_array) noexcept;

    public:
        class reference_proxy
        {
            private:
                ManagedType *_pointer;
                int32_t     _error;

            public:
                reference_proxy(ManagedType *pointer, int32_t error) noexcept;
                ~reference_proxy();
                operator ManagedType&() const noexcept;
                ManagedType *operator->() const noexcept;
                int32_t get_error() const noexcept;
        };

        class const_reference_proxy
        {
            private:
                const ManagedType *_pointer;
                int32_t           _error;

            public:
                const_reference_proxy(const ManagedType *pointer,
                    int32_t error) noexcept;
                ~const_reference_proxy();
                operator const ManagedType&() const noexcept;
                const ManagedType *operator->() const noexcept;
                int32_t get_error() const noexcept;
        };

        ft_sharedptr() noexcept;
        uint8_t get_lifecycle_state() const noexcept;
        ft_sharedptr(ManagedType *pointer, ft_bool array_type = FT_FALSE,
            ft_size_t array_size = 1) noexcept;
        explicit ft_sharedptr(ft_size_t size) noexcept;
        ft_sharedptr(const ft_sharedptr &other) noexcept = delete;
        ft_sharedptr(ft_sharedptr &&other) noexcept = delete;
        ft_sharedptr &operator=(const ft_sharedptr &other) noexcept;
        ft_sharedptr &operator=(ft_sharedptr &&other) noexcept;
        ~ft_sharedptr();

        int32_t initialize() noexcept;
        int32_t initialize(ManagedType *pointer, ft_bool array_type = FT_FALSE,
            ft_size_t array_size = 1) noexcept;
        int32_t initialize(ft_size_t size) noexcept;
        int32_t initialize(const ft_sharedptr &other) noexcept;
        int32_t initialize(ft_sharedptr &&other) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_sharedptr<ManagedType> &other) noexcept;

        reference_proxy operator*() noexcept;
        const_reference_proxy operator*() const noexcept;
        ManagedType *operator->() noexcept;
        const ManagedType *operator->() const noexcept;
        reference_proxy operator[](ft_size_t index) noexcept;
        const_reference_proxy operator[](ft_size_t index) const noexcept;

        ManagedType *get() noexcept;
        const ManagedType *get() const noexcept;
        // Keeps the pointee alive even if the visitor resets or replaces this handle.
        template <typename Visit>
        int32_t visit_retained(Visit visit) noexcept;
        template <typename Visit>
        int32_t visit_retained(Visit visit) const noexcept;
        int32_t use_count() const noexcept;
        ft_bool unique() const noexcept;

        void reset(ManagedType *pointer = ft_nullptr, ft_size_t size = 1,
            ft_bool array_type = FT_FALSE) noexcept;
        void swap(ft_sharedptr &other) noexcept;

        operator ft_bool() const noexcept;

        int32_t enable_thread_safety() noexcept;
        int32_t disable_thread_safety() noexcept;
        ft_bool is_thread_safe() const noexcept;
        int32_t lock(ft_bool *lock_acquired) const noexcept;
        void unlock(ft_bool lock_acquired) const noexcept;

        int32_t get_error() const noexcept;
        const char *get_error_str() const noexcept;
};

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::set_error(int32_t error_code) noexcept
{
    _last_error = error_code;
    return (error_code);
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::lock_internal(ft_bool *lock_acquired) const noexcept
{
    if (lock_acquired != ft_nullptr)
        *lock_acquired = FT_FALSE;
    if (this->_mutex == ft_nullptr)
        return (FT_ERR_SUCCESS);
    const int32_t lock_error = pt_recursive_mutex_lock_if_not_null(this->_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (set_error(lock_error));
    if (lock_acquired != ft_nullptr)
        *lock_acquired = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

template <typename ManagedType>
void ft_sharedptr<ManagedType>::unlock_internal(ft_bool lock_acquired) const noexcept
{
    if (lock_acquired == FT_FALSE)
        return ;
    if (this->_mutex == ft_nullptr)
        return ;
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return ;
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::lock_pair(const ft_sharedptr &other,
    pt_recursive_mutex *&first, pt_recursive_mutex *&second) const noexcept
{
    first = this->_mutex;
    second = other._mutex;
    if (first == second)
        second = ft_nullptr;
    else if (reinterpret_cast<uintptr_t>(first) > reinterpret_cast<uintptr_t>(second))
        std::swap(first, second);
    const int32_t first_error = pt_recursive_mutex_lock_if_not_null(first);
    if (first_error != FT_ERR_SUCCESS)
        return (first_error);
    const int32_t second_error = pt_recursive_mutex_lock_if_not_null(second);
    if (second_error != FT_ERR_SUCCESS)
        (void)pt_recursive_mutex_unlock_if_not_null(first);
    return (second_error);
}

template <typename ManagedType>
void ft_sharedptr<ManagedType>::destroy_storage() noexcept
{
    if (this->_managed_pointer == ft_nullptr)
    {
        this->_reference_count = ft_nullptr;
        return ;
    }
    ft_sharedptr<ManagedType>::release_storage(this->_managed_pointer,
        this->_reference_count, this->_is_array_type);
    this->_managed_pointer = ft_nullptr;
    this->_reference_count = ft_nullptr;
    this->_array_size = 0;
    this->_is_array_type = FT_FALSE;
    return ;
}

template <typename ManagedType>
void ft_sharedptr<ManagedType>::release_storage(ManagedType *pointer,
    std::atomic<ft_size_t> *reference_count, ft_bool is_array) noexcept
{
    if (reference_count != ft_nullptr)
    {
#if defined(LIBFT_THREAD_SANITIZER)
        // ThreadSanitizer can observe the acquire on the reference count.
        if (reference_count->fetch_sub(1, std::memory_order_acq_rel) > 1U)
            return ;
#else
        if (reference_count->fetch_sub(1, std::memory_order_release) > 1U)
            return ;
        // The last owner acquires the preceding releases before deletion.
        std::atomic_thread_fence(std::memory_order_acquire);
#endif
    }
    if (is_array)
        delete[] pointer;
    else
        delete pointer;
    delete reference_count;
    return ;
}

template <typename ManagedType>
ft_sharedptr<ManagedType>::reference_proxy::reference_proxy(ManagedType *pointer,
    int32_t error) noexcept : _pointer(pointer), _error(error)
{
    return ;
}

template <typename ManagedType>
ft_sharedptr<ManagedType>::reference_proxy::~reference_proxy()
{
    return ;
}

template <typename ManagedType>
ft_sharedptr<ManagedType>::reference_proxy::operator ManagedType&() const noexcept
{
    if (this->_pointer == ft_nullptr)
    {
        static ManagedType fallback = ManagedType();
        return (fallback);
    }
    return (*this->_pointer);
}

template <typename ManagedType>
ManagedType *ft_sharedptr<ManagedType>::reference_proxy::operator->() const noexcept
{
    return (this->_pointer);
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::reference_proxy::get_error() const noexcept
{
    return (this->_error);
}

template <typename ManagedType>
ft_sharedptr<ManagedType>::const_reference_proxy::const_reference_proxy(
    const ManagedType *pointer, int32_t error) noexcept : _pointer(pointer), _error(error)
{
    return ;
}

template <typename ManagedType>
ft_sharedptr<ManagedType>::const_reference_proxy::~const_reference_proxy()
{
    return ;
}

template <typename ManagedType>
ft_sharedptr<ManagedType>::const_reference_proxy::operator const ManagedType&() const noexcept
{
    if (this->_pointer == ft_nullptr)
    {
        static ManagedType fallback = ManagedType();
        return (fallback);
    }
    return (*this->_pointer);
}

template <typename ManagedType>
const ManagedType *ft_sharedptr<ManagedType>::const_reference_proxy::operator->() const noexcept
{
    return (this->_pointer);
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::const_reference_proxy::get_error() const noexcept
{
    return (this->_error);
}

template <typename ManagedType>
uint8_t ft_sharedptr<ManagedType>::get_lifecycle_state() const noexcept
{
    return (this->_initialised_state);
}

template <typename ManagedType>
ft_sharedptr<ManagedType>::ft_sharedptr() noexcept
    : _managed_pointer(ft_nullptr), _reference_count(ft_nullptr),
      _array_size(0), _is_array_type(FT_FALSE), _mutex(ft_nullptr),
      _initialised_state(FT_CLASS_STATE_UNINITIALISED)
{
    return ;
}

template <typename ManagedType>
ft_sharedptr<ManagedType>::ft_sharedptr(ManagedType *pointer, ft_bool array_type,
    ft_size_t array_size) noexcept
    : _managed_pointer(ft_nullptr), _reference_count(ft_nullptr),
      _array_size(0), _is_array_type(FT_FALSE), _mutex(ft_nullptr),
      _initialised_state(FT_CLASS_STATE_UNINITIALISED)
{
    int32_t previous_error;

    previous_error = _last_error;
    if (this->initialize(pointer, array_type, array_size) != FT_ERR_SUCCESS)
        ft_sharedptr<ManagedType>::release_storage(pointer, ft_nullptr, array_type);
    (void)set_error(previous_error);
    return ;
}

template <typename ManagedType>
ft_sharedptr<ManagedType>::ft_sharedptr(ft_size_t size) noexcept
    : _managed_pointer(ft_nullptr), _reference_count(ft_nullptr),
      _array_size(0), _is_array_type(FT_FALSE), _mutex(ft_nullptr),
      _initialised_state(FT_CLASS_STATE_UNINITIALISED)
{
    int32_t previous_error;

    previous_error = _last_error;
    (void)this->initialize(size);
    (void)set_error(previous_error);
    return ;
}

template <typename ManagedType>
ft_sharedptr<ManagedType> &ft_sharedptr<ManagedType>::operator=(
    const ft_sharedptr &other) noexcept
{
    if (this == &other)
        return (*this);
    pt_recursive_mutex *first;
    pt_recursive_mutex *second;
    const int32_t lock_error = this->lock_pair(other, first, second);
    if (lock_error != FT_ERR_SUCCESS)
    {
        (void)set_error(lock_error);
        return (*this);
    }
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        (void)this->initialize();
    ManagedType *previous_pointer = this->_managed_pointer;
    std::atomic<ft_size_t> *previous_count = this->_reference_count;
    const ft_bool previous_is_array = this->_is_array_type;
    if (other._initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        this->_managed_pointer = other._managed_pointer;
        this->_reference_count = other._reference_count;
        this->_array_size = other._array_size;
        this->_is_array_type = other._is_array_type;
    }
    else
    {
        this->_managed_pointer = ft_nullptr;
        this->_reference_count = ft_nullptr;
        this->_array_size = 0;
        this->_is_array_type = FT_FALSE;
    }
    if (this->_reference_count != ft_nullptr && this->_reference_count != previous_count)
        (void)this->_reference_count->fetch_add(1,
            std::memory_order_relaxed);
    const ft_bool replaced_owner = (previous_count != this->_reference_count);
    (void)pt_recursive_mutex_unlock_if_not_null(second);
    (void)pt_recursive_mutex_unlock_if_not_null(first);
    if (replaced_owner == FT_TRUE)
        ft_sharedptr<ManagedType>::release_storage(previous_pointer, previous_count, previous_is_array);
    set_error(FT_ERR_SUCCESS);
    return (*this);
}

template <typename ManagedType>
ft_sharedptr<ManagedType> &ft_sharedptr<ManagedType>::operator=(
    ft_sharedptr &&other) noexcept
{
    if (this == &other)
        return (*this);
    (void)this->move(other);
    return (*this);
}

template <typename ManagedType>
ft_sharedptr<ManagedType>::~ft_sharedptr()
{
    int32_t previous_error;

    previous_error = _last_error;
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        (void)this->destroy();
    if (this->_mutex != ft_nullptr)
        (void)this->disable_thread_safety();
    (void)set_error(previous_error);
    return ;
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        return (set_error(FT_ERR_INVALID_STATE));
    this->_managed_pointer = ft_nullptr;
    this->_reference_count = ft_nullptr;
    this->_array_size = 0;
    this->_is_array_type = FT_FALSE;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (set_error(FT_ERR_SUCCESS));
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::initialize(ManagedType *pointer,
    ft_bool array_type, ft_size_t array_size) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        return (set_error(FT_ERR_INVALID_STATE));
    if (array_type && ft_pointer_detail::array_count_fits<ManagedType>(array_size) == FT_FALSE)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (set_error(FT_ERR_OUT_OF_RANGE));
    }
    this->_reference_count = ft_nullptr;
    if (pointer != ft_nullptr)
    {
        this->_reference_count = new (std::nothrow)
            std::atomic<ft_size_t>(1);
        if (this->_reference_count == ft_nullptr)
        {
            this->_initialised_state = FT_CLASS_STATE_DESTROYED;
            return (set_error(FT_ERR_NO_MEMORY));
        }
    }
    this->_managed_pointer = pointer;
    if (array_type)
        this->_array_size = array_size;
    else if (pointer == ft_nullptr)
        this->_array_size = 0;
    else
        this->_array_size = 1;
    this->_is_array_type = array_type;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (set_error(FT_ERR_SUCCESS));
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::initialize(ft_size_t size) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        return (set_error(FT_ERR_INVALID_STATE));
    this->_managed_pointer = ft_nullptr;
    this->_reference_count = ft_nullptr;
    this->_array_size = 0;
    const int32_t allocation_error = ft_pointer_detail::allocate_array(this->_managed_pointer, size);
    if (allocation_error != FT_ERR_SUCCESS)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (set_error(allocation_error));
    }
    this->_is_array_type = FT_TRUE;
    this->_array_size = size;
    if (this->_managed_pointer != ft_nullptr)
    {
        this->_reference_count = new (std::nothrow)
            std::atomic<ft_size_t>(1);
        if (this->_reference_count == ft_nullptr)
        {
            delete[] this->_managed_pointer;
            this->_managed_pointer = ft_nullptr;
            this->_array_size = 0;
            this->_initialised_state = FT_CLASS_STATE_DESTROYED;
            return (set_error(FT_ERR_NO_MEMORY));
        }
    }
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (set_error(FT_ERR_SUCCESS));
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::initialize(const ft_sharedptr &other) noexcept
{
    int32_t destroy_result;
    pt_recursive_mutex *new_mutex;
    int32_t initialize_result;

    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
    {
        errno_abort_lifecycle(other._initialised_state, "ft_sharedptr::initialize(copy)",
            "source object is uninitialised");
        return (set_error(FT_ERR_INVALID_STATE));
    }
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        destroy_result = this->destroy();
        if (destroy_result != FT_ERR_SUCCESS)
            return (set_error(destroy_result));
    }
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    if (other._initialised_state == FT_CLASS_STATE_DESTROYED)
    {
        this->_managed_pointer = ft_nullptr;
        this->_reference_count = ft_nullptr;
        this->_array_size = 0;
        this->_is_array_type = FT_FALSE;
        this->_mutex = ft_nullptr;
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (set_error(FT_ERR_SUCCESS));
    }
    ft_bool source_locked;
    const int32_t lock_error = other.lock_internal(&source_locked);
    if (lock_error != FT_ERR_SUCCESS)
        return (set_error(lock_error));
    new_mutex = ft_nullptr;
    if (other._mutex != ft_nullptr)
    {
        new_mutex = new (std::nothrow) pt_recursive_mutex();
        if (new_mutex == ft_nullptr)
        {
            other.unlock_internal(source_locked);
            return (set_error(FT_ERR_NO_MEMORY));
        }
        initialize_result = new_mutex->initialize();
        if (initialize_result != FT_ERR_SUCCESS)
        {
            delete new_mutex;
            other.unlock_internal(source_locked);
            return (set_error(initialize_result));
        }
    }
    this->_managed_pointer = other._managed_pointer;
    this->_reference_count = other._reference_count;
    this->_array_size = other._array_size;
    this->_is_array_type = other._is_array_type;
    this->_mutex = new_mutex;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    if (this->_reference_count != ft_nullptr)
        (void)this->_reference_count->fetch_add(1,
            std::memory_order_relaxed);
    other.unlock_internal(source_locked);
    return (set_error(FT_ERR_SUCCESS));
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::initialize(ft_sharedptr &&other) noexcept
{
    return (this->move(other));
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    const int32_t disable_result = this->disable_thread_safety();
    if (disable_result == FT_ERR_THREAD_BUSY)
        return (disable_result);
    this->destroy_storage();
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (set_error(disable_result));
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::move(ft_sharedptr<ManagedType> &other) noexcept
{
    int32_t destroy_result;

    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
    {
        errno_abort_lifecycle(other._initialised_state, "ft_sharedptr::move",
            "source object is uninitialised");
        return (set_error(FT_ERR_INVALID_STATE));
    }
    if (this == &other)
        return (FT_ERR_SUCCESS);
    const int32_t source_error = _last_error;
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        destroy_result = this->destroy();
        if (destroy_result != FT_ERR_SUCCESS)
            return (set_error(destroy_result));
    }
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    if (other._initialised_state == FT_CLASS_STATE_DESTROYED)
    {
        _last_error = source_error;
        return (FT_ERR_SUCCESS);
    }
    pt_recursive_mutex *source_mutex = other._mutex;
    if (source_mutex != ft_nullptr && source_mutex->is_owned_by_thread(pt_thread_self()))
        return (set_error(FT_ERR_THREAD_BUSY));
    const int32_t lock_error = pt_recursive_mutex_lock_if_not_null(source_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (set_error(lock_error));
    this->_managed_pointer = other._managed_pointer;
    this->_reference_count = other._reference_count;
    this->_array_size = other._array_size;
    this->_is_array_type = other._is_array_type;
    this->_mutex = other._mutex;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    other._managed_pointer = ft_nullptr;
    other._reference_count = ft_nullptr;
    other._array_size = 1;
    other._is_array_type = FT_FALSE;
    other._mutex = ft_nullptr;
    other._initialised_state = FT_CLASS_STATE_DESTROYED;
    (void)pt_recursive_mutex_unlock_if_not_null(source_mutex);
    _last_error = source_error;
    return (FT_ERR_SUCCESS);
}

template <typename ManagedType>
typename ft_sharedptr<ManagedType>::reference_proxy ft_sharedptr<ManagedType>::operator*() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (reference_proxy(ft_nullptr, set_error(FT_ERR_INVALID_STATE)));
    if (this->_managed_pointer == ft_nullptr)
        return (reference_proxy(ft_nullptr, set_error(FT_ERR_INVALID_POINTER)));
    return (reference_proxy(this->_managed_pointer, set_error(FT_ERR_SUCCESS)));
}

template <typename ManagedType>
typename ft_sharedptr<ManagedType>::const_reference_proxy ft_sharedptr<ManagedType>::operator*() const
    noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (const_reference_proxy(ft_nullptr, set_error(FT_ERR_INVALID_STATE)));
    if (this->_managed_pointer == ft_nullptr)
        return (const_reference_proxy(ft_nullptr, set_error(FT_ERR_INVALID_POINTER)));
    return (const_reference_proxy(this->_managed_pointer, set_error(FT_ERR_SUCCESS)));
}

template <typename ManagedType>
ManagedType *ft_sharedptr<ManagedType>::operator->() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        set_error(FT_ERR_INVALID_STATE);
        return (ft_nullptr);
    }
    if (this->_managed_pointer == ft_nullptr)
    {
        set_error(FT_ERR_INVALID_POINTER);
        return (ft_nullptr);
    }
    set_error(FT_ERR_SUCCESS);
    return (this->_managed_pointer);
}

template <typename ManagedType>
const ManagedType *ft_sharedptr<ManagedType>::operator->() const noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        set_error(FT_ERR_INVALID_STATE);
        return (ft_nullptr);
    }
    if (this->_managed_pointer == ft_nullptr)
    {
        set_error(FT_ERR_INVALID_POINTER);
        return (ft_nullptr);
    }
    set_error(FT_ERR_SUCCESS);
    return (this->_managed_pointer);
}

template <typename ManagedType>
typename ft_sharedptr<ManagedType>::reference_proxy ft_sharedptr<ManagedType>::operator[](
    ft_size_t index) noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (reference_proxy(ft_nullptr, set_error(FT_ERR_INVALID_STATE)));
    if (this->_is_array_type == FT_FALSE || this->_managed_pointer == ft_nullptr)
        return (reference_proxy(ft_nullptr, set_error(FT_ERR_INVALID_OPERATION)));
    if (index >= this->_array_size)
        return (reference_proxy(ft_nullptr, set_error(FT_ERR_OUT_OF_RANGE)));
    return (reference_proxy(&this->_managed_pointer[index], set_error(FT_ERR_SUCCESS)));
}

template <typename ManagedType>
typename ft_sharedptr<ManagedType>::const_reference_proxy ft_sharedptr<ManagedType>::operator[](
    ft_size_t index) const noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (const_reference_proxy(ft_nullptr, set_error(FT_ERR_INVALID_STATE)));
    if (this->_is_array_type == FT_FALSE || this->_managed_pointer == ft_nullptr)
        return (const_reference_proxy(ft_nullptr, set_error(FT_ERR_INVALID_OPERATION)));
    if (index >= this->_array_size)
        return (const_reference_proxy(ft_nullptr, set_error(FT_ERR_OUT_OF_RANGE)));
    return (const_reference_proxy(&this->_managed_pointer[index], set_error(FT_ERR_SUCCESS)));
}

template <typename ManagedType>
ManagedType *ft_sharedptr<ManagedType>::get() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        set_error(FT_ERR_INVALID_STATE);
        return (ft_nullptr);
    }
    set_error(FT_ERR_SUCCESS);
    return (this->_managed_pointer);
}

template <typename ManagedType>
const ManagedType *ft_sharedptr<ManagedType>::get() const noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        set_error(FT_ERR_INVALID_STATE);
        return (ft_nullptr);
    }
    set_error(FT_ERR_SUCCESS);
    return (this->_managed_pointer);
}

template <typename ManagedType>
template <typename Visit>
int32_t ft_sharedptr<ManagedType>::visit_retained(Visit visit) noexcept
{
    static_assert(noexcept(visit(std::declval<ManagedType &>())));
    return (this->visit_retained_impl(visit));
}

template <typename ManagedType>
template <typename Visit>
int32_t ft_sharedptr<ManagedType>::visit_retained(Visit visit) const noexcept
{
    static_assert(noexcept(visit(std::declval<const ManagedType &>())));
    auto visit_const = [&visit](const ManagedType &value) noexcept
    {
        visit(value);
        return ;
    };
    return (this->visit_retained_impl(visit_const));
}

template <typename ManagedType>
template <typename Visit>
int32_t ft_sharedptr<ManagedType>::visit_retained_impl(Visit &visit) const noexcept
{
    ft_bool lock_acquired = FT_FALSE;
    const int32_t lock_error = this->lock_internal(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
        return (set_error(lock_error));
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        this->unlock_internal(lock_acquired);
        return (set_error(FT_ERR_INVALID_STATE));
    }
    ManagedType *pointer = this->_managed_pointer;
    std::atomic<ft_size_t> *reference_count = this->_reference_count;
    const ft_bool is_array = this->_is_array_type;
    if (pointer == ft_nullptr || reference_count == ft_nullptr)
    {
        this->unlock_internal(lock_acquired);
        return (set_error(FT_ERR_INVALID_POINTER));
    }
    (void)reference_count->fetch_add(1, std::memory_order_relaxed);
    this->unlock_internal(lock_acquired);
    visit(*pointer);
    ft_sharedptr<ManagedType>::release_storage(pointer, reference_count, is_array);
    return (set_error(FT_ERR_SUCCESS));
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::use_count() const noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        set_error(FT_ERR_INVALID_STATE);
        return (0);
    }
    ft_bool lock_acquired;
    if (this->lock_internal(&lock_acquired) != FT_ERR_SUCCESS)
        return (0);
    ft_size_t count = 0;
    if (this->_reference_count != ft_nullptr)
        count = this->_reference_count->load(std::memory_order_acquire);
    this->unlock_internal(lock_acquired);
    if (count > static_cast<ft_size_t>(FT_INT32_MAX))
    {
        set_error(FT_ERR_OUT_OF_RANGE);
        return (FT_INT32_MAX);
    }
    set_error(FT_ERR_SUCCESS);
    return (static_cast<int32_t>(count));
}

template <typename ManagedType>
ft_bool ft_sharedptr<ManagedType>::unique() const noexcept
{
    return (this->use_count() == 1);
}

template <typename ManagedType>
void ft_sharedptr<ManagedType>::reset(ManagedType *pointer, ft_size_t size,
    ft_bool array_type) noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        set_error(FT_ERR_INVALID_STATE);
        return ;
    }
    if (array_type && ft_pointer_detail::array_count_fits<ManagedType>(size) == FT_FALSE)
    {
        (void)set_error(FT_ERR_OUT_OF_RANGE);
        return ;
    }
    ft_bool lock_acquired;
    if (this->lock_internal(&lock_acquired) != FT_ERR_SUCCESS)
        return ;
    if (pointer == this->_managed_pointer)
    {
        this->unlock_internal(lock_acquired);
        (void)set_error(FT_ERR_SUCCESS);
        return ;
    }
    std::atomic<ft_size_t> *new_count = ft_nullptr;
    if (pointer != ft_nullptr)
    {
        new_count = new (std::nothrow) std::atomic<ft_size_t>(1);
        if (new_count == ft_nullptr)
        {
            this->unlock_internal(lock_acquired);
            set_error(FT_ERR_NO_MEMORY);
            return ;
        }
    }
    ManagedType *previous_pointer = this->_managed_pointer;
    std::atomic<ft_size_t> *previous_count = this->_reference_count;
    const ft_bool previous_is_array = this->_is_array_type;
    this->_managed_pointer = pointer;
    this->_reference_count = new_count;
    if (array_type)
        this->_array_size = size;
    else if (pointer == ft_nullptr)
        this->_array_size = 0;
    else
        this->_array_size = 1;
    this->_is_array_type = array_type;
    this->unlock_internal(lock_acquired);
    ft_sharedptr<ManagedType>::release_storage(previous_pointer, previous_count, previous_is_array);
    set_error(FT_ERR_SUCCESS);
    return ;
}

template <typename ManagedType>
void ft_sharedptr<ManagedType>::swap(ft_sharedptr &other) noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED
        || other._initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        set_error(FT_ERR_INVALID_STATE);
        return ;
    }
    if (this == &other)
    {
        (void)set_error(FT_ERR_SUCCESS);
        return ;
    }
    pt_recursive_mutex *first;
    pt_recursive_mutex *second;
    const int32_t lock_error = this->lock_pair(other, first, second);
    if (lock_error != FT_ERR_SUCCESS)
    {
        (void)set_error(lock_error);
        return ;
    }
    std::swap(this->_managed_pointer, other._managed_pointer);
    std::swap(this->_reference_count, other._reference_count);
    std::swap(this->_array_size, other._array_size);
    std::swap(this->_is_array_type, other._is_array_type);
    (void)pt_recursive_mutex_unlock_if_not_null(second);
    (void)pt_recursive_mutex_unlock_if_not_null(first);
    set_error(FT_ERR_SUCCESS);
    return ;
}

template <typename ManagedType>
ft_sharedptr<ManagedType>::operator ft_bool() const noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        set_error(FT_ERR_INVALID_STATE);
        return (FT_FALSE);
    }
    set_error(FT_ERR_SUCCESS);
    return (this->_managed_pointer != ft_nullptr);
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::enable_thread_safety() noexcept
{
    pt_recursive_mutex *new_mutex;
    int32_t initialize_result;

    if (this->_mutex != ft_nullptr)
        return (set_error(FT_ERR_SUCCESS));
    new_mutex = new (std::nothrow) pt_recursive_mutex();
    if (new_mutex == ft_nullptr)
        return (set_error(FT_ERR_NO_MEMORY));
    initialize_result = new_mutex->initialize();
    if (initialize_result != FT_ERR_SUCCESS)
    {
        delete new_mutex;
        return (set_error(initialize_result));
    }
    this->_mutex = new_mutex;
    return (set_error(FT_ERR_SUCCESS));
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::disable_thread_safety() noexcept
{
    pt_recursive_mutex *mutex_pointer;
    int32_t destroy_result;

    mutex_pointer = this->_mutex;
    if (mutex_pointer == ft_nullptr)
        return (set_error(FT_ERR_SUCCESS));
    destroy_result = mutex_pointer->destroy();
    if (destroy_result == FT_ERR_THREAD_BUSY)
        return (set_error(destroy_result));
    this->_mutex = ft_nullptr;
    delete mutex_pointer;
    if (destroy_result != FT_ERR_SUCCESS)
        return (set_error(destroy_result));
    return (set_error(FT_ERR_SUCCESS));
}

template <typename ManagedType>
ft_bool ft_sharedptr<ManagedType>::is_thread_safe() const noexcept
{
    set_error(FT_ERR_SUCCESS);
    return (this->_mutex != ft_nullptr);
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::lock(ft_bool *lock_acquired) const noexcept
{
    if (lock_acquired == ft_nullptr)
        return (set_error(FT_ERR_INVALID_ARGUMENT));
    return (set_error(this->lock_internal(lock_acquired)));
}

template <typename ManagedType>
void ft_sharedptr<ManagedType>::unlock(ft_bool lock_acquired) const noexcept
{
    this->unlock_internal(lock_acquired);
    set_error(FT_ERR_SUCCESS);
    return ;
}

template <typename ManagedType>
int32_t ft_sharedptr<ManagedType>::get_error() const noexcept
{
    errno_abort_if_uninitialised(this->_initialised_state,
        "ft_sharedptr::get_error");
    return (_last_error);
}

template <typename ManagedType>
const char *ft_sharedptr<ManagedType>::get_error_str() const noexcept
{
    errno_abort_if_uninitialised(this->_initialised_state,
        "ft_sharedptr::get_error_str");
    return (ft_strerror(_last_error));
}

template <typename ManagedType>
thread_local int32_t ft_sharedptr<ManagedType>::_last_error = FT_ERR_SUCCESS;

template <typename LeftType, typename RightType>
ft_bool operator==(const ft_sharedptr<LeftType> &left,
    const ft_sharedptr<RightType> &right)
{
    return (left.get() == right.get());
}

template <typename LeftType, typename RightType>
ft_bool operator!=(const ft_sharedptr<LeftType> &left,
    const ft_sharedptr<RightType> &right)
{
    return (left.get() != right.get());
}

#endif
