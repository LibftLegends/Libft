#include "streaming.hpp"

struct stream_box
{
    ft_region_key low;
    ft_region_key high;
    ft_size_t count;
};

static ft_bool in_box(const stream_box &box, const ft_region_key &key) noexcept
{
    return (box.count && key.x >= box.low.x && key.x <= box.high.x
        && key.y >= box.low.y && key.y <= box.high.y
        && key.z >= box.low.z && key.z <= box.high.z);
}

static int32_t bounds(int32_t center, int32_t radius, int32_t lead,
    int32_t &low, int32_t &high, ft_size_t &count) noexcept
{
    if (radius < 0)
        return (FT_ERR_INVALID_ARGUMENT);
    int64_t first = static_cast<int64_t>(center) - radius;
    int64_t last = static_cast<int64_t>(center) + radius;
    if (lead < 0)
        first += lead;
    else
        last += lead;
    if (first < INT32_MIN || last > INT32_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    const ft_size_t width = static_cast<ft_size_t>(last - first + 1);
    if (count > UINT64_MAX / width)
        return (FT_ERR_OUT_OF_RANGE);
    low = static_cast<int32_t>(first);
    high = static_cast<int32_t>(last);
    count *= width;
    return (FT_ERR_SUCCESS);
}

static int32_t measure(const ft_region_window &target, stream_box &box) noexcept
{
    box.count = 1U;
    int32_t status = bounds(target.center.x, target.radius.x, target.ahead.x,
        box.low.x, box.high.x, box.count);
    if (status == FT_ERR_SUCCESS)
        status = bounds(target.center.y, target.radius.y, target.ahead.y,
            box.low.y, box.high.y, box.count);
    if (status == FT_ERR_SUCCESS)
        status = bounds(target.center.z, target.radius.z, target.ahead.z,
            box.low.z, box.high.z, box.count);
    return (status);
}

static ft_bool same_key(const ft_region_key &first, const ft_region_key &second) noexcept
{
    return (first.x == second.x && first.y == second.y && first.z == second.z);
}

int32_t stream_find(const ft_region_pool &pool, const ft_region_key &key,
    ft_size_t &index) noexcept
{
    if (!pool.slots || !pool.capacity)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t current = 0U;
    while (current < pool.capacity)
    {
        const ft_region_slot &slot = pool.slots[current];
        if (slot.phase.load() == FT_REGION_RESIDENT && same_key(slot.key, key))
        {
            index = current;
            return (FT_ERR_SUCCESS);
        }
        current++;
    }
    return (FT_ERR_NOT_FOUND);
}

int32_t stream_mark_dirty(ft_region_pool &pool, const ft_region_key &key) noexcept
{
    ft_size_t index;
    int32_t status = stream_find(pool, key, index);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (!pool.provider.save)
        return (FT_ERR_INVALID_OPERATION);
    pool.slots[index].dirty = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

static int32_t save_slot(ft_region_pool &pool, ft_size_t index) noexcept
{
    ft_region_slot &slot = pool.slots[index];
    if (!pool.provider.save)
        return (FT_ERR_INVALID_OPERATION);
    int32_t status = pool.provider.save(pool.provider.context, index, slot.key);
    if (status == FT_ERR_SUCCESS)
        slot.dirty = FT_FALSE;
    return (status);
}

int32_t stream_flush(ft_region_pool &pool, ft_size_t budget, ft_bool &complete) noexcept
{
    if (!pool.slots || !pool.capacity)
        return (FT_ERR_INVALID_ARGUMENT);
    complete = FT_FALSE;
    ft_size_t index = 0U;
    while (index < pool.capacity)
    {
        ft_region_slot &slot = pool.slots[index];
        if (slot.phase.load() == FT_REGION_RESIDENT && slot.dirty)
        {
            if (!budget)
                return (FT_ERR_SUCCESS);
            int32_t status = save_slot(pool, index);
            if (status != FT_ERR_SUCCESS)
                return (status);
            budget--;
        }
        index++;
    }
    complete = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

ft_bool stream_work_one(ft_region_pool &pool) noexcept
{
    if (!pool.slots || !pool.provider.load || !pool.provider.wake)
        return (FT_FALSE);
    ft_size_t index = 0U;
    while (index < pool.capacity)
    {
        ft_region_slot &slot = pool.slots[index];
        uint32_t expected = FT_REGION_QUEUED;
        // The claim synchronizes with dispatch. Skip writes to idle slots.
        if (slot.phase.load(std::memory_order_relaxed) == FT_REGION_QUEUED
            && slot.phase.compare_exchange_strong(expected, FT_REGION_LOADING))
        {
            slot.result = pool.provider.load(pool.provider.context, index, slot.key);
            slot.phase.store(FT_REGION_FINISHED);
            return (FT_TRUE);
        }
        index++;
    }
    return (FT_FALSE);
}

// Owner thread only. A worker holding LOADING always retains exclusive use
// of the slot until its result is published, even if the player teleports.
static int32_t reconcile(ft_region_pool &pool, ft_size_t index,
    const stream_box &target, ft_size_t &budget) noexcept
{
    ft_region_slot &slot = pool.slots[index];
    uint32_t phase = slot.phase.load();
    if (phase == FT_REGION_FINISHED)
    {
        if (slot.result != FT_ERR_SUCCESS)
        {
            slot.phase.store(FT_REGION_EMPTY);
            return (slot.result);
        }
        slot.phase.store(FT_REGION_RESIDENT);
        phase = FT_REGION_RESIDENT;
    }
    if (phase == FT_REGION_EMPTY || in_box(target, slot.key))
        return (FT_ERR_SUCCESS);
    if (phase == FT_REGION_QUEUED)
        slot.phase.compare_exchange_strong(phase, FT_REGION_EMPTY);
    if (phase != FT_REGION_RESIDENT || !budget)
        return (FT_ERR_SUCCESS);
    if (slot.dirty)
    {
        int32_t status = save_slot(pool, index);
        if (status != FT_ERR_SUCCESS)
            return (status);
        budget--;
        if (!budget)
            return (FT_ERR_SUCCESS);
    }
    budget--;
    int32_t status = pool.provider.unload(pool.provider.context, index, slot.key);
    if (status == FT_ERR_SUCCESS)
        slot.phase.store(FT_REGION_EMPTY);
    return (status);
}

static int32_t request(ft_region_pool &pool, const ft_region_key &key,
    ft_size_t &budget, ft_size_t &free_count) noexcept
{
    ft_size_t index = 0U;
    ft_size_t available = pool.capacity;
    while (index < pool.capacity)
    {
        ft_region_slot &slot = pool.slots[index];
        if (slot.phase.load() == FT_REGION_EMPTY)
        {
            if (available == pool.capacity)
                available = index;
        }
        else if (same_key(slot.key, key))
            return (FT_ERR_SUCCESS);
        index++;
    }
    ft_region_slot &slot = pool.slots[available];
    slot.key = key;
    slot.dirty = FT_FALSE;
    budget--;
    free_count--;
    if (pool.provider.wake)
    {
        slot.phase.store(FT_REGION_QUEUED);
        pool.provider.wake(pool.provider.context);
        return (FT_ERR_SUCCESS);
    }
    int32_t status = pool.provider.load(pool.provider.context, available, slot.key);
    if (status == FT_ERR_SUCCESS)
        slot.phase.store(FT_REGION_RESIDENT);
    return (status);
}

static int32_t fill_box(ft_region_pool &pool, const stream_box &box,
    const stream_box &skip, ft_size_t &budget, ft_size_t &free_count) noexcept
{
    ft_region_key key = box.low;
    while (budget && free_count)
    {
        if (!in_box(skip, key))
        {
            int32_t status = request(pool, key, budget, free_count);
            if (status != FT_ERR_SUCCESS)
                return (status);
        }
        if (key.x < box.high.x)
            key.x++;
        else
        {
            key.x = box.low.x;
            if (key.y < box.high.y)
                key.y++;
            else
            {
                key.y = box.low.y;
                if (key.z == box.high.z)
                    break ;
                key.z++;
            }
        }
    }
    return (FT_ERR_SUCCESS);
}

int32_t stream_validate_target(const ft_region_pool &pool,
    const ft_region_window *target) noexcept
{
    if (!pool.slots || !pool.capacity || !pool.provider.load || !pool.provider.unload)
        return (FT_ERR_INVALID_ARGUMENT);
    if (!target)
        return (FT_ERR_SUCCESS);
    stream_box wanted{};
    int32_t status = measure(*target, wanted);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (wanted.count > pool.capacity)
        return (FT_ERR_FULL);
    return (FT_ERR_SUCCESS);
}

int32_t stream_step(ft_region_pool &pool, const ft_region_window *target,
    ft_size_t budget, ft_bool &complete) noexcept
{
    if (!pool.slots || !pool.capacity || !pool.provider.load || !pool.provider.unload)
        return (FT_ERR_INVALID_ARGUMENT);
    stream_box wanted{};
    if (target)
    {
        int32_t status = measure(*target, wanted);
        if (status != FT_ERR_SUCCESS)
            return (status);
        if (wanted.count > pool.capacity)
            return (FT_ERR_FULL);
    }
    complete = FT_FALSE;
    ft_size_t index = 0U;
    ft_size_t free_count = 0U;
    ft_size_t present = 0U;
    while (index < pool.capacity)
    {
        int32_t status = reconcile(pool, index, wanted, budget);
        if (status != FT_ERR_SUCCESS)
            return (status);
        ft_region_slot &slot = pool.slots[index];
        if (slot.phase.load() == FT_REGION_EMPTY)
            free_count++;
        else if (in_box(wanted, slot.key))
            present++;
        index++;
    }
    if (target && budget && free_count && present < wanted.count)
    {
        ft_region_window core = *target;
        core.ahead = {};
        stream_box focus{};
        measure(core, focus);
        int32_t status = request(pool, core.center, budget, free_count);
        if (status == FT_ERR_SUCCESS)
            status = fill_box(pool, focus, {core.center, core.center, 1U}, budget, free_count);
        if (status == FT_ERR_SUCCESS && wanted.count != focus.count)
            status = fill_box(pool, wanted, focus, budget, free_count);
        if (status != FT_ERR_SUCCESS)
            return (status);
    }
    index = 0U;
    ft_size_t ready = 0U;
    while (index < pool.capacity)
    {
        ft_region_slot &slot = pool.slots[index];
        if (slot.phase.load() != FT_REGION_EMPTY)
        {
            if (slot.phase.load() != FT_REGION_RESIDENT || !in_box(wanted, slot.key))
                return (FT_ERR_SUCCESS);
            ready++;
        }
        index++;
    }
    complete = (ready == wanted.count);
    return (FT_ERR_SUCCESS);
}
