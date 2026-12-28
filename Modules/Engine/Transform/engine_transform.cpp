#include "transform.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/Errno/errno_internal.hpp"
#include "../../Memory/CMA/CMA.hpp"
#include <atomic>
#include <cmath>
#include <new>

struct ft_transform_slot
{
    uint64_t stable_id;
    uint64_t generation;
    ft_transform_handle parent;
    ft_transform_local local;
};

// Generations span independent trees and repeated initialization at the same address.
static uint64_t next_generation() noexcept
{
    static std::atomic<uint64_t> counter{0U};
    uint64_t previous = counter.load(std::memory_order_relaxed);

    while (previous != UINT64_MAX)
    {
        if (counter.compare_exchange_weak(previous, previous + 1U, std::memory_order_relaxed))
            return (previous + 1U);
    }
    return (0U);
}

ft_transform_tree::ft_transform_tree() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _slots(ft_nullptr), _capacity(0U)
{
    return ;
}

ft_transform_tree::~ft_transform_tree() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_transform_tree::initialize(ft_size_t capacity) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_transform_tree::initialize",
            "already initialised");
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    if (capacity == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (capacity > SIZE_MAX / sizeof(ft_transform_slot))
        return (FT_ERR_OUT_OF_RANGE);
    void *storage = cma_malloc(capacity * sizeof(ft_transform_slot));
    if (storage == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    this->_slots = new (storage) ft_transform_slot[capacity]{};
    this->_capacity = capacity;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_transform_tree::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    if (this->_slots != ft_nullptr)
        cma_free(this->_slots);
    this->_slots = ft_nullptr;
    this->_capacity = 0U;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_transform_tree::move(ft_transform_tree &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_transform_tree::move",
            "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    const int32_t status = this->destroy();
    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_slots = other._slots;
    this->_capacity = other._capacity;
    this->_initialised_state = other._initialised_state;
    other._slots = ft_nullptr;
    return (other.destroy());
}

ft_bool ft_transform_tree::contains(ft_transform_handle handle) const noexcept
{
    if (handle.index >= this->_capacity || handle.generation == 0U
        || this->_slots[handle.index].generation != handle.generation)
        return (FT_FALSE);
    return (FT_TRUE);
}

int32_t ft_transform_tree::create(uint64_t stable_id, ft_transform_handle &handle) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_transform_tree::create");
    if (stable_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t available = this->_capacity;
    ft_size_t index = 0U;
    while (index < this->_capacity)
    {
        if (this->_slots[index].stable_id == stable_id)
            return (FT_ERR_ALREADY_EXISTS);
        if (available == this->_capacity && this->_slots[index].stable_id == 0U)
            available = index;
        index++;
    }
    if (available == this->_capacity)
        return (FT_ERR_FULL);
    const uint64_t generation = next_generation();
    if (generation == 0U)
        return (FT_ERR_OUT_OF_RANGE);
    this->_slots[available] = {stable_id, generation, {}, {}};
    handle = {available, generation};
    return (FT_ERR_SUCCESS);
}

int32_t ft_transform_tree::find(uint64_t stable_id, ft_transform_handle &handle) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_transform_tree::find");
    if (stable_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0U;
    while (index < this->_capacity)
    {
        if (this->_slots[index].stable_id == stable_id)
        {
            handle = {index, this->_slots[index].generation};
            return (FT_ERR_SUCCESS);
        }
        index++;
    }
    return (FT_ERR_NOT_FOUND);
}

int32_t ft_transform_tree::remove(ft_transform_handle handle) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_transform_tree::remove");
    if (!this->contains(handle))
        return (FT_ERR_NOT_FOUND);
    ft_size_t index = 0U;
    while (index < this->_capacity)
    {
        if (this->_slots[index].parent.generation == handle.generation)
            this->_slots[index].parent = {};
        index++;
    }
    this->_slots[handle.index] = {};
    return (FT_ERR_SUCCESS);
}

int32_t ft_transform_tree::set_local(ft_transform_handle handle, const ft_transform_local &local) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_transform_tree::set_local");
    if (!this->contains(handle))
        return (FT_ERR_NOT_FOUND);
    if (!std::isfinite(local.position_x) || !std::isfinite(local.position_y)
        || !std::isfinite(local.radians) || !std::isfinite(local.scale_x)
        || !std::isfinite(local.scale_y))
        return (FT_ERR_INVALID_ARGUMENT);
    this->_slots[handle.index].local = local;
    return (FT_ERR_SUCCESS);
}

int32_t ft_transform_tree::get_local(ft_transform_handle handle, ft_transform_local &local) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_transform_tree::get_local");
    if (!this->contains(handle))
        return (FT_ERR_NOT_FOUND);
    local = this->_slots[handle.index].local;
    return (FT_ERR_SUCCESS);
}

int32_t ft_transform_tree::set_parent(ft_transform_handle handle, ft_transform_handle parent) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_transform_tree::set_parent");
    if (!this->contains(handle))
        return (FT_ERR_NOT_FOUND);
    if ((parent.index != 0U || parent.generation != 0U) && !this->contains(parent))
        return (FT_ERR_NOT_FOUND);
    ft_transform_handle ancestor = parent;
    while (ancestor.generation != 0U)
    {
        if (ancestor.index == handle.index)
            return (FT_ERR_INVALID_ARGUMENT);
        ancestor = this->_slots[ancestor.index].parent;
    }
    this->_slots[handle.index].parent = parent;
    return (FT_ERR_SUCCESS);
}

int32_t ft_transform_tree::get_parent(ft_transform_handle handle, ft_transform_handle &parent) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_transform_tree::get_parent");
    if (!this->contains(handle))
        return (FT_ERR_NOT_FOUND);
    parent = this->_slots[handle.index].parent;
    return (FT_ERR_SUCCESS);
}

int32_t ft_transform_tree::get_world(ft_transform_handle handle, ft_transform_world &world) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_transform_tree::get_world");
    if (!this->contains(handle))
        return (FT_ERR_NOT_FOUND);
    ft_transform_world result = {1.0, 0.0, 0.0, 0.0, 1.0, 0.0};
    while (handle.generation != 0U)
    {
        const ft_transform_slot &slot = this->_slots[handle.index];
        const ft_transform_local &local = slot.local;
        const double cosine = std::cos(local.radians);
        const double sine = std::sin(local.radians);
        const double xx = cosine * local.scale_x;
        const double xy = -sine * local.scale_y;
        const double yx = sine * local.scale_x;
        const double yy = cosine * local.scale_y;

        result = {
            xx * result.xx + xy * result.yx,
            xx * result.xy + xy * result.yy,
            xx * result.position_x + xy * result.position_y + local.position_x,
            yx * result.xx + yy * result.yx,
            yx * result.xy + yy * result.yy,
            yx * result.position_x + yy * result.position_y + local.position_y
        };
        if (!std::isfinite(result.xx) || !std::isfinite(result.xy)
            || !std::isfinite(result.yx) || !std::isfinite(result.yy)
            || !std::isfinite(result.position_x) || !std::isfinite(result.position_y))
            return (FT_ERR_OUT_OF_RANGE);
        handle = slot.parent;
    }
    world = result;
    return (FT_ERR_SUCCESS);
}
