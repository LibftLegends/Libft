#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Entity/entity_registry.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"
#include "test_lifecycle_guard_fixture.hpp"

static int32_t check_entity_guards(ft_entity_registry &registry)
{
    ft_entity_handle handle = {};
    uint64_t stable_id = 0U;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)registry.size();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)registry.create(1U, handle);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)registry.find(1U, handle);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)registry.resolve(handle, stable_id);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)registry.visit(nullptr, nullptr);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)registry.defer_remove(handle);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)registry.commit();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)registry.cancel();
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_entity_registry_lifecycle_guards)
{
    ft_entity_registry registry;
    ft_entity_registry destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, registry._initialised_state);
    FT_ASSERT_EQ(1, check_entity_guards(registry));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.move(registry);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.initialize(2U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)registry.initialize(2U);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, registry._initialised_state);
    FT_ASSERT_EQ(1, check_entity_guards(registry));
    return (1);
}

FT_TEST(test_engine_entity_registry_capacity_failure_retry_and_release)
{
    ft_size_t allocations_before = 0U;
    ft_size_t frees_before = 0U;
    ft_size_t allocations = 0U;
    ft_size_t frees = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&allocations_before, &frees_before));
    {
        ft_entity_registry registry;

        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, registry.initialize(0U));
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, registry.initialize(UINT64_MAX));
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, registry.initialize(UINT32_MAX));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
        const int32_t status = registry.initialize(10000U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, registry._initialised_state);
        FT_ASSERT(registry._slots == nullptr);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.initialize(10000U));
        FT_ASSERT_EQ(0U, registry.size());
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&allocations, &frees));
    FT_ASSERT(allocations > allocations_before);
    FT_ASSERT_EQ(allocations - allocations_before, frees - frees_before);
    return (1);
}

FT_TEST(test_engine_entity_registry_move_preserves_pending_and_invalidates_old_handles)
{
    ft_entity_registry first;
    ft_entity_registry second;
    ft_entity_registry third;
    ft_entity_handle original = {};
    ft_entity_handle replaced = {};
    ft_entity_handle retained = {};
    uint64_t stable_id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.create(1U, original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.create(2U, retained));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.create(1U, replaced));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.defer_remove(original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.move(first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.move(first));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, first._initialised_state);
    FT_ASSERT(first._slots == nullptr);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, second.resolve(replaced, stable_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, third.move(second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, third.resolve(original, stable_id));
    FT_ASSERT_EQ(1U, stable_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, third.commit());
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, third.resolve(original, stable_id));
    FT_ASSERT_EQ(1U, third.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.move(third));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.resolve(retained, stable_id));
    FT_ASSERT_EQ(2U, stable_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.move(second));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, first._initialised_state);
    FT_ASSERT(first._slots == nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(1U));
    FT_ASSERT_EQ(0U, first.size());
    return (1);
}

FT_TEST(test_engine_entity_registry_failed_and_moved_guards)
{
    ft_entity_registry source;
    ft_entity_registry destination;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.initialize(0U));
    FT_ASSERT_EQ(1, check_entity_guards(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = source.initialize(16U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(1, check_entity_guards(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, check_entity_guards(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(0U, source.size());
    return (1);
}
