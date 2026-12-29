#include "../../Modules/Engine/Resource/resource.hpp"
#include <cstdio>
#include <new>

constexpr uint32_t ASSETS = 32U;
constexpr uint32_t STEPS = 100000U;

struct asset_record
{
    uint64_t id;
    uint64_t version;
};

struct owner_trace
{
    uint64_t created;
    uint64_t freed;
    ft_bool fail;
};

static int32_t acquire(void *context, uint64_t id, const void *, void *&output) noexcept
{
    owner_trace &trace = *static_cast<owner_trace *>(context);

    output = new (std::nothrow) asset_record{id, trace.created + 1U};
    if (output == nullptr)
        return (FT_ERR_NO_MEMORY);
    ++trace.created;
    if (trace.fail)
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
}

static void dispose(void *context, void *asset) noexcept
{
    owner_trace &trace = *static_cast<owner_trace *>(context);

    ++trace.freed;
    delete static_cast<asset_record *>(asset);
    return ;
}

struct reference_entry
{
    ft_resource_handle handle;
    uint64_t version;
};

static int32_t exercise(ft_resource_cache &cache, owner_trace &trace,
    reference_entry &entry, uint64_t id, uint32_t operation)
{
    const ft_resource_handle previous = entry.handle;
    const uint64_t before = trace.created;
    const void *value = nullptr;
    ft_resource_handle found = {};

    trace.fail = operation == 3U;
    if (entry.version == 0U)
    {
        if (cache.find(id, found) != FT_ERR_NOT_FOUND)
            return (1);
        const int32_t status = cache.load(id, entry.handle);

        if (trace.fail)
        {
            if (status != FT_ERR_IO || entry.handle.generation != previous.generation)
                return (2);
            return (0);
        }
        if (status != FT_ERR_SUCCESS)
            return (3);
        entry.version = before + 1U;
    }
    else if (operation == 0U)
    {
        if (cache.unload(entry.handle) != FT_ERR_SUCCESS
            || cache.borrow(previous, value) != FT_ERR_NOT_FOUND)
            return (4);
        entry.version = 0U;
        return (0);
    }
    else if (operation == 1U)
    {
        if (cache.load(id, found) != FT_ERR_SUCCESS
            || found.generation != previous.generation || trace.created != before)
            return (5);
    }
    else if (trace.fail)
    {
        if (cache.reload(entry.handle) != FT_ERR_IO
            || entry.handle.generation != previous.generation)
            return (6);
    }
    else
    {
        if (cache.reload(entry.handle) != FT_ERR_SUCCESS
            || cache.borrow(previous, value) != FT_ERR_NOT_FOUND)
            return (7);
        entry.version = before + 1U;
    }
    if (cache.find(id, found) != FT_ERR_SUCCESS
        || found.generation != entry.handle.generation
        || cache.borrow(found, value) != FT_ERR_SUCCESS)
        return (8);
    const asset_record *record = static_cast<const asset_record *>(value);

    if (record->id != id || record->version != entry.version)
        return (9);
    return (0);
}

int main()
{
    owner_trace trace = {};
    ft_resource_cache cache;
    reference_entry entries[ASSETS] = {};
    uint32_t random_state = 217U;
    uint32_t step = 0U;

    if (cache.initialize(ASSETS, {acquire, dispose, &trace}) != FT_ERR_SUCCESS)
        return (1);
    while (step < STEPS)
    {
        random_state = random_state * 1664525U + 1013904223U;
        const uint32_t index = (random_state >> 8U) % ASSETS;
        const int32_t result = exercise(cache, trace, entries[index], index + 1U,
            random_state >> 30U);

        if (result != 0)
        {
            std::fprintf(stderr, "Resource step %u failed check %d\n", step, result);
            return (result);
        }
        ++step;
    }
    if (cache.destroy() != FT_ERR_SUCCESS || trace.created != trace.freed)
        return (10);
    return (0);
}
