#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Entity/entity_registry.hpp"

FT_TEST(test_engine_entity_registry_identity_errors_and_reuse)
{
    ft_entity_registry registry;
    ft_entity_registry foreign;
    ft_entity_handle before = {};
    ft_entity_handle other = {};
    ft_entity_handle output = {77U, 88U};
    uint64_t stable_id = 42U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, foreign.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, registry.create(0U, output));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, registry.find(0U, output));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, registry.find(7U, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.create(UINT64_MAX, before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, foreign.create(UINT64_MAX, other));
    FT_ASSERT_EQ(FT_ERR_FULL, registry.create(1U, output));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, registry.create(UINT64_MAX, output));
    FT_ASSERT_EQ(77U, output.index);
    FT_ASSERT_EQ(88U, output.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, registry.resolve({}, stable_id));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, registry.resolve({UINT32_MAX, before.generation}, stable_id));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, registry.resolve(other, stable_id));
    FT_ASSERT_EQ(42U, stable_id);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, registry.defer_remove(other));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.defer_remove(before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.defer_remove(before));
    FT_ASSERT_EQ(1U, registry.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.find(UINT64_MAX, output));
    FT_ASSERT_EQ(before.generation, output.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.cancel());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.commit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.resolve(before, stable_id));
    FT_ASSERT_EQ(UINT64_MAX, stable_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.defer_remove(before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.commit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.commit());
    FT_ASSERT_EQ(0U, registry.size());
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, registry.find(UINT64_MAX, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.create(UINT64_MAX, output));
    FT_ASSERT_EQ(before.index, output.index);
    FT_ASSERT(before.generation != output.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, registry.resolve(before, stable_id));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, registry.defer_remove(before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.create(UINT64_MAX, before));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, registry.resolve(output, stable_id));
    return (1);
}

FT_TEST(test_engine_entity_registry_colliding_ids_remove_at_each_chain_position)
{
    ft_entity_registry registry;
    ft_entity_handle handles[8] = {};
    uint64_t ids[8] = {};
    const uint32_t order[] = {0U, 7U, 4U, 2U, 6U, 1U, 3U, 5U};
    uint64_t candidate = 1U;
    uint32_t count = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.initialize(8U));
    while (count < 8U && candidate < 1000U)
    {
        if (registry.bucket(candidate) == 0U)
        {
            ids[count] = candidate;
            FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.create(candidate, handles[count]));
            ++count;
        }
        ++candidate;
    }
    FT_ASSERT_EQ(8U, count);
    uint32_t step = 0U;

    while (step < 8U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.defer_remove(handles[order[step]]));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.commit());
        ++step;
        FT_ASSERT_EQ(8U - step, registry.size());
        uint32_t index = 0U;

        while (index < 8U)
        {
            ft_entity_handle found = {};
            const uint32_t slot = order[index];

            if (index < step)
                FT_ASSERT_EQ(FT_ERR_NOT_FOUND, registry.find(ids[slot], found));
            else
            {
                FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.find(ids[slot], found));
                FT_ASSERT_EQ(handles[slot].index, found.index);
                FT_ASSERT_EQ(handles[slot].generation, found.generation);
            }
            ++index;
        }
    }
    return (1);
}
