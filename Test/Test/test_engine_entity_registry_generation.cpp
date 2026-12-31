#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Entity/entity_registry.hpp"
#include <atomic>

extern thread_local std::atomic<uint64_t> *ft_entity_generation_for_test;

FT_TEST(test_engine_entity_registry_last_generation_preserves_pending_and_output)
{
    ft_entity_registry registry;
    ft_entity_handle last = {};
    ft_entity_handle sentinel = {42U, 55U};
    std::atomic<uint64_t> counter{UINT64_MAX - 1U};
    uint64_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.initialize(2U));
    ft_entity_generation_for_test = &counter;
    const int32_t created = registry.create(10U, last);
    const int32_t queued = registry.defer_remove(last);
    const int32_t exhausted = registry.create(11U, sentinel);
    const int32_t repeated = registry.create(11U, sentinel);
    ft_entity_generation_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, created);
    FT_ASSERT_EQ(UINT64_MAX, last.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queued);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, exhausted);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, repeated);
    FT_ASSERT_EQ(UINT64_MAX, counter.load());
    FT_ASSERT_EQ(42U, sentinel.index);
    FT_ASSERT_EQ(55U, sentinel.generation);
    FT_ASSERT_EQ(1U, registry.size());
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, registry.find(11U, sentinel));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.resolve(last, id));
    FT_ASSERT_EQ(10U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.commit());
    FT_ASSERT_EQ(0U, registry.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.create(11U, sentinel));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, registry.resolve(last, id));
    return (1);
}

FT_TEST(test_engine_entity_registry_refreshes_stale_generation_before_reserving)
{
    ft_entity_registry registry;
    ft_entity_handle first = {};
    ft_entity_handle second = {};
    std::atomic<uint64_t> counter{987U};
    uint64_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.initialize(2U));
    ft_entity_generation_for_test = &counter;
    const int32_t initial = registry.create(1U, first);
    const int32_t subsequent = registry.create(2U, second);
    ft_entity_generation_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, subsequent);
    FT_ASSERT_EQ(988U, first.generation);
    FT_ASSERT_EQ(989U, second.generation);
    FT_ASSERT_EQ(989U, counter.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.resolve(first, id));
    FT_ASSERT_EQ(1U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.resolve(second, id));
    FT_ASSERT_EQ(2U, id);
    return (1);
}
