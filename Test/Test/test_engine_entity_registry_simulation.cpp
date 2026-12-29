#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Entity/entity_registry.hpp"
#include "../../Modules/Engine/Simulation/simulation.hpp"

struct entity_tick_probe
{
    ft_entity_registry *registry;
    ft_entity_handle target;
    uint32_t visits;
    uint32_t events;
};

static int32_t mark_target(void *context, uint64_t stable_id, ft_entity_handle) noexcept
{
    entity_tick_probe &probe = *static_cast<entity_tick_probe *>(context);

    ++probe.visits;
    if (stable_id == 1U && probe.visits == 1U)
        return (probe.registry->defer_remove(probe.target));
    return (FT_ERR_SUCCESS);
}

static int32_t visit_actors(void *context, const ft_simulation_tick &) noexcept
{
    entity_tick_probe &probe = *static_cast<entity_tick_probe *>(context);

    return (probe.registry->visit(mark_target, context));
}

static int32_t check_target(void *context, const ft_simulation_tick &tick) noexcept
{
    entity_tick_probe &probe = *static_cast<entity_tick_probe *>(context);
    uint64_t stable_id = 0U;
    const int32_t status = probe.registry->resolve(probe.target, stable_id);

    ++probe.events;
    if (tick.index == 0U && status == FT_ERR_SUCCESS && stable_id == 2U)
        return (FT_ERR_SUCCESS);
    if (tick.index == 1U && status == FT_ERR_NOT_FOUND)
        return (FT_ERR_SUCCESS);
    return (FT_ERR_INVALID_STATE);
}

static int32_t commit_actors(void *context, const ft_simulation_tick &) noexcept
{
    return (static_cast<entity_tick_probe *>(context)->registry->commit());
}

FT_TEST(test_engine_entity_registry_target_survives_events_until_commit)
{
    ft_entity_registry registry;
    ft_entity_handle actor = {};
    entity_tick_probe probe = {};
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};

    probe.registry = &registry;
    callbacks.update = visit_actors;
    callbacks.events = check_target;
    callbacks.commit = commit_actors;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.create(1U, actor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.create(2U, probe.target));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({60U, 42U, 1U}, callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(2U, probe.visits);
    FT_ASSERT_EQ(1U, registry.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.create(3U, actor));
    FT_ASSERT_EQ(probe.target.index, actor.index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(4U, probe.visits);
    FT_ASSERT_EQ(2U, probe.events);
    FT_ASSERT_EQ(2U, registry.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.destroy());
    return (1);
}
