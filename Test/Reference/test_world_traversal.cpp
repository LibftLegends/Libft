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

static int32_t retry_once(void *context, uint64_t id, uint64_t due) noexcept
{
    uint32_t &attempts = *static_cast<uint32_t *>(context);
    if (id != 2U || due != 1U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (++attempts == 1U)
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
}

static int32_t recover_world(ft_bool indexed)
{
    traversal_counts counts{};
    ft_region_slot slot{};
    ft_region_pool pool{&slot, 1, {&counts, load_cell, nullptr, release_cell, nullptr}};
    ft_world_edit edits[2]{};
    ft_world_journal journal{edits, 2, 0};
    ft_world_actor roster[2]{{1, {}, 0, FT_FALSE}, {2, {1, 0, 0}, 0, FT_FALSE}};
    ft_actor_set actors{roster, 2, &counts, transfer_actor, transfer_actor};
    ft_actor_link actor_links[2]{};
    ft_edit_link edit_links[2]{};
    if (indexed && (actor_index(actors, actor_links, 2) || world_index(journal, edit_links, 2)))
        return (10);
    ft_scheduled_task tasks[2]{};
    ft_task_queue queue{tasks, 2, FT_FALSE};
    ft_world_clock clock{0, 1, 2, 3};
    ft_world_runtime world{pool, journal, actors, queue, clock, {{10,1,1}, {}, 0, 0}, FT_FALSE};
    uint32_t attempts = 0;
    ft_bool complete = FT_FALSE;
    if (schedule_task(queue, 1, 1, 1, tick_task, &counts, FT_FALSE)
        || schedule_task(queue, 2, 1, 0, retry_once, &attempts, FT_TRUE))
        return (11);
    // Region settlement and the clock commit before the background result arrives.
    if (world_step(world, {}, {}, 1, 1, 2, complete) || !complete || attempts
        || counts.actions != 1U || clock.ticks != 1U || clock.remainder || !roster[0].active)
        return (12);
    if (!schedule_work_one(queue) || attempts != 1U)
        return (13);
    const ft_region_key destination{10, 0, 0};
    uint64_t saved = 0;
    // A zero job budget still collects errors after the actors have moved.
    if (world_step(world, destination, {}, 2, 2, 0, complete) != FT_ERR_IO
        || complete || clock.ticks != 1U || clock.remainder || counts.actions != 1U
        || roster[0].active || !roster[1].active || counts.live != 1U
        || world_read(journal, 1, 0, saved) || saved != 1U)
        return (14);
    if (world_step(world, destination, {}, 2, 0, 2, complete) || !complete
        || clock.ticks != 2U || clock.remainder != 1U || counts.actions != 2U
        || counts.loads != 2U || counts.releases != 1U || !schedule_work_one(queue)
        || attempts != 2U || schedule_work_one(queue))
        return (15);
    // Draining terrain leaves completed jobs available for explicit collection.
    if (world_drain(world, 1, complete) || !complete || counts.live || counts.releases != 2U
        || clock.ticks != 2U || clock.remainder != 1U || journal.count != 2U
        || world_read(journal, 1, 0, saved) || saved != 1U
        || world_read(journal, 2, 0, saved) || saved != 1U)
        return (16);
    if (schedule_task(queue, 2, 3, 0, tick_task, &counts, FT_FALSE) != FT_ERR_ALREADY_EXISTS
        || schedule_run(queue, clock.ticks, 0) || schedule_cancel(queue, 2) != FT_ERR_NOT_FOUND
        || schedule_cancel(queue, 1))
        return (17);
    return (0);
}

static int32_t traverse(ft_bool indexed, uint64_t (&saved)[64])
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
    ft_actor_link actor_links[64]{};
    ft_edit_link edit_links[64]{};
    if (indexed && (actor_index(actors, actor_links, 64) || world_index(journal, edit_links, 64)))
        return (5);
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
    index = 0;
    while (index < 64)
    {
        uint64_t value = 0;
        if (world_read(journal, roster[index].id, 0, value) || !value)
            return (6);
        if (indexed && saved[index] != value)
            return (7);
        saved[index++] = value;
    }
    std::printf("Indexed %u, 100000 world ticks in %.3f ms, 64 actors, 9 slots, 10000 tasks\n",
        static_cast<uint32_t>(indexed),
        std::chrono::duration<double, std::milli>(elapsed).count());
    return (0);
}

int main()
{
    uint64_t saved[64]{};
    int32_t status = recover_world(FT_FALSE);
    if (!status)
        status = recover_world(FT_TRUE);
    if (!status)
        status = traverse(FT_FALSE, saved);
    if (status)
        return (status);
    return (traverse(FT_TRUE, saved));
}
