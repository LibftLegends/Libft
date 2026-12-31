#include "../test_internal.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Prefab/prefab.hpp"

namespace
{
constexpr ft_prefab_definition SKINNED = {7U, 1U, 83U, nullptr, 0U};
constexpr ft_prefab_definition BARE = {8U, 1U, 0U, nullptr, 0U};
constexpr ft_prefab_request FIRST = {1U, 1U, nullptr, 0U};

struct provider
{
    uint64_t assets[2];
    uint32_t loads;
    uint32_t releases;
    ft_resource_cache *cache;
    ft_entity_registry *entities;
    int32_t nested_status;
};

static int32_t load(void *context, uint64_t id, const void *, void *&asset) noexcept
{
    provider &state = *static_cast<provider *>(context);

    if (state.entities)
    {
        ft_prefab_instance output = {};

        state.nested_status = engine_spawn_prefab(*state.entities, SKINNED,
            FIRST, output, state.cache);
    }
    if (state.loads >= 2U)
        return (FT_ERR_FULL);
    state.assets[state.loads] = id;
    asset = &state.assets[state.loads++];
    return (FT_ERR_SUCCESS);
}

static void release(void *context, void *) noexcept
{
    ++static_cast<provider *>(context)->releases;
    return ;
}
}

FT_TEST(test_engine_prefab_lifecycle_missing_asset_retry_and_shared_ownership)
{
    provider state = {};
    ft_resource_cache cache;
    ft_entity_registry entities;
    ft_prefab_instance first = {};
    ft_prefab_instance second = {};
    ft_resource_handle asset = {};
    const void *pointer = nullptr;

    first.prefab_id = 55U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, {load, release, &state}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine_spawn_prefab(entities, SKINNED, FIRST, first));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, engine_spawn_prefab(entities, SKINNED, FIRST, first, &cache));
    FT_ASSERT_EQ(55U, first.prefab_id);
    FT_ASSERT_EQ(0U, entities.size());
    FT_ASSERT_EQ(0U, state.loads);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(83U, asset));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, SKINNED, FIRST, first, &cache));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, SKINNED,
        {2U, 1U, nullptr, 0U}, second, &cache));
    FT_ASSERT_EQ(83U, first.asset_id);
    FT_ASSERT_EQ(asset.generation, first.asset.generation);
    FT_ASSERT_EQ(asset.generation, second.asset.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(second.asset, pointer));
    FT_ASSERT(pointer == &state.assets[0]);
    FT_ASSERT_EQ(1U, state.loads);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.destroy());
    FT_ASSERT_EQ(0U, state.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.destroy());
    FT_ASSERT_EQ(1U, state.releases);
    return (1);
}

FT_TEST(test_engine_prefab_lifecycle_reload_invalidates_old_handle_only)
{
    provider state = {};
    ft_resource_cache cache;
    ft_entity_registry entities;
    ft_resource_handle asset = {};
    ft_prefab_instance old = {};
    ft_prefab_instance current = {};
    const void *pointer = nullptr;
    uint64_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, {load, release, &state}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(83U, asset));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, SKINNED, FIRST, old, &cache));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.reload(asset));
    FT_ASSERT_EQ(1U, state.releases);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.borrow(old.asset, pointer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.resolve(old.entity, id));
    FT_ASSERT_EQ(1U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, SKINNED,
        {2U, 1U, nullptr, 0U}, current, &cache));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(current.asset, pointer));
    FT_ASSERT(pointer == &state.assets[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.unload(asset));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.borrow(current.asset, pointer));
    FT_ASSERT_EQ(2U, state.releases);
    return (1);
}

FT_TEST(test_engine_prefab_lifecycle_reentrant_provider_cannot_publish_partial_asset)
{
    provider state = {};
    ft_resource_cache cache;
    ft_entity_registry entities;
    ft_resource_handle asset = {};
    ft_prefab_instance output = {};

    state.entities = &entities;
    state.cache = &cache;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, {load, release, &state}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(83U, asset));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, state.nested_status);
    FT_ASSERT_EQ(0U, entities.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, SKINNED, FIRST, output, &cache));
    return (1);
}

FT_TEST(test_engine_prefab_lifecycle_handles_follow_owner_move_and_expire_on_reinitialize)
{
    provider state = {};
    ft_resource_cache cache;
    ft_resource_cache moved_cache;
    ft_entity_registry entities;
    ft_entity_registry moved_entities;
    ft_resource_handle asset = {};
    ft_prefab_instance instance = {};
    uint64_t id = 0U;
    const void *pointer = nullptr;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, {load, release, &state}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(83U, asset));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, SKINNED, FIRST, instance, &cache));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_entities.move(entities));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_cache.move(cache));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_entities.resolve(instance.entity, id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved_cache.borrow(instance.asset, pointer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, {load, release, &state}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(83U, asset));
    ft_prefab_instance replacement = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, SKINNED, FIRST, replacement, &cache));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, entities.resolve(instance.entity, id));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cache.borrow(instance.asset, pointer));
    return (1);
}

FT_TEST(test_engine_prefab_lifecycle_fresh_registry_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_entity_registry>(
        [](ft_entity_registry &entities)
        {
            ft_prefab_instance output = {};

            (void)engine_spawn_prefab(entities, BARE, FIRST, output);
            return ;
        }));
    return (1);
}

FT_TEST(test_engine_prefab_lifecycle_destroyed_registry_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_entity_registry>(
        [](ft_entity_registry &entities)
        {
            ft_prefab_instance output = {};

            if (entities.initialize(1U) == FT_ERR_SUCCESS && entities.destroy() == FT_ERR_SUCCESS)
                (void)engine_spawn_prefab(entities, BARE, FIRST, output);
            return ;
        }));
    return (1);
}

static int32_t check_cache_guard(ft_bool destroy)
{
    static thread_local ft_entity_registry *registry;
    static thread_local ft_bool destroy_first;
    ft_entity_registry entities;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(1U));
    registry = &entities;
    destroy_first = destroy;
    const int32_t aborted = test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        [](ft_resource_cache &cache)
        {
            provider state = {};
            ft_prefab_instance output = {};

            if (destroy_first && (cache.initialize(1U, {load, release, &state}) != FT_ERR_SUCCESS
                    || cache.destroy() != FT_ERR_SUCCESS))
                return ;
            (void)engine_spawn_prefab(*registry, SKINNED, FIRST, output, &cache);
            return ;
        });

    registry = nullptr;
    FT_ASSERT_EQ(1, aborted);
    FT_ASSERT_EQ(0U, entities.size());
    return (1);
}

FT_TEST(test_engine_prefab_lifecycle_fresh_cache_aborts)
{
    return (check_cache_guard(FT_FALSE));
}

FT_TEST(test_engine_prefab_lifecycle_destroyed_cache_aborts)
{
    return (check_cache_guard(FT_TRUE));
}

FT_TEST(test_engine_prefab_lifecycle_moved_cache_aborts)
{
    provider state = {};
    ft_resource_cache cache;
    ft_entity_registry entities;
    ft_prefab_instance output = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(1U));
    ft_resource_cache owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, {load, release, &state}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(cache));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine_spawn_prefab(entities, SKINNED, FIRST, output, &cache);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, {load, release, &state}));
    ft_resource_handle asset = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(83U, asset));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, SKINNED, FIRST, output, &cache));
    FT_ASSERT_EQ(1U, entities.size());
    return (1);
}

FT_TEST(test_engine_prefab_lifecycle_failed_cache_aborts)
{
    provider state = {};
    ft_resource_cache cache;
    ft_entity_registry entities;
    ft_prefab_instance output = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cache.initialize(0U, {load, release, &state}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine_spawn_prefab(entities, SKINNED, FIRST, output, &cache);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, {load, release, &state}));
    ft_resource_handle asset = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(83U, asset));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, SKINNED, FIRST, output, &cache));
    FT_ASSERT_EQ(1U, entities.size());
    return (1);
}

FT_TEST(test_engine_prefab_lifecycle_allocation_failed_cache_aborts)
{
    provider state = {};
    ft_resource_cache cache;
    ft_entity_registry entities;
    ft_prefab_instance output = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = cache.initialize(1U, {load, release, &state});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine_spawn_prefab(entities, SKINNED, FIRST, output, &cache);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, {load, release, &state}));
    ft_resource_handle asset = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(83U, asset));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, SKINNED, FIRST, output, &cache));
    FT_ASSERT_EQ(1U, entities.size());
    return (1);
}

FT_TEST(test_engine_prefab_lifecycle_moved_registry_aborts)
{
    ft_entity_registry entities;
    ft_prefab_instance output = {};

    ft_entity_registry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(entities));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine_spawn_prefab(entities, BARE, FIRST, output);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, BARE, FIRST, output));
    FT_ASSERT_EQ(1U, entities.size());
    return (1);
}

FT_TEST(test_engine_prefab_lifecycle_failed_registry_aborts)
{
    ft_entity_registry entities;
    ft_prefab_instance output = {};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, entities.initialize(0U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine_spawn_prefab(entities, BARE, FIRST, output);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, BARE, FIRST, output));
    FT_ASSERT_EQ(1U, entities.size());
    return (1);
}

FT_TEST(test_engine_prefab_lifecycle_allocation_failed_registry_aborts)
{
    ft_entity_registry entities;
    ft_prefab_instance output = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = entities.initialize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine_spawn_prefab(entities, BARE, FIRST, output);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entities.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine_spawn_prefab(entities, BARE, FIRST, output));
    FT_ASSERT_EQ(1U, entities.size());
    return (1);
}
