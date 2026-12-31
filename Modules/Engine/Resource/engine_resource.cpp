#include "resource.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/Errno/errno_internal.hpp"
#include "../../Memory/CMA/CMA.hpp"
#include <atomic>
#include <new>

struct ft_resource_slot
{
    uint64_t asset_id;
    uint64_t generation;
    ft_resource_handle dependency;
    void *asset;
};

// A handle must also expire across caches and reinitialization at the same address.
#ifdef LIBFT_TEST_BUILD
// Exercise exhaustion without rewinding the process-wide handle counter.
thread_local std::atomic<uint64_t> *ft_resource_generation_for_test = nullptr;
#endif

static uint64_t reserve_generation(std::atomic<uint64_t> &counter, uint64_t previous) noexcept
{
    while (previous != UINT64_MAX)
    {
        if (counter.compare_exchange_weak(previous, previous + 1U, std::memory_order_relaxed))
            return (previous + 1U);
    }
    return (0U);
}

static uint64_t next_resource_generation() noexcept
{
    static std::atomic<uint64_t> counter{0U};

#ifdef LIBFT_TEST_BUILD
    if (ft_resource_generation_for_test != nullptr)
        // A stale zero snapshot forces compare_exchange to refresh its expected value.
        return (reserve_generation(*ft_resource_generation_for_test, 0U));
#endif
    return (reserve_generation(counter, counter.load(std::memory_order_relaxed)));
}

ft_resource_cache::ft_resource_cache() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _slots(ft_nullptr),
      _capacity(0U), _provider{}, _dispatching(FT_FALSE)
{
    return ;
}

ft_resource_cache::~ft_resource_cache() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_resource_cache::initialize(ft_size_t capacity,
    const ft_resource_provider &provider) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_resource_cache::initialize",
            "already initialised");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    if (capacity == 0U || provider.load == ft_nullptr || provider.release == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (capacity > SIZE_MAX / sizeof(ft_resource_slot))
        return (FT_ERR_OUT_OF_RANGE);
    void *storage = cma_malloc(capacity * sizeof(ft_resource_slot));

    if (storage == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    this->_slots = new (storage) ft_resource_slot[capacity]{};
    this->_capacity = capacity;
    this->_provider = provider;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_resource_cache::destroy() noexcept
{
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    (void)this->clear();
    cma_free(this->_slots);
    this->_slots = ft_nullptr;
    this->_capacity = 0U;
    this->_provider = {};
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_resource_cache::move(ft_resource_cache &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_resource_cache::move",
            "uninitialised source");
    if (other._dispatching)
        return (FT_ERR_INVALID_STATE);
    if (this == &other)
        return (FT_ERR_SUCCESS);
    // Destination release callbacks must not change the incoming cache.
    other._dispatching = FT_TRUE;
    const int32_t status = this->destroy();
    other._dispatching = FT_FALSE;
    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_initialised_state = other._initialised_state;
    this->_slots = other._slots;
    this->_capacity = other._capacity;
    this->_provider = other._provider;
    other._slots = ft_nullptr;
    other._capacity = 0U;
    other._provider = {};
    other._initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

ft_bool ft_resource_cache::contains(ft_resource_handle handle) const noexcept
{
    return (handle.generation != 0U && handle.index < this->_capacity
        && this->_slots[handle.index].generation == handle.generation);
}

ft_bool ft_resource_cache::in_use(ft_resource_handle handle) const noexcept
{
    ft_size_t index = 0U;

    while (index < this->_capacity)
    {
        if (this->_slots[index].dependency.generation == handle.generation)
            return (FT_TRUE);
        ++index;
    }
    return (FT_FALSE);
}

void ft_resource_cache::release(ft_size_t index) noexcept
{
    this->_dispatching = FT_TRUE;
    this->_provider.release(this->_provider.context, this->_slots[index].asset);
    this->_slots[index] = {};
    this->_dispatching = FT_FALSE;
    return ;
}

int32_t ft_resource_cache::install(ft_size_t index, uint64_t asset_id,
    ft_resource_handle dependency, ft_resource_handle &handle) noexcept
{
    const uint64_t generation = next_resource_generation();
    const void *parent = ft_nullptr;
    void *candidate = ft_nullptr;

    if (generation == 0U)
        return (FT_ERR_OUT_OF_RANGE);
    if (dependency.generation != 0U)
        parent = this->_slots[dependency.index].asset;
    this->_dispatching = FT_TRUE;
    int32_t status = this->_provider.load(this->_provider.context, asset_id,
        parent, candidate);
    ft_size_t position = 0U;

    // A provider returning an existing asset did not transfer new ownership.
    while (candidate != ft_nullptr && position < this->_capacity)
    {
        if (this->_slots[position].asset == candidate)
        {
            candidate = ft_nullptr;
            break ;
        }
        ++position;
    }
    if (candidate == ft_nullptr && status == FT_ERR_SUCCESS)
        status = FT_ERR_INVALID_STATE;
    if (status != FT_ERR_SUCCESS && candidate != ft_nullptr)
        this->_provider.release(this->_provider.context, candidate);
    this->_dispatching = FT_FALSE;
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (this->_slots[index].asset != ft_nullptr)
        this->release(index);
    this->_slots[index] = {asset_id, generation, dependency, candidate};
    handle = {index, generation};
    return (FT_ERR_SUCCESS);
}

int32_t ft_resource_cache::load(uint64_t asset_id, ft_resource_handle &handle,
    ft_resource_handle dependency) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_resource_cache::load");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    if (asset_id == 0U || (dependency.generation == 0U && dependency.index != 0U))
        return (FT_ERR_INVALID_ARGUMENT);
    if (dependency.generation != 0U && !this->contains(dependency))
        return (FT_ERR_NOT_FOUND);
    ft_size_t index = 0U;
    ft_size_t available = this->_capacity;

    while (index < this->_capacity)
    {
        const ft_resource_slot &slot = this->_slots[index];

        if (slot.asset_id == asset_id)
        {
            if (slot.dependency.generation != dependency.generation)
                return (FT_ERR_ALREADY_EXISTS);
            handle = {index, slot.generation};
            return (FT_ERR_SUCCESS);
        }
        if (slot.asset_id == 0U && available == this->_capacity)
            available = index;
        ++index;
    }
    if (available == this->_capacity)
        return (FT_ERR_FULL);
    return (this->install(available, asset_id, dependency, handle));
}

int32_t ft_resource_cache::find(uint64_t asset_id, ft_resource_handle &handle) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_resource_cache::find");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    if (asset_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0U;

    while (index < this->_capacity)
    {
        if (this->_slots[index].asset_id == asset_id)
        {
            handle = {index, this->_slots[index].generation};
            return (FT_ERR_SUCCESS);
        }
        ++index;
    }
    return (FT_ERR_NOT_FOUND);
}

int32_t ft_resource_cache::borrow(ft_resource_handle handle, const void *&asset) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_resource_cache::borrow");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    if (!this->contains(handle))
        return (FT_ERR_NOT_FOUND);
    asset = this->_slots[handle.index].asset;
    return (FT_ERR_SUCCESS);
}

int32_t ft_resource_cache::reload(ft_resource_handle &handle) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_resource_cache::reload");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    if (!this->contains(handle))
        return (FT_ERR_NOT_FOUND);
    if (this->in_use(handle))
        return (FT_ERR_INVALID_STATE);
    const ft_resource_slot &slot = this->_slots[handle.index];

    return (this->install(handle.index, slot.asset_id, slot.dependency, handle));
}

int32_t ft_resource_cache::unload(ft_resource_handle handle) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_resource_cache::unload");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    if (!this->contains(handle))
        return (FT_ERR_NOT_FOUND);
    if (this->in_use(handle))
        return (FT_ERR_INVALID_STATE);
    this->release(handle.index);
    return (FT_ERR_SUCCESS);
}

int32_t ft_resource_cache::clear() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_resource_cache::clear");
    if (this->_dispatching)
        return (FT_ERR_INVALID_STATE);
    // Dependencies are older than their users, even after slot reuse.
    while (FT_TRUE)
    {
        ft_size_t index = 0U;
        ft_size_t newest = 0U;

        while (index < this->_capacity)
        {
            if (this->_slots[index].generation > this->_slots[newest].generation)
                newest = index;
            ++index;
        }
        if (this->_slots[newest].generation == 0U)
            break ;
        this->release(newest);
    }
    return (FT_ERR_SUCCESS);
}
