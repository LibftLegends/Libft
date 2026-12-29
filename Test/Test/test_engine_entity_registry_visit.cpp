#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Entity/entity_registry.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"

struct entity_visit_probe
{
    ft_entity_registry *registry;
    ft_entity_registry *other;
    uint64_t ids[8];
    uint32_t count;
    uint32_t fail_at;
    int32_t error;
};

static int32_t observe_entity(void *context, uint64_t stable_id, ft_entity_handle handle) noexcept
{
    entity_visit_probe &probe = *static_cast<entity_visit_probe *>(context);
    ft_entity_registry &registry = *probe.registry;
    ft_entity_handle found = {};
    uint64_t resolved = 0U;

    if (probe.count >= 8U || registry.resolve(handle, resolved) != FT_ERR_SUCCESS
        || registry.find(stable_id, found) != FT_ERR_SUCCESS || resolved != stable_id
        || found.index != handle.index || found.generation != handle.generation
        || registry.size() == 0U)
        return (FT_ERR_INVALID_STATE);
    probe.ids[probe.count++] = stable_id;
    return (FT_ERR_SUCCESS);
}

static int32_t queue_entity(void *context, uint64_t stable_id, ft_entity_handle handle) noexcept
{
    entity_visit_probe &probe = *static_cast<entity_visit_probe *>(context);
    ft_entity_registry &registry = *probe.registry;
    ft_entity_handle created = {};

    if (observe_entity(context, stable_id, handle) != FT_ERR_SUCCESS
        || registry.create(999U, created) != FT_ERR_INVALID_STATE
        || registry.visit(observe_entity, context) != FT_ERR_INVALID_STATE
        || registry.destroy() != FT_ERR_INVALID_STATE
        || registry.move(*probe.other) != FT_ERR_INVALID_STATE
        || probe.other->move(registry) != FT_ERR_INVALID_STATE
        || registry.move(registry) != FT_ERR_SUCCESS
        || registry.commit() != FT_ERR_INVALID_STATE || registry.cancel() != FT_ERR_INVALID_STATE
        || registry.defer_remove(handle) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_STATE);
    if (probe.count == probe.fail_at)
        return (probe.error);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_engine_entity_registry_visit_rollback_only_new_requests)
{
    ft_entity_registry registry;
    ft_entity_registry other;
    ft_entity_handle handles[4] = {};
    entity_visit_probe probe = {};
    uint32_t index = 0U;

    probe.registry = &registry;
    probe.other = &other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, registry.visit(nullptr, nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.visit(observe_entity, &probe));
    FT_ASSERT_EQ(0U, probe.count);
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.create(index + 1U, handles[index]));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.defer_remove(handles[1]));
    probe.fail_at = 3U;
    probe.error = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, registry.visit(queue_entity, &probe));
    FT_ASSERT_EQ(3U, probe.count);
    FT_ASSERT_EQ(4U, registry.size());
    probe.count = 0U;
    probe.fail_at = 4U;
    probe.error = FT_ERR_NO_MEMORY;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, registry.visit(queue_entity, &probe));
    FT_ASSERT_EQ(4U, probe.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.commit());
    FT_ASSERT_EQ(3U, registry.size());
    probe.count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.visit(queue_entity, &probe));
    FT_ASSERT_EQ(3U, probe.count);
    FT_ASSERT_EQ(1U, probe.ids[0]);
    FT_ASSERT_EQ(4U, probe.ids[1]);
    FT_ASSERT_EQ(3U, probe.ids[2]);
    FT_ASSERT_EQ(3U, registry.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.cancel());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.commit());
    FT_ASSERT_EQ(3U, registry.size());
    probe.count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.visit(queue_entity, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.commit());
    FT_ASSERT_EQ(0U, registry.size());
    FT_ASSERT_EQ(0U, other.size());
    return (1);
}

struct entity_crowd_probe
{
    ft_entity_registry *registry;
    uint32_t seen;
    uint32_t removed;
};

static int32_t remove_even(void *context, uint64_t stable_id, ft_entity_handle handle) noexcept
{
    entity_crowd_probe &probe = *static_cast<entity_crowd_probe *>(context);

    ++probe.seen;
    if (stable_id % 2U != 0U)
        return (FT_ERR_SUCCESS);
    ++probe.removed;
    return (probe.registry->defer_remove(handle));
}

static int32_t cycle_entities(ft_entity_registry &registry)
{
    entity_crowd_probe probe = {&registry, 0U, 0U};
    uint32_t index = 0U;
    ft_entity_handle handle = {};

    while (index < 10000U)
    {
        if (registry.create(index + 1U, handle) != FT_ERR_SUCCESS)
            return (0);
        ++index;
    }
    if (registry.visit(remove_even, &probe) != FT_ERR_SUCCESS
        || probe.seen != 10000U || probe.removed != 5000U || registry.size() != 10000U
        || registry.commit() != FT_ERR_SUCCESS || registry.size() != 5000U)
        return (0);
    index = 1U;
    while (index <= 10000U)
    {
        uint64_t stable_id = 0U;

        if (index % 2U == 0U)
        {
            if (registry.find(index, handle) != FT_ERR_NOT_FOUND
                || registry.create(index, handle) != FT_ERR_SUCCESS)
                return (0);
        }
        if (registry.find(index, handle) != FT_ERR_SUCCESS
            || registry.resolve(handle, stable_id) != FT_ERR_SUCCESS || stable_id != index)
            return (0);
        ++index;
    }
    return (1);
}

FT_TEST(test_engine_entity_registry_visit_ten_thousand_no_steady_allocations)
{
    ft_entity_registry registry;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.initialize(10000U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t success = cycle_entities(registry);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(1, success);
    FT_ASSERT_EQ(10000U, registry.size());
    return (1);
}
