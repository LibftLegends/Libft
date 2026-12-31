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
    // The bucket belongs to the table position and survives slot reuse.
    ft_transform_slot *bucket;
    ft_transform_slot *next;
    ft_transform_slot *first_child;
    ft_transform_slot *sibling;
    ft_transform_slot **incoming;
};

// Generations span independent trees and repeated initialization at the same address.
#ifdef LIBFT_TEST_BUILD
// Exercise exhaustion without rewinding the process-wide handle counter.
thread_local std::atomic<uint64_t> *ft_transform_generation_for_test = nullptr;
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

static uint64_t next_generation() noexcept
{
    static std::atomic<uint64_t> counter{0U};

#ifdef LIBFT_TEST_BUILD
    if (ft_transform_generation_for_test != nullptr)
        // A stale zero snapshot forces compare_exchange to refresh its expected value.
        return (reserve_generation(*ft_transform_generation_for_test, 0U));
#endif
    return (reserve_generation(counter, counter.load(std::memory_order_relaxed)));
}

ft_transform_tree::ft_transform_tree() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _slots(ft_nullptr), _capacity(0U),
      _free(ft_nullptr)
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
    if (capacity > PTRDIFF_MAX / sizeof(ft_transform_slot))
        return (FT_ERR_OUT_OF_RANGE);
    void *storage = cma_malloc(capacity * sizeof(ft_transform_slot));
    if (storage == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    this->_slots = new (storage) ft_transform_slot[capacity]{};
    this->_capacity = capacity;
    this->_free = this->_slots;
    ft_size_t index = 1U;

    while (index < capacity)
    {
        this->_slots[index - 1U].next = this->_slots + index;
        ++index;
    }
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
    this->_free = ft_nullptr;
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
    this->_free = other._free;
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

// Return the link to the matching slot, or the empty link at the end.
ft_transform_slot **ft_transform_tree::lookup(uint64_t stable_id) const noexcept
{
    const uint64_t mixed = stable_id * 0x9E3779B97F4A7C15ULL;
    const ft_size_t bucket = (mixed ^ (mixed >> 32U)) % this->_capacity;
    ft_transform_slot **link = &this->_slots[bucket].bucket;

    while (*link != ft_nullptr && (*link)->stable_id != stable_id)
        link = &(*link)->next;
    return (link);
}

int32_t ft_transform_tree::create(uint64_t stable_id, ft_transform_handle &handle) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_transform_tree::create");
    if (stable_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_transform_slot **link = this->lookup(stable_id);

    if (*link != ft_nullptr)
        return (FT_ERR_ALREADY_EXISTS);
    if (this->_free == ft_nullptr)
        return (FT_ERR_FULL);
    const uint64_t generation = next_generation();

    if (generation == 0U)
        return (FT_ERR_OUT_OF_RANGE);
    ft_transform_slot *slot = this->_free;

    this->_free = slot->next;
    slot->next = ft_nullptr;
    slot->stable_id = stable_id;
    slot->generation = generation;
    *link = slot;
    handle = {static_cast<ft_size_t>(slot - this->_slots), generation};
    return (FT_ERR_SUCCESS);
}

int32_t ft_transform_tree::find(uint64_t stable_id, ft_transform_handle &handle) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_transform_tree::find");
    if (stable_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_transform_slot *slot = *this->lookup(stable_id);

    if (slot == ft_nullptr)
        return (FT_ERR_NOT_FOUND);
    handle = {static_cast<ft_size_t>(slot - this->_slots), slot->generation};
    return (FT_ERR_SUCCESS);
}

// The incoming link is the parent's first child or the previous sibling's
// next pointer. All links point inside the same fixed allocation.
void ft_transform_tree::detach(ft_transform_slot &slot) noexcept
{
    if (slot.incoming == ft_nullptr)
        return ;
    *slot.incoming = slot.sibling;
    if (slot.sibling != ft_nullptr)
        slot.sibling->incoming = slot.incoming;
    slot.incoming = ft_nullptr;
    slot.sibling = ft_nullptr;
    slot.parent = {};
    return ;
}

int32_t ft_transform_tree::remove(ft_transform_handle handle) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_transform_tree::remove");
    if (!this->contains(handle))
        return (FT_ERR_NOT_FOUND);
    ft_transform_slot &slot = this->_slots[handle.index];

    this->detach(slot);
    while (slot.first_child != ft_nullptr)
        this->detach(*slot.first_child);
    *this->lookup(slot.stable_id) = slot.next;
    slot.stable_id = 0U;
    slot.generation = 0U;
    slot.local = {};
    slot.next = this->_free;
    this->_free = &slot;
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
        || !std::isfinite(local.scale_y) || !std::isfinite(local.position_z)
        || !std::isfinite(local.radians_x) || !std::isfinite(local.radians_y)
        || !std::isfinite(local.scale_z))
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
    ft_transform_slot &slot = this->_slots[handle.index];

    this->detach(slot);
    if (parent.generation != 0U)
    {
        ft_transform_slot &owner = this->_slots[parent.index];

        slot.parent = parent;
        slot.incoming = &owner.first_child;
        slot.sibling = owner.first_child;
        if (slot.sibling != ft_nullptr)
            slot.sibling->incoming = &slot.sibling;
        owner.first_child = &slot;
    }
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

// Scale the columns of Rz * Ry * Rx. Keep the planar case free of
// trigonometric calls for the two unused axes.
static ft_transform_world local_matrix(const ft_transform_local &local) noexcept
{
    const double cosine_z = std::cos(local.radians);
    const double sine_z = std::sin(local.radians);
    ft_transform_world matrix = {};

    matrix.position_x = local.position_x;
    matrix.position_y = local.position_y;
    matrix.position_z = local.position_z;
    if (std::fpclassify(local.radians_x) == FP_ZERO && std::fpclassify(local.radians_y) == FP_ZERO)
    {
        matrix.xx = cosine_z * local.scale_x;
        matrix.xy = -sine_z * local.scale_y;
        matrix.yx = sine_z * local.scale_x;
        matrix.yy = cosine_z * local.scale_y;
        matrix.zz = local.scale_z;
        return (matrix);
    }
    const double cosine_x = std::cos(local.radians_x);
    const double sine_x = std::sin(local.radians_x);
    const double cosine_y = std::cos(local.radians_y);
    const double sine_y = std::sin(local.radians_y);

    matrix.xx = cosine_z * cosine_y * local.scale_x;
    matrix.yx = sine_z * cosine_y * local.scale_x;
    matrix.zx = -sine_y * local.scale_x;
    matrix.xy = (cosine_z * sine_y * sine_x - sine_z * cosine_x) * local.scale_y;
    matrix.yy = (sine_z * sine_y * sine_x + cosine_z * cosine_x) * local.scale_y;
    matrix.zy = cosine_y * sine_x * local.scale_y;
    matrix.xz = (cosine_z * sine_y * cosine_x + sine_z * sine_x) * local.scale_z;
    matrix.yz = (sine_z * sine_y * cosine_x - cosine_z * sine_x) * local.scale_z;
    matrix.zz = cosine_y * cosine_x * local.scale_z;
    return (matrix);
}

static ft_transform_world compose(const ft_transform_world &parent,
    const ft_transform_world &child) noexcept
{
    ft_transform_world result = {};

    result.xx = parent.xx * child.xx + parent.xy * child.yx + parent.xz * child.zx;
    result.xy = parent.xx * child.xy + parent.xy * child.yy + parent.xz * child.zy;
    result.xz = parent.xx * child.xz + parent.xy * child.yz + parent.xz * child.zz;
    result.yx = parent.yx * child.xx + parent.yy * child.yx + parent.yz * child.zx;
    result.yy = parent.yx * child.xy + parent.yy * child.yy + parent.yz * child.zy;
    result.yz = parent.yx * child.xz + parent.yy * child.yz + parent.yz * child.zz;
    result.zx = parent.zx * child.xx + parent.zy * child.yx + parent.zz * child.zx;
    result.zy = parent.zx * child.xy + parent.zy * child.yy + parent.zz * child.zy;
    result.zz = parent.zx * child.xz + parent.zy * child.yz + parent.zz * child.zz;
    result.position_x = parent.xx * child.position_x + parent.xy * child.position_y
        + parent.xz * child.position_z + parent.position_x;
    result.position_y = parent.yx * child.position_x + parent.yy * child.position_y
        + parent.yz * child.position_z + parent.position_y;
    result.position_z = parent.zx * child.position_x + parent.zy * child.position_y
        + parent.zz * child.position_z + parent.position_z;
    return (result);
}

static ft_bool finite_matrix(const ft_transform_world &matrix) noexcept
{
    return (std::isfinite(matrix.xx) && std::isfinite(matrix.xy) && std::isfinite(matrix.xz)
        && std::isfinite(matrix.yx) && std::isfinite(matrix.yy) && std::isfinite(matrix.yz)
        && std::isfinite(matrix.zx) && std::isfinite(matrix.zy) && std::isfinite(matrix.zz)
        && std::isfinite(matrix.position_x) && std::isfinite(matrix.position_y)
        && std::isfinite(matrix.position_z));
}

int32_t ft_transform_tree::get_world(ft_transform_handle handle, ft_transform_world &world) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_transform_tree::get_world");
    if (!this->contains(handle))
        return (FT_ERR_NOT_FOUND);
    ft_transform_world result = local_matrix(this->_slots[handle.index].local);

    while (FT_TRUE)
    {
        if (!finite_matrix(result))
            return (FT_ERR_OUT_OF_RANGE);
        handle = this->_slots[handle.index].parent;
        if (handle.generation == 0U)
            break ;
        result = compose(local_matrix(this->_slots[handle.index].local), result);
    }
    world = result;
    return (FT_ERR_SUCCESS);
}
