// Compare the bounded spawn path against a field map and reuse one entity slot.
#include "../../Modules/Engine/Prefab/prefab.hpp"
#include <algorithm>
#include <cstdio>
#include <map>
#include <random>

namespace
{
constexpr uint64_t SEED = 20261230U;
constexpr uint32_t TRIALS = 100000U;

static ft_bool unchanged(const ft_prefab_instance &left,
    const ft_prefab_instance &right) noexcept
{
    if (left.prefab_id != right.prefab_id || left.revision != right.revision
        || left.asset_id != right.asset_id || left.asset.generation != right.asset.generation
        || left.asset.index != right.asset.index || left.entity.index != right.entity.index
        || left.entity.generation != right.entity.generation || left.count != right.count)
        return (FT_FALSE);
    ft_size_t index = 0U;

    while (index < FT_PREFAB_MAX_FIELDS)
    {
        if (left.values[index].id != right.values[index].id
            || left.values[index].value != right.values[index].value)
            return (FT_FALSE);
        ++index;
    }
    return (FT_TRUE);
}

static ft_bool exercise(ft_entity_registry &entities, std::mt19937_64 &generator,
    ft_prefab_instance &output, uint64_t id)
{
    ft_prefab_field fields[FT_PREFAB_MAX_FIELDS] = {};
    ft_prefab_value overrides[FT_PREFAB_MAX_FIELDS] = {};
    const ft_size_t count = 1U + generator() % FT_PREFAB_MAX_FIELDS;
    const ft_size_t changed = 1U + generator() % count;
    std::map<uint64_t, int64_t> expected;
    ft_size_t index = 0U;

    while (index < count)
    {
        const uint64_t key = 17U * (index + 1U);
        const int64_t value = static_cast<int64_t>(generator() % 201U) - 100;

        fields[index] = {key, value, -100, 100};
        expected.emplace(key, value);
        overrides[index] = {key, static_cast<int64_t>(generator() % 201U) - 100};
        ++index;
    }
    std::shuffle(fields, fields + count, generator);
    std::shuffle(overrides, overrides + count, generator);
    index = 0U;
    while (index < changed)
    {
        expected.at(overrides[index].id) = overrides[index].value;
        ++index;
    }
    const ft_prefab_definition definition = {88U, 3U, 0U, fields, count};
    const ft_prefab_request request = {id, 3U, overrides, changed};
    const ft_prefab_instance previous = output;
    const ft_prefab_value saved = overrides[changed - 1U];
    int32_t error = FT_ERR_OUT_OF_RANGE;

    if (id % 3U == 0U)
    {
        overrides[changed - 1U].id = UINT64_MAX;
        error = FT_ERR_NOT_FOUND;
    }
    else if (id % 3U == 1U && changed > 1U)
    {
        overrides[changed - 1U].id = overrides[0].id;
        error = FT_ERR_ALREADY_EXISTS;
    }
    else
        overrides[changed - 1U].value = 101;
    if (engine_spawn_prefab(entities, definition, request, output) != error
        || entities.size() != 0U || !unchanged(previous, output))
        return (FT_FALSE);
    overrides[changed - 1U] = saved;
    if (engine_spawn_prefab(entities, definition, request, output) != FT_ERR_SUCCESS
        || output.count != count || output.prefab_id != 88U || output.revision != 3U)
        return (FT_FALSE);
    uint64_t resolved = 0U;

    if (entities.resolve(previous.entity, resolved) != FT_ERR_NOT_FOUND
        || entities.resolve(output.entity, resolved) != FT_ERR_SUCCESS || resolved != id)
        return (FT_FALSE);
    index = 0U;
    while (index < count)
    {
        const uint64_t key = fields[index].id;
        int64_t value = 0;

        if (output.values[index].id != key
            || engine_prefab_value(output, key, value) != FT_ERR_SUCCESS
            || value != expected.at(key))
            return (FT_FALSE);
        ++index;
    }
    return (entities.defer_remove(output.entity) == FT_ERR_SUCCESS
        && entities.commit() == FT_ERR_SUCCESS && entities.size() == 0U);
}
}

int main()
{
    ft_entity_registry entities;
    ft_prefab_instance output = {};
    std::mt19937_64 generator(SEED);
    uint32_t trial = 1U;

    if (entities.initialize(1U) != FT_ERR_SUCCESS)
        return (1);
    while (trial <= TRIALS)
    {
        if (!exercise(entities, generator, output, trial))
        {
            std::fprintf(stderr, "Prefab comparison failed at trial %u\n", trial);
            return (1);
        }
        ++trial;
    }
    std::puts("100000 failed requests and corrected spawns matched the reference.");
    return (0);
}
