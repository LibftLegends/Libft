#include "resource_streaming.hpp"

int32_t asset_request(ft_asset_request &request, ft_resource_provider provider,
    uint64_t id) noexcept
{
    if (!provider.load || !provider.release || !id)
        return (FT_ERR_INVALID_ARGUMENT);
    if (request.stage.load() != FT_ASSET_IDLE)
        return (FT_ERR_INVALID_OPERATION);
    request.id = id;
    request.provider = provider;
    request.payload = nullptr;
    request.stage.store(FT_ASSET_PENDING);
    return (FT_ERR_SUCCESS);
}

ft_bool asset_work(ft_asset_request &request) noexcept
{
    uint32_t pending = FT_ASSET_PENDING;
    if (!request.stage.compare_exchange_strong(pending, FT_ASSET_LOADING))
        return (FT_FALSE);
    const ft_resource_provider &provider = request.provider;
    request.result = provider.load(provider.context, request.id, nullptr, request.payload);
    if (request.result == FT_ERR_SUCCESS && !request.payload)
        request.result = FT_ERR_INVALID_STATE;
    request.stage.store(FT_ASSET_COMPLETE);
    return (FT_TRUE);
}

int32_t asset_collect(ft_asset_request &request, void *&payload) noexcept
{
    if (request.stage.load() != FT_ASSET_COMPLETE || payload)
        return (FT_ERR_INVALID_OPERATION);
    int32_t status = request.result;
    if (status == FT_ERR_SUCCESS)
        payload = request.payload;
    else if (request.payload)
        request.provider.release(request.provider.context, request.payload);
    request.payload = nullptr;
    request.stage.store(FT_ASSET_IDLE);
    return (status);
}

int32_t asset_discard(ft_asset_request &request) noexcept
{
    uint32_t pending = FT_ASSET_PENDING;
    if (request.stage.compare_exchange_strong(pending, FT_ASSET_IDLE))
        return (FT_ERR_SUCCESS);
    if (pending == FT_ASSET_LOADING)
        return (FT_ERR_INVALID_OPERATION);
    if (pending == FT_ASSET_COMPLETE && request.payload)
        request.provider.release(request.provider.context, request.payload);
    request.payload = nullptr;
    request.stage.store(FT_ASSET_IDLE);
    return (FT_ERR_SUCCESS);
}

ft_bool asset_stream_work_one(ft_asset_stream &stream) noexcept
{
    if (!stream.slots || !stream.capacity || stream.capacity > PTRDIFF_MAX / sizeof(ft_asset_slot))
        return (FT_FALSE);
    // Keep only an index hint. A worker can switch streams between calls.
    static thread_local ft_size_t cursor = 0;
    ft_size_t remaining = stream.capacity;
    while (remaining)
    {
        if (cursor >= stream.capacity)
            cursor = 0;
        ft_asset_request &request = stream.slots[cursor++].request;
        if (request.stage.load() == FT_ASSET_PENDING && asset_work(request))
            return (FT_TRUE);
        remaining--;
    }
    return (FT_FALSE);
}

static ft_size_t asset_bucket(const ft_asset_stream &stream, uint64_t id) noexcept
{
    // Mix high bits into the bucket for aligned and region-prefixed IDs.
    id ^= id >> 33;
    id *= 0xff51afd7ed558ccdULL;
    id ^= id >> 33;
    return (id % stream.capacity);
}

static ft_asset_slot *find_slot(const ft_asset_stream &stream, uint64_t id) noexcept
{
    ft_size_t link = stream.slots[asset_bucket(stream, id)].bucket;
    while (link)
    {
        ft_asset_slot &slot = stream.slots[link - 1];
        if (slot.reserved.id == id)
            return (&slot);
        link = slot.next;
    }
    return (nullptr);
}

static void index_slot(ft_asset_stream &stream, ft_asset_slot &slot) noexcept
{
    ft_size_t &head = stream.slots[asset_bucket(stream, slot.reserved.id)].bucket;
    slot.next = head;
    head = static_cast<ft_size_t>(&slot - stream.slots) + 1;
    return ;
}

static void unlink_slot(ft_asset_stream &stream, ft_asset_slot &slot) noexcept
{
    ft_size_t *link = &stream.slots[asset_bucket(stream, slot.reserved.id)].bucket;
    while (*link && &stream.slots[*link - 1] != &slot)
        link = &stream.slots[*link - 1].next;
    *link = slot.next;
    slot.next = 0;
    return ;
}

int32_t asset_stream_borrow(const ft_asset_stream &stream, uint64_t id,
    const void *&payload) noexcept
{
    if (!stream.slots || !stream.capacity || stream.capacity > PTRDIFF_MAX / sizeof(ft_asset_slot) || !id)
        return (FT_ERR_INVALID_ARGUMENT);
    if (stream.updating)
        return (FT_ERR_INVALID_OPERATION);
    const ft_asset_slot *slot = find_slot(stream, id);
    if (!slot || !slot->payload)
        return (FT_ERR_NOT_FOUND);
    payload = slot->payload;
    return (FT_ERR_SUCCESS);
}

static int32_t validate_needs(const ft_asset_stream &stream, const ft_asset_need *needs,
    ft_size_t count) noexcept
{
    if (!stream.slots || !stream.capacity || stream.capacity > PTRDIFF_MAX / sizeof(ft_asset_slot)
        || !stream.provider.load
        || !stream.provider.release || (!needs && count) || stream.used > stream.budget)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > stream.capacity)
        return (FT_ERR_FULL);
    ft_size_t remaining = stream.budget;
    ft_size_t index = 0;
    while (index < stream.capacity)
        stream.slots[index++].scratch_head = 0;
    index = 0;
    while (index < count)
    {
        const ft_asset_need &need = needs[index];
        const ft_asset_slot *slot = find_slot(stream, need.id);
        if (!need.id || !need.bytes || (slot && slot->reserved.bytes != need.bytes))
            return (FT_ERR_INVALID_ARGUMENT);
        if (need.bytes > remaining)
            return (FT_ERR_FULL);
        remaining -= need.bytes;
        ft_size_t &head = stream.slots[asset_bucket(stream, need.id)].scratch_head;
        ft_size_t link = head;
        while (link)
        {
            if (needs[link - 1].id == need.id)
                return (FT_ERR_ALREADY_EXISTS);
            link = stream.slots[link - 1].scratch_next;
        }
        stream.slots[index].scratch_next = head;
        head = index + 1;
        index++;
    }
    return (FT_ERR_SUCCESS);
}

static void clear_slot(ft_asset_stream &stream, ft_asset_slot &slot) noexcept
{
    if (slot.payload)
        stream.provider.release(stream.provider.context, slot.payload);
    slot.payload = nullptr;
    unlink_slot(stream, slot);
    stream.used -= slot.reserved.bytes;
    slot.reserved = {};
    slot.wanted = FT_FALSE;
    return ;
}

// Validation has finished. Reuse its scratch fields as an empty-slot stack
// and a min-heap of eviction candidates. Never move a live request.
struct asset_candidates
{
    ft_size_t empty;
    ft_size_t count;
};

static ft_bool older_slot(const ft_asset_stream &stream, ft_size_t left, ft_size_t right) noexcept
{
    if (stream.slots[left].last_used == stream.slots[right].last_used)
        return (left < right);
    return (stream.slots[left].last_used < stream.slots[right].last_used);
}

static void sift_candidate(ft_asset_stream &stream, ft_size_t root, ft_size_t count) noexcept
{
    ft_asset_slot *slots = stream.slots;
    ft_size_t value = slots[root].scratch_head;
    while (root < count / 2)
    {
        ft_size_t child = root * 2 + 1;
        if (child + 1 < count && older_slot(stream, slots[child + 1].scratch_head,
                slots[child].scratch_head))
            child++;
        if (!older_slot(stream, slots[child].scratch_head, value))
            break ;
        slots[root].scratch_head = slots[child].scratch_head;
        root = child;
    }
    slots[root].scratch_head = value;
    return ;
}

static void prepare_candidates(ft_asset_stream &stream, asset_candidates &available) noexcept
{
    ft_size_t index = 0;
    while (index < stream.capacity)
    {
        ft_asset_slot &slot = stream.slots[index];
        if (!slot.reserved.id)
        {
            slot.scratch_next = available.empty;
            available.empty = index + 1;
        }
        else if (!slot.wanted && slot.payload)
            stream.slots[available.count++].scratch_head = index;
        index++;
    }
    index = available.count / 2;
    while (index)
    {
        index--;
        sift_candidate(stream, index, available.count);
    }
    return ;
}

static ft_asset_slot *reserve_slot(ft_asset_stream &stream, asset_candidates &available,
    ft_size_t bytes) noexcept
{
    while (!available.empty || bytes > stream.budget - stream.used)
    {
        if (!available.count)
            return (nullptr);
        ft_size_t index = stream.slots[0].scratch_head;
        available.count--;
        if (available.count)
        {
            stream.slots[0].scratch_head = stream.slots[available.count].scratch_head;
            sift_candidate(stream, 0, available.count);
        }
        ft_asset_slot &evicted = stream.slots[index];
        clear_slot(stream, evicted);
        evicted.scratch_next = available.empty;
        available.empty = index + 1;
    }
    ft_asset_slot &slot = stream.slots[available.empty - 1];
    available.empty = slot.scratch_next;
    return (&slot);
}

static int32_t reconcile_assets(ft_asset_stream &stream, const ft_asset_need *needs,
    ft_size_t count, ft_size_t starts, ft_bool &complete) noexcept
{
    ft_size_t index = 0;
    while (index < stream.capacity)
        stream.slots[index++].wanted = FT_FALSE;
    index = 0;
    while (index < count)
    {
        ft_asset_slot *slot = find_slot(stream, needs[index++].id);
        if (slot)
        {
            slot->wanted = FT_TRUE;
            slot->last_used = stream.tick;
        }
    }
    index = 0;
    ft_bool settled = FT_TRUE;
    while (index < stream.capacity)
    {
        ft_asset_slot &slot = stream.slots[index++];
        if (!slot.reserved.id)
            continue;
        if (!slot.wanted && (!count || !slot.payload))
        {
            if (asset_discard(slot.request) == FT_ERR_SUCCESS)
                clear_slot(stream, slot);
            else
                settled = FT_FALSE;
        }
        else if (slot.wanted && slot.request.stage.load() == FT_ASSET_COMPLETE)
        {
            int32_t status = asset_collect(slot.request, slot.payload);
            if (status != FT_ERR_SUCCESS)
            {
                clear_slot(stream, slot);
                return (status);
            }
        }
    }
    asset_candidates available{};
    ft_bool prepared = FT_FALSE;
    index = 0;
    while (index < count)
    {
        const ft_asset_need &need = needs[index++];
        ft_asset_slot *slot = find_slot(stream, need.id);
        if (slot && slot->payload)
            continue;
        settled = FT_FALSE;
        if (slot || !starts)
            continue;
        if (!prepared)
        {
            prepare_candidates(stream, available);
            prepared = FT_TRUE;
        }
        slot = reserve_slot(stream, available, need.bytes);
        if (!slot)
            continue;
        int32_t status = asset_request(slot->request, stream.provider, need.id);
        if (status != FT_ERR_SUCCESS)
            return (status);
        slot->reserved = need;
        index_slot(stream, *slot);
        slot->wanted = FT_TRUE;
        slot->last_used = stream.tick;
        stream.used += need.bytes;
        starts--;
    }
    complete = settled;
    return (FT_ERR_SUCCESS);
}

int32_t asset_stream_step(ft_asset_stream &stream, const ft_asset_need *needs,
    ft_size_t count, ft_size_t starts, ft_bool &complete) noexcept
{
    if (stream.updating)
        return (FT_ERR_INVALID_OPERATION);
    complete = FT_FALSE;
    int32_t status = validate_needs(stream, needs, count);
    if (status != FT_ERR_SUCCESS)
        return (status);
    stream.updating = FT_TRUE;
    stream.tick++;
    status = reconcile_assets(stream, needs, count, starts, complete);
    stream.updating = FT_FALSE;
    return (status);
}
