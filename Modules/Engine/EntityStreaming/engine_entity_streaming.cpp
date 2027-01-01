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

int32_t actor_sync(ft_actor_set &set, const ft_region_pool &pool,
    const ft_region_window *target, ft_world_journal &journal, ft_bool restore) noexcept
{
    if ((!set.actors && set.count) || !set.spawn || !set.retire || !pool.capacity
        || !pool.slots || !journal.entries || journal.count > journal.capacity
        || journal.capacity > (UINT64_MAX - 24) / 24 || restore > 1)
        return (FT_ERR_INVALID_ARGUMENT);
    if (target && (target->radius.x < 0 || target->radius.y < 0 || target->radius.z < 0))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    while (index < set.count)
    {
        ft_world_actor &actor = set.actors[index++];
        if (!actor.id || actor.active > 1)
            return (FT_ERR_INVALID_ARGUMENT);
        ft_size_t slot = 0;
        ft_bool wanted = target && contains_actor(*target, actor.region)
            && stream_find(pool, actor.region, slot) == FT_ERR_SUCCESS;
        if (actor.active == wanted || wanted != restore)
            continue;
        uint64_t state = actor.state;
        int32_t status = world_read(journal, actor.id, 0, state);
        if (wanted)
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
        actor.active = wanted;
    }
    return (FT_ERR_SUCCESS);
}
