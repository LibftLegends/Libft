#include "entity_streaming.hpp"

static ft_bool contains_axis(int32_t value, int32_t center, int32_t radius, int32_t lead) noexcept
{
    int64_t delta = static_cast<int64_t>(value) - center;
    if (lead < 0)
        return (delta >= lead - static_cast<int64_t>(radius) && delta <= radius);
    return (delta >= -radius && delta <= static_cast<int64_t>(radius) + lead);
}

static ft_bool contains_actor(const ft_region_window &target, const ft_region_key &key) noexcept
{
    return (contains_axis(key.x, target.center.x, target.radius.x, target.ahead.x)
        && contains_axis(key.y, target.center.y, target.radius.y, target.ahead.y)
        && contains_axis(key.z, target.center.z, target.radius.z, target.ahead.z));
}

static ft_size_t region_bucket(const ft_region_key &key, ft_size_t count) noexcept
{
    uint64_t hash = static_cast<uint32_t>(key.x) * 73856093ULL;
    hash ^= static_cast<uint32_t>(key.y) * 19349663ULL;
    hash ^= static_cast<uint32_t>(key.z) * 83492791ULL;
    return (hash % count);
}

static ft_size_t id_bucket(uint64_t id, ft_size_t count) noexcept
{
    uint64_t hash = id * 0x9e3779b97f4a7c15ULL;
    return ((hash ^ (hash >> 32)) % count);
}

static ft_bool overlaps(const void *first, ft_size_t first_size,
    const void *second, ft_size_t second_size) noexcept
{
    if (!first_size || !second_size)
        return (FT_FALSE);
    const uintptr_t left = reinterpret_cast<uintptr_t>(first);
    const uintptr_t right = reinterpret_cast<uintptr_t>(second);
    if (left < right)
        return (right - left < first_size);
    return (left - right < second_size);
}

static ft_bool overlaps_roster(const ft_actor_set &set, const void *data, ft_size_t size) noexcept
{
    return (overlaps(&set, sizeof(set), data, size)
        || overlaps(set.actors, set.count * sizeof(ft_world_actor), data, size));
}

static ft_bool valid_roster(const ft_actor_set &set) noexcept
{
    return ((!set.count || set.actors) && set.count <= UINTPTR_MAX / sizeof(ft_world_actor)
        && set.count <= UINTPTR_MAX / sizeof(ft_actor_link)
        && !overlaps(&set, sizeof(set), set.actors, set.count * sizeof(ft_world_actor)));
}

int32_t actor_find(const ft_actor_set &set, uint64_t id, ft_size_t &index) noexcept
{
    if (!id || !valid_roster(set) || overlaps_roster(set, &index, sizeof(index))
        || (set.links && overlaps(set.links, set.count * sizeof(ft_actor_link),
                &index, sizeof(index))))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t current = 0;
    if (set.links && set.count)
        current = set.links[id_bucket(id, set.count)].id_head;
    while (current < set.count)
    {
        if (set.actors[current].id == id)
        {
            index = current;
            return (FT_ERR_SUCCESS);
        }
        if (set.links)
            current = set.links[current].id_next;
        else
            current++;
    }
    return (FT_ERR_NOT_FOUND);
}

static void link_region(ft_actor_set &set, ft_size_t index) noexcept
{
    ft_actor_link &bucket = set.links[region_bucket(set.actors[index].region, set.count)];
    set.links[index].region_next = bucket.region_head;
    bucket.region_head = index;
    return ;
}

int32_t actor_index(ft_actor_set &set, ft_actor_link *links, ft_size_t capacity) noexcept
{
    if (!valid_roster(set) || (!links && capacity))
        return (FT_ERR_INVALID_ARGUMENT);
    if (links && capacity < set.count)
        return (FT_ERR_FULL);
    if (links && overlaps_roster(set, links, set.count * sizeof(ft_actor_link)))
        return (FT_ERR_INVALID_ARGUMENT);
    set.links = nullptr;
    set.active_count = 0;
    if (!links)
        return (FT_ERR_SUCCESS);
    ft_actor_set staged = set;
    staged.links = links;
    ft_size_t index = 0;
    while (index < set.count)
    {
        links[index].id_head = set.count;
        links[index++].region_head = set.count;
    }
    while (index)
    {
        index--;
        const ft_world_actor &actor = set.actors[index];
        if (!actor.id || actor.active > 1)
            return (FT_ERR_INVALID_ARGUMENT);
        ft_size_t existing = 0;
        if (actor_find(staged, actor.id, existing) == FT_ERR_SUCCESS)
            return (FT_ERR_ALREADY_EXISTS);
        ft_actor_link &bucket = links[id_bucket(actor.id, set.count)];
        links[index].id_next = bucket.id_head;
        bucket.id_head = index;
        link_region(staged, index);
        if (actor.active)
            links[staged.active_count++].active_index = index;
    }
    set = staged;
    return (FT_ERR_SUCCESS);
}

int32_t actor_relocate(ft_actor_set &set, uint64_t id, const ft_region_key &region) noexcept
{
    ft_size_t index = 0;
    int32_t status = actor_find(set, id, index);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_world_actor &actor = set.actors[index];
    if (set.links)
    {
        ft_size_t *current = &set.links[region_bucket(actor.region, set.count)].region_head;
        while (*current < set.count && *current != index)
            current = &set.links[*current].region_next;
        if (*current != index)
            return (FT_ERR_INVALID_STATE);
        *current = set.links[index].region_next;
    }
    actor.region = region;
    if (set.links)
        link_region(set, index);
    return (FT_ERR_SUCCESS);
}

static int32_t transfer_actor(ft_actor_set &set, ft_world_actor &actor,
    ft_world_journal &journal, ft_bool restore) noexcept
{
    uint64_t state = actor.state;
    int32_t status = world_read(journal, actor.id, 0, state);
    if (status != FT_ERR_SUCCESS && status != FT_ERR_NOT_FOUND)
        return (status);
    if (restore)
        status = set.spawn(set.context, actor, state);
    else
    {
        if (status == FT_ERR_NOT_FOUND && journal.count == journal.capacity)
            return (FT_ERR_FULL);
        state = actor.state;
        status = set.retire(set.context, actor, state);
        if (status == FT_ERR_SUCCESS)
            status = world_write(journal, {actor.id, 0, state});
    }
    if (status != FT_ERR_SUCCESS)
        return (status);
    actor.state = state;
    actor.active = restore;
    return (FT_ERR_SUCCESS);
}

static int32_t restore_residents(ft_actor_set &set, const ft_region_pool &pool,
    const ft_region_window *target, ft_world_journal &journal) noexcept
{
    if (!target || !set.count)
        return (FT_ERR_SUCCESS);
    ft_size_t slot = 0;
    while (slot < pool.capacity)
    {
        const ft_region_slot &resident = pool.slots[slot++];
        if (resident.phase.load() != FT_REGION_RESIDENT || !contains_actor(*target, resident.key))
            continue;
        ft_size_t index = set.links[region_bucket(resident.key, set.count)].region_head;
        while (index < set.count)
        {
            ft_world_actor &actor = set.actors[index];
            if (!actor.active && actor.region.x == resident.key.x
                && actor.region.y == resident.key.y && actor.region.z == resident.key.z)
            {
                if (set.active_count >= set.count)
                    return (FT_ERR_INVALID_STATE);
                int32_t status = transfer_actor(set, actor, journal, FT_TRUE);
                if (status != FT_ERR_SUCCESS)
                    return (status);
                set.links[set.active_count++].active_index = index;
            }
            index = set.links[index].region_next;
        }
    }
    return (FT_ERR_SUCCESS);
}

int32_t actor_sync(ft_actor_set &set, const ft_region_pool &pool,
    const ft_region_window *target, ft_world_journal &journal, ft_bool restore) noexcept
{
    if (!valid_roster(set) || (set.links && set.active_count > set.count)
        || !set.spawn || !set.retire || !pool.capacity
        || !pool.slots || !journal.entries || journal.count > journal.capacity
        || journal.capacity > (UINT64_MAX - 24) / 24 || restore > 1)
        return (FT_ERR_INVALID_ARGUMENT);
    if (target && (target->radius.x < 0 || target->radius.y < 0 || target->radius.z < 0))
        return (FT_ERR_INVALID_ARGUMENT);
    if (set.links && restore)
        return (restore_residents(set, pool, target, journal));
    ft_size_t index = 0;
    ft_size_t limit = set.count;
    if (set.links)
        limit = set.active_count;
    while (index < limit)
    {
        ft_size_t position = index;
        if (set.links)
            position = set.links[index].active_index;
        if (position >= set.count)
            return (FT_ERR_INVALID_STATE);
        ft_world_actor &actor = set.actors[position];
        if (!actor.id || actor.active > 1)
            return (FT_ERR_INVALID_ARGUMENT);
        ft_size_t slot = 0;
        ft_bool wanted = target && contains_actor(*target, actor.region)
            && stream_find(pool, actor.region, slot) == FT_ERR_SUCCESS;
        if (actor.active != wanted && wanted == restore)
        {
            int32_t status = transfer_actor(set, actor, journal, restore);
            if (status != FT_ERR_SUCCESS)
                return (status);
            if (set.links)
            {
                set.active_count--;
                set.links[index].active_index = set.links[set.active_count].active_index;
                limit--;
                continue;
            }
        }
        index++;
    }
    return (FT_ERR_SUCCESS);
}
