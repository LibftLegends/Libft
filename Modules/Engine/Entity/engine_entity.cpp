#include "entity_registry.hpp"
#include "../../Core/Errno/errno_internal.hpp"
#include "../../Memory/CMA/CMA.hpp"
#include <atomic>
#include <new>

// One allocation stores the slot table, bucket heads and packed list of
// live indices. The last two fields belong to their array positions and
// must survive reuse of the entity at the same index.
struct ft_entity_slot
{
    uint64_t stable_id;
    uint64_t generation;
    uint32_t next;
    uint32_t position;
    uint32_t pending_next;
    uint32_t bucket_head;
    uint32_t live_index;
};

#ifdef LIBFT_TEST_BUILD
// Exercise exhaustion without rewinding the process-wide handle counter.
thread_local std::atomic<uint64_t> *ft_entity_generation_for_test = nullptr;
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

static uint64_t next_entity_generation() noexcept
{
    static std::atomic<uint64_t> counter{0U};

#ifdef LIBFT_TEST_BUILD
    if (ft_entity_generation_for_test != nullptr)
        // A stale zero snapshot forces compare_exchange to refresh its expected value.
        return (reserve_generation(*ft_entity_generation_for_test, 0U));
#endif
    return (reserve_generation(counter, counter.load(std::memory_order_relaxed)));
}

ft_entity_registry::ft_entity_registry() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _slots(nullptr),
      _capacity(0U), _count(0U), _free(0U), _pending(0U), _visiting(FT_FALSE)
{
    return ;
}

ft_entity_registry::~ft_entity_registry() noexcept
{
    (void)this->destroy();
    return ;
}

void ft_entity_registry::reset() noexcept
{
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    this->_slots = nullptr;
    this->_capacity = 0U;
    this->_count = 0U;
    this->_free = 0U;
    this->_pending = 0U;
    this->_visiting = FT_FALSE;
    return ;
}

int32_t ft_entity_registry::initialize(ft_size_t capacity) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_entity_registry::initialize",
            "already initialised");
    this->reset();
    if (capacity == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (capacity >= UINT32_MAX || capacity > PTRDIFF_MAX / sizeof(ft_entity_slot))
        return (FT_ERR_OUT_OF_RANGE);
    void *storage = cma_malloc(capacity * sizeof(ft_entity_slot));

    if (storage == nullptr)
        return (FT_ERR_NO_MEMORY);
    this->_capacity = static_cast<uint32_t>(capacity);
    this->_slots = new (storage) ft_entity_slot[capacity]{};
    this->_pending = this->_capacity;
    uint32_t index = 0U;

    while (index < this->_capacity)
    {
        this->_slots[index].next = index + 1U;
        this->_slots[index].bucket_head = this->_capacity;
        ++index;
    }
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_entity_registry::destroy() noexcept
{
    if (this->_visiting)
        return (FT_ERR_INVALID_STATE);
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        cma_free(this->_slots);
        this->reset();
    }
    return (FT_ERR_SUCCESS);
}

int32_t ft_entity_registry::move(ft_entity_registry &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_entity_registry::move",
            "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (other._visiting)
        return (FT_ERR_INVALID_STATE);
    const int32_t status = this->destroy();

    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_initialised_state = other._initialised_state;
    this->_slots = other._slots;
    this->_capacity = other._capacity;
    this->_count = other._count;
    this->_free = other._free;
    this->_pending = other._pending;
    other.reset();
    return (FT_ERR_SUCCESS);
}

uint32_t ft_entity_registry::bucket(uint64_t stable_id) const noexcept
{
    const uint64_t mixed = (stable_id ^ (stable_id >> 32U)) * 0x9E3779B97F4A7C15ULL;

    return (static_cast<uint32_t>((mixed ^ (mixed >> 32U)) % this->_capacity));
}

uint32_t ft_entity_registry::lookup(uint64_t stable_id) const noexcept
{
    uint32_t index = this->_slots[this->bucket(stable_id)].bucket_head;

    while (index != this->_capacity && this->_slots[index].stable_id != stable_id)
        index = this->_slots[index].next;
    return (index);
}

ft_bool ft_entity_registry::contains(ft_entity_handle handle) const noexcept
{
    return (handle.index < this->_capacity && handle.generation != 0U
        && this->_slots[handle.index].generation == handle.generation);
}

ft_size_t ft_entity_registry::size() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_entity_registry::size");
    return (this->_count);
}

int32_t ft_entity_registry::create(uint64_t stable_id, ft_entity_handle &output) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_entity_registry::create");
    if (this->_visiting)
        return (FT_ERR_INVALID_STATE);
    if (stable_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->lookup(stable_id) != this->_capacity)
        return (FT_ERR_ALREADY_EXISTS);
    if (this->_free == this->_capacity)
        return (FT_ERR_FULL);
    const uint64_t generation = next_entity_generation();

    if (generation == 0U)
        return (FT_ERR_OUT_OF_RANGE);
    const uint32_t index = this->_free;
    ft_entity_slot &slot = this->_slots[index];
    uint32_t &head = this->_slots[this->bucket(stable_id)].bucket_head;

    this->_free = slot.next;
    slot.stable_id = stable_id;
    slot.generation = generation;
    slot.next = head;
    head = index;
    slot.pending_next = UINT32_MAX;
    slot.position = this->_count;
    this->_slots[this->_count++].live_index = index;
    output = {index, generation};
    return (FT_ERR_SUCCESS);
}

int32_t ft_entity_registry::find(uint64_t stable_id, ft_entity_handle &output) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_entity_registry::find");
    if (stable_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    const uint32_t index = this->lookup(stable_id);

    if (index == this->_capacity)
        return (FT_ERR_NOT_FOUND);
    output = {index, this->_slots[index].generation};
    return (FT_ERR_SUCCESS);
}

int32_t ft_entity_registry::resolve(ft_entity_handle handle, uint64_t &stable_id) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_entity_registry::resolve");
    if (!this->contains(handle))
        return (FT_ERR_NOT_FOUND);
    stable_id = this->_slots[handle.index].stable_id;
    return (FT_ERR_SUCCESS);
}

int32_t ft_entity_registry::visit(ft_entity_visitor visitor, void *context) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_entity_registry::visit");
    if (this->_visiting)
        return (FT_ERR_INVALID_STATE);
    if (visitor == nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    const uint32_t checkpoint = this->_pending;
    uint32_t position = 0U;
    int32_t status = FT_ERR_SUCCESS;

    this->_visiting = FT_TRUE;
    while (position < this->_count && status == FT_ERR_SUCCESS)
    {
        const uint32_t index = this->_slots[position++].live_index;
        const ft_entity_slot &slot = this->_slots[index];

        status = visitor(context, slot.stable_id, {index, slot.generation});
    }
    this->_visiting = FT_FALSE;
    if (status != FT_ERR_SUCCESS)
        this->rollback(checkpoint);
    return (status);
}

int32_t ft_entity_registry::defer_remove(ft_entity_handle handle) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_entity_registry::defer_remove");
    if (!this->contains(handle))
        return (FT_ERR_NOT_FOUND);
    ft_entity_slot &slot = this->_slots[handle.index];

    if (slot.pending_next == UINT32_MAX)
    {
        slot.pending_next = this->_pending;
        this->_pending = handle.index;
    }
    return (FT_ERR_SUCCESS);
}

void ft_entity_registry::erase(uint32_t index) noexcept
{
    ft_entity_slot &slot = this->_slots[index];
    uint32_t *link = &this->_slots[this->bucket(slot.stable_id)].bucket_head;

    while (*link != index)
        link = &this->_slots[*link].next;
    *link = slot.next;
    const uint32_t last = this->_slots[--this->_count].live_index;

    this->_slots[slot.position].live_index = last;
    this->_slots[last].position = slot.position;
    slot.generation = 0U;
    slot.stable_id = 0U;
    slot.next = this->_free;
    this->_free = index;
    return ;
}

int32_t ft_entity_registry::commit() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_entity_registry::commit");
    if (this->_visiting)
        return (FT_ERR_INVALID_STATE);
    while (this->_pending != this->_capacity)
    {
        const uint32_t index = this->_pending;

        this->_pending = this->_slots[index].pending_next;
        this->erase(index);
    }
    return (FT_ERR_SUCCESS);
}

void ft_entity_registry::rollback(uint32_t checkpoint) noexcept
{
    while (this->_pending != checkpoint)
    {
        ft_entity_slot &slot = this->_slots[this->_pending];

        this->_pending = slot.pending_next;
        slot.pending_next = UINT32_MAX;
    }
    return ;
}

int32_t ft_entity_registry::cancel() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_entity_registry::cancel");
    if (this->_visiting)
        return (FT_ERR_INVALID_STATE);
    this->rollback(this->_capacity);
    return (FT_ERR_SUCCESS);
}
