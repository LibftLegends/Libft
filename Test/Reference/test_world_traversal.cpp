#include "../../Modules/Engine/World/world.hpp"
#include <chrono>
#include <cstdio>

struct traversal_counts
{
    uint64_t loads;
    uint64_t releases;
    uint64_t live;
    uint64_t actions;
};

static int32_t load_cell(void *context, ft_size_t, const ft_region_key &) noexcept
{
    static_cast<traversal_counts *>(context)->loads++;
    return (FT_ERR_SUCCESS);
}

static int32_t release_cell(void *context, ft_size_t, const ft_region_key &) noexcept
{
    static_cast<traversal_counts *>(context)->releases++;
    return (FT_ERR_SUCCESS);
}

static int32_t transfer_actor(void *context, const ft_world_actor &actor, uint64_t &value) noexcept
{
    traversal_counts &counts = *static_cast<traversal_counts *>(context);
    if (actor.active)
    {
        counts.live--;
        value++;
    }
    else
        counts.live++;
    return (FT_ERR_SUCCESS);
}

static int32_t tick_task(void *context, uint64_t, uint64_t) noexcept
{
    static_cast<traversal_counts *>(context)->actions++;
    return (FT_ERR_SUCCESS);
}

int main()
{
    traversal_counts counts{};
    ft_region_slot slots[9]{};
    ft_region_pool pool{slots, 9, {&counts, load_cell, nullptr, release_cell, nullptr}};
    ft_world_edit edits[64]{};
    ft_world_journal journal{edits, 64, 0};
    ft_world_actor roster[64]{};
    int32_t index = 0;
    while (index < 64)
    {
        roster[index] = {static_cast<uint64_t>(index + 1), {index, 0, 0}, 0, FT_FALSE};
        index++;
    }
    ft_actor_set actors{roster, 64, &counts, transfer_actor, transfer_actor};
    ft_scheduled_task task{};
    ft_task_queue queue{&task, 1, FT_FALSE};
    ft_world_clock clock{0, 0, 1, 1};
    ft_world_runtime world{pool, journal, actors, queue, clock, {{10,1,1}, {3,0,0}, 20, 2}, 0};
    if (schedule_task(queue, 1, 10, 10, tick_task, &counts, 0))
        return (1);
    ft_bool complete = 0;
    auto begin = std::chrono::steady_clock::now();
    int32_t tick = 0;
    while (tick < 100000)
    {
        int32_t position = tick % 1280;
        int32_t direction = 1;
        if (position >= 640)
        {
            position = 1279 - position;
            direction = -1;
        }
        if (world_step(world, {position,0,0}, {direction,0,0}, 1, 18, 1, complete) || !complete)
            return (2);
        index = 0;
        while (index < 64)
        {
            int32_t distance = (index - position / 10) * direction;
            if (roster[index].active != (distance >= -3 && distance <= 5))
                return (3);
            index++;
        }
        tick++;
    }
    auto elapsed = std::chrono::steady_clock::now() - begin;
    if (world_drain(world, 9, complete) || !complete || counts.live
        || counts.loads != counts.releases || counts.actions != 10000
        || journal.count != 64 || clock.ticks != 100000)
        return (4);
    std::printf("100000 world ticks in %.3f ms, 64 actors, 9 slots, 10000 tasks\n",
        std::chrono::duration<double, std::milli>(elapsed).count());
    return (0);
}
