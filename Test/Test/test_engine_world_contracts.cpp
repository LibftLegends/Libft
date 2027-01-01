#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/World/world.hpp"

struct runtime_probe
{
    int32_t failure;
    uint32_t loads;
    uint32_t releases;
    uint32_t live;
    uint32_t jobs;
};

static int32_t probe_load(void *context, ft_size_t, const ft_region_key &) noexcept
{
    runtime_probe &probe = *static_cast<runtime_probe *>(context);
    probe.loads++;
    return (probe.failure);
}

static int32_t probe_release(void *context, ft_size_t, const ft_region_key &) noexcept
{
    runtime_probe &probe = *static_cast<runtime_probe *>(context);
    if (probe.live)
        return (FT_ERR_INVALID_OPERATION);
    probe.releases++;
    return (FT_ERR_SUCCESS);
}

static int32_t probe_actor(void *context, const ft_world_actor &actor, uint64_t &state) noexcept
{
    runtime_probe &probe = *static_cast<runtime_probe *>(context);
    if (actor.active)
    {
        probe.live--;
        state++;
    }
    else
        probe.live++;
    return (FT_ERR_SUCCESS);
}

static int32_t probe_job(void *context, uint64_t, uint64_t) noexcept
{
    runtime_probe &probe = *static_cast<runtime_probe *>(context);
    probe.jobs++;
    return (probe.failure);
}

FT_TEST(test_engine_world_journey)
{
    runtime_probe probe{};
    ft_region_slot slot{};
    ft_region_pool pool{&slot, 1, {&probe, probe_load, nullptr, probe_release, nullptr}};
    ft_world_edit edit{};
    ft_world_journal journal{&edit, 1, 0};
    ft_world_actor actor{42, {}, 5, FT_FALSE};
    ft_actor_set actors{&actor, 1, &probe, probe_actor, probe_actor};
    ft_scheduled_task task{};
    ft_task_queue tasks{&task, 1, FT_FALSE};
    ft_world_clock clock{0, 0, 1, 1};
    ft_world_runtime world{pool, journal, actors, tasks, clock, {{10, 10, 1}, {}, 0, 0}, 0};
    ft_bool done = 0;
    world.updating = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, world_step(world, {}, {}, 1, 1, 1, done));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, world_drain(world, 1, done));
    world.updating = 0;
    tasks.dispatching = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_step(world, {}, {}, 1, 1, 1, done));
    tasks.dispatching = 0;
    clock.denominator = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_step(world, {}, {}, 1, 1, 1, done));
    clock.denominator = 1;
    world.grid.extent.x = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_step(world, {}, {}, 1, 1, 1, done));
    world.grid.extent.x = 10;
    actor.id = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_step(world, {}, {}, 1, 1, 1, done));
    actor.id = 42;
    FT_ASSERT_EQ(0U, probe.loads);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_task(tasks, 7, 2, 0, probe_job, &probe, 0));
    probe.failure = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, world_step(world, {}, {}, 1, 1, 1, done));
    FT_ASSERT_EQ(0U, clock.ticks);
    FT_ASSERT_EQ(0U, probe.live);
    probe.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_step(world, {}, {}, 1, 1, 1, done));
    FT_ASSERT_EQ(1, done);
    FT_ASSERT_EQ(1U, probe.live);
    world.grid.radius.x = 1;
    FT_ASSERT_EQ(FT_ERR_FULL, world_step(world, {50,0,0}, {}, 1, 1, 1, done));
    FT_ASSERT_EQ(1U, probe.live);
    world.grid.radius.x = 0;
    probe.failure = FT_ERR_SYSTEM;
    FT_ASSERT_EQ(FT_ERR_SYSTEM, world_step(world, {}, {}, 1, 1, 1, done));
    FT_ASSERT_EQ(1U, clock.ticks);
    FT_ASSERT_EQ(0, done);
    probe.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_step(world, {-1,0,0}, {}, 1, 1, 1, done));
    FT_ASSERT_EQ(0, done);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT_EQ(2U, probe.jobs);
    FT_ASSERT_EQ(6U, edit.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_step(world, {-1,0,0}, {}, 0, 1, 1, done));
    FT_ASSERT_EQ(1, done);
    actor.state = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_step(world, {}, {}, 0, 2, 1, done));
    FT_ASSERT_EQ(6U, actor.state);
    FT_ASSERT_EQ(1U, probe.live);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_drain(world, 0, done));
    FT_ASSERT_EQ(0, done);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_drain(world, 1, done));
    FT_ASSERT_EQ(1, done);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_drain(world, 1, done));
    FT_ASSERT_EQ(3U, probe.releases);
    FT_ASSERT_EQ(7U, edit.value);
    FT_ASSERT_EQ(2U, clock.ticks);
    return (1);
}
