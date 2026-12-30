#include "trigger.hpp"
#include <algorithm>
#include <cmath>

static ft_bool ordered(const ft_size_t *values, ft_size_t size) noexcept
{
    ft_size_t index = 1U;
    while (index < size)
    {
        if (values[index - 1U] >= values[index])
            return (FT_FALSE);
        ++index;
    }
    return (FT_TRUE);
}

static ft_size_t changes(const ft_physics_trigger &trigger, const ft_size_t *current,
    ft_size_t count, ft_trigger_event *events) noexcept
{
    ft_size_t previous = 0U;
    ft_size_t next = 0U;
    ft_size_t written = 0U;

    while (previous < trigger.count || next < count)
    {
        if (next == count || (previous < trigger.count && trigger.members[previous] < current[next]))
        {
            if (events)
                events[written] = {trigger.members[previous], FT_TRIGGER_LEAVE};
            ++previous;
            ++written;
        }
        else if (previous == trigger.count || current[next] < trigger.members[previous])
        {
            if (events)
                events[written] = {current[next], FT_TRIGGER_ENTER};
            ++next;
            ++written;
        }
        else
        {
            ++previous;
            ++next;
        }
    }
    return (written);
}

static ft_bool overlap(const ft_size_t *first, ft_size_t left, const ft_size_t *second,
    ft_size_t right) noexcept
{
    if (!left || !right)
        return (FT_FALSE);
    const uintptr_t start = reinterpret_cast<uintptr_t>(first);
    const uintptr_t other = reinterpret_cast<uintptr_t>(second);
    if (start <= other)
        return (other - start < left * sizeof(ft_size_t));
    return (start - other < right * sizeof(ft_size_t));
}

int32_t physics_trigger_update(ft_physics_trigger &trigger, const ft_spatial_partition &scene,
    const ft_size_t *ids, ft_size_t *scratch, ft_size_t capacity, ft_trigger_event *events,
    ft_size_t event_capacity, ft_size_t &event_count) noexcept
{
    if ((!trigger.members && trigger.capacity) || (!events && event_capacity)
        || (!scratch && capacity) || trigger.count > trigger.capacity
        || (scene.count && (!ids || !scene.nodes)))
        return (FT_ERR_INVALID_ARGUMENT);
    if (scene.count > PTRDIFF_MAX / sizeof(ft_spatial_node)
        || trigger.capacity > PTRDIFF_MAX / sizeof(ft_size_t)
        || capacity > PTRDIFF_MAX / sizeof(ft_size_t))
        return (FT_ERR_OUT_OF_RANGE);
    if (!ordered(trigger.members, trigger.count) || !ordered(ids, scene.count)
        || overlap(trigger.members, trigger.capacity, scratch, capacity)
        || overlap(ids, scene.count, scratch, capacity)
        || overlap(ids, scene.count, trigger.members, trigger.capacity))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t count = 0U;
    if (trigger.enabled)
    {
        const int32_t status = physics_partition_query(scene, trigger.area, scratch, capacity, count);
        if (status != FT_ERR_SUCCESS)
            return (status);
        if (count > trigger.capacity)
            return (FT_ERR_FULL);
        ft_size_t index = 0U;
        while (index < count)
        {
            if (scratch[index] >= scene.count)
                return (FT_ERR_INVALID_STATE);
            scratch[index] = ids[scratch[index]];
            ++index;
        }
    }
    const ft_size_t required = changes(trigger, scratch, count, nullptr);
    if (required > PTRDIFF_MAX / sizeof(ft_trigger_event))
        return (FT_ERR_OUT_OF_RANGE);
    event_count = required;
    if (required > event_capacity)
        return (FT_ERR_FULL);
    if (required)
        (void)changes(trigger, scratch, count, events);
    if (count)
        std::copy_n(scratch, count, trigger.members);
    trigger.count = count;
    return (FT_ERR_SUCCESS);
}
