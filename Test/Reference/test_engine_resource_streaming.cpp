#include "../../Modules/Engine/ResourceStreaming/resource_streaming.hpp"
#include <chrono>
#include <cstdio>
#include <new>
#include <thread>

struct allocation_counts
{
    uint64_t loads;
    uint64_t releases;
};

static int32_t load_asset(void *context, uint64_t id, const void *, void *&payload) noexcept
{
    payload = new (std::nothrow) uint64_t(id);
    if (!payload)
        return (FT_ERR_NO_MEMORY);
    static_cast<allocation_counts *>(context)->loads++;
    return (FT_ERR_SUCCESS);
}

static void release_asset(void *context, void *payload) noexcept
{
    delete static_cast<uint64_t *>(payload);
    static_cast<allocation_counts *>(context)->releases++;
    return ;
}

static constexpr ft_size_t CAPACITY = 8192;

static int32_t check_large_cache() noexcept
{
    static ft_asset_slot slots[CAPACITY]{};
    static ft_asset_need needs[CAPACITY]{};
    allocation_counts counts{};
    ft_asset_stream stream{slots, CAPACITY, {load_asset, release_asset, &counts},
        CAPACITY * sizeof(uint64_t)};
    ft_bool complete = FT_FALSE;
    uint64_t round = 0;
    auto start = std::chrono::steady_clock::now();
    while (round < 3)
    {
        ft_size_t index = 0;
        while (index < CAPACITY)
        {
            // Aligned IDs and a half-cache change exercise collisions and eviction.
            needs[index] = {(round * (CAPACITY / 2) + index + 1) * 65536, sizeof(uint64_t)};
            index++;
        }
        if (asset_stream_step(stream, needs, CAPACITY, CAPACITY, complete) || complete
            || stream.used != stream.budget)
            return (5);
        while (asset_stream_work_one(stream))
            continue;
        if (asset_stream_step(stream, needs, CAPACITY, 0, complete) || !complete)
            return (6);
        index = 0;
        while (index < CAPACITY)
        {
            const void *payload = nullptr;
            if (asset_stream_borrow(stream, needs[index].id, payload)
                || *static_cast<const uint64_t *>(payload) != needs[index].id)
                return (7);
            index++;
        }
        round++;
    }
    const auto loaded = std::chrono::steady_clock::now();
    ft_size_t frame = 0;
    while (frame < 16)
    {
        if (asset_stream_step(stream, needs, CAPACITY, 0, complete) || !complete)
            return (8);
        frame++;
    }
    const auto settled = std::chrono::steady_clock::now();
    const ft_asset_need last = needs[CAPACITY - 1];
    needs[CAPACITY - 1] = needs[0];
    if (asset_stream_step(stream, needs, CAPACITY, 1, complete) != FT_ERR_ALREADY_EXISTS
        || complete || counts.loads != CAPACITY * 2 || counts.releases != CAPACITY)
        return (9);
    const void *payload = nullptr;
    if (asset_stream_borrow(stream, last.id, payload)
        || *static_cast<const uint64_t *>(payload) != last.id)
        return (10);
    if (asset_stream_step(stream, nullptr, 0, 0, complete) || !complete
        || stream.used || counts.loads != counts.releases)
        return (11);
    std::printf("8192 slots: three working sets %.3f ms, 16 resident frames %.3f ms\n",
        std::chrono::duration<double, std::milli>(loaded - start).count(),
        std::chrono::duration<double, std::milli>(settled - loaded).count());
    return (0);
}

struct worker_counts
{
    std::atomic<uint32_t> loads{0};
    uint32_t releases{};
    uint64_t values[1025]{};
};

static int32_t load_parallel(void *context, uint64_t id, const void *, void *&payload) noexcept
{
    worker_counts &counts = *static_cast<worker_counts *>(context);
    // Hold each worker's first claim until all four have entered the provider.
    if (counts.loads.fetch_add(1) < 4)
    {
        const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(5);
        while (counts.loads.load() < 4)
        {
            if (std::chrono::steady_clock::now() >= limit)
                return (FT_ERR_INVALID_STATE);
            std::this_thread::yield();
        }
    }
    payload = &counts.values[id - 1];
    return (FT_ERR_SUCCESS);
}

static void release_parallel(void *context, void *) noexcept
{
    static_cast<worker_counts *>(context)->releases++;
    return ;
}

static void drain_assets(ft_asset_stream *stream) noexcept
{
    while (asset_stream_work_one(*stream))
        continue;
    return ;
}

static int32_t check_parallel_cache() noexcept
{
    static ft_asset_slot slots[1024]{};
    worker_counts counts{};
    ft_asset_stream stream{slots, 1024, {load_parallel, release_parallel, &counts}, 8192};
    ft_asset_need needs[1024]{};
    ft_size_t index = 0;
    while (index < 1024)
    {
        needs[index] = {index + 1, 8};
        index++;
    }
    ft_bool complete = FT_FALSE;
    if (asset_stream_step(stream, needs, 1024, 1024, complete) || complete)
        return (12);
    std::thread workers[4];
    index = 0;
    while (index < 4)
        workers[index++] = std::thread(drain_assets, &stream);
    index = 0;
    while (index < 4)
        workers[index++].join();
    if (asset_stream_step(stream, needs, 1024, 0, complete) || !complete
        || counts.loads.load() != 1024 || counts.releases)
        return (13);
    index = 0;
    while (index < 1024)
    {
        const void *payload = nullptr;
        if (asset_stream_borrow(stream, index + 1, payload) || payload != &counts.values[index])
            return (14);
        index++;
    }
    // Refresh the first half, then reserve half the budget for a single new asset.
    if (asset_stream_step(stream, needs, 512, 0, complete) || !complete)
        return (15);
    ft_asset_need replacement{1024, 4096};
    if (asset_stream_step(stream, &replacement, 1, 1, complete) != FT_ERR_INVALID_ARGUMENT
        || counts.releases || stream.used != 8192)
        return (16);
    replacement.id = 1025;
    if (asset_stream_step(stream, &replacement, 1, 1, complete) || complete
        || counts.releases != 512 || stream.used != 8192)
        return (17);
    drain_assets(&stream);
    if (asset_stream_step(stream, &replacement, 1, 0, complete) || !complete)
        return (18);
    index = 0;
    while (index < 512)
    {
        const void *payload = nullptr;
        if (asset_stream_borrow(stream, index + 1, payload) || payload != &counts.values[index]
            || asset_stream_borrow(stream, index + 513, payload) != FT_ERR_NOT_FOUND
            || payload != &counts.values[index])
            return (19);
        index++;
    }
    if (asset_stream_step(stream, nullptr, 0, 0, complete) || !complete
        || counts.releases != 1025 || counts.loads.load() != 1025 || stream.used)
        return (20);
    return (0);
}

int main()
{
    allocation_counts counts{};
    ft_asset_slot slots[8]{};
    ft_asset_stream stream{slots, 8, {load_asset, release_asset, &counts}, 6 * sizeof(uint64_t)};
    ft_bool complete = FT_FALSE;
    uint64_t first = 1;
    auto start = std::chrono::steady_clock::now();
    while (first <= 1000000)
    {
        ft_asset_need needs[4]{};
        ft_size_t index = 0;
        while (index < 4)
        {
            needs[index] = {first + index, sizeof(uint64_t)};
            index++;
        }
        if (asset_stream_step(stream, needs, 4, 4, complete) || complete)
            return (1);
        while (asset_stream_work_one(stream))
        {
        }
        if (asset_stream_step(stream, needs, 4, 0, complete) || !complete
            || stream.used > stream.budget || counts.loads != first + 3
            || stream.used != (counts.loads - counts.releases) * sizeof(uint64_t))
            return (2);
        index = 0;
        while (index < 4)
        {
            const void *payload = nullptr;
            if (asset_stream_borrow(stream, first + index, payload)
                || *static_cast<const uint64_t *>(payload) != first + index)
                return (3);
            index++;
        }
        first++;
    }
    if (asset_stream_step(stream, nullptr, 0, 0, complete) || !complete
        || stream.used || counts.loads != counts.releases)
        return (4);
    std::printf("1000003 asset loads and releases in %.3f ms\n",
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
    int32_t status = check_large_cache();
    if (status)
        return (status);
    return (check_parallel_cache());
}
