#include "../../Modules/Engine/Streaming/streaming.hpp"
#include <condition_variable>
#include <cstdio>
#include <functional>
#include <mutex>
#include <new>
#include <thread>

struct region_data
{
    int32_t key;
    uint32_t edits;
};

struct region_store
{
    std::mutex mutex;
    std::condition_variable signal;
    uint32_t pending = 0;
    ft_bool stop = FT_FALSE;
    region_data *live[9]{};
    uint32_t saved[63]{};
    uint32_t expected[63]{};
    std::atomic<uint32_t> loads{0};
    uint32_t saves = 0;
    uint32_t releases = 0;
    uint32_t retries = 0;
};

static int32_t load_region(void *context, ft_size_t index, const ft_region_key &key) noexcept
{
    region_store &store = *static_cast<region_store *>(context);
    if (store.live[index] || key.x < 0 || key.x >= 63 || key.y || key.z)
        return (FT_ERR_INVALID_ARGUMENT);
    store.live[index] = new (std::nothrow) region_data{key.x, store.saved[key.x]};
    if (!store.live[index])
        return (FT_ERR_INVALID_ARGUMENT);
    store.loads++;
    return (FT_ERR_SUCCESS);
}

static int32_t save_region(void *context, ft_size_t index, const ft_region_key &key) noexcept
{
    region_store &store = *static_cast<region_store *>(context);
    region_data *data = store.live[index];
    if (!data || data->key != key.x || data->edits != store.expected[key.x])
        return (FT_ERR_INVALID_ARGUMENT);
    if (++store.saves % 257U == 0U)
        return (FT_ERR_IO);
    store.saved[key.x] = data->edits;
    return (FT_ERR_SUCCESS);
}

static int32_t release_region(void *context, ft_size_t index, const ft_region_key &key) noexcept
{
    region_store &store = *static_cast<region_store *>(context);
    region_data *data = store.live[index];
    if (!data || data->key != key.x || data->edits != store.saved[key.x])
        return (FT_ERR_INVALID_ARGUMENT);
    if (++store.releases % 509U == 0U)
        return (FT_ERR_IO);
    delete data;
    store.live[index] = nullptr;
    return (FT_ERR_SUCCESS);
}

static void wake(void *context) noexcept
{
    region_store &store = *static_cast<region_store *>(context);
    {
        std::lock_guard<std::mutex> guard(store.mutex);
        if (store.pending < 4U)
            store.pending++;
    }
    store.signal.notify_one();
    return ;
}

static void drain_jobs(ft_region_pool &pool, region_store &store)
{
    std::unique_lock<std::mutex> guard(store.mutex);
    while (!store.stop)
    {
        while (!store.stop && !store.pending)
            store.signal.wait(guard);
        if (store.stop)
            break ;
        store.pending--;
        guard.unlock();
        while (stream_work_one(pool))
        {
        }
        guard.lock();
    }
    return ;
}

static ft_bool advance(ft_region_pool &pool, const ft_region_window *target, ft_bool settle)
{
    ft_bool complete = FT_FALSE;
    uint32_t attempts = 0;
    while (!complete && ++attempts < 1000000U)
    {
        int32_t status = stream_step(pool, target, 4U, complete);
        if (status == FT_ERR_IO)
            static_cast<region_store *>(pool.provider.context)->retries++;
        else if (status != FT_ERR_SUCCESS)
            return (FT_FALSE);
        if (!settle)
            return (FT_TRUE);
        if (attempts > 12U)
            std::this_thread::yield();
    }
    return (complete);
}

static ft_bool traverse(ft_region_pool &pool, region_store &store, int32_t visits)
{
    int32_t visit = 0;
    while (visit < visits)
    {
        int32_t start = visit % 7 * 9;
        ft_region_window window{{start + 4, 0, 0}, {4, 0, 0}, {}};
        if (visit % 11 == 0)
        {
            ft_region_window detour{{(start + 27) % 63 + 4, 0, 0}, {4, 0, 0}, {}};
            uint32_t steps = 0;
            while (steps++ < 6U)
            {
                if (!advance(pool, &detour, FT_FALSE))
                    return (FT_FALSE);
            }
        }
        if (!advance(pool, &window, FT_TRUE))
            return (FT_FALSE);
        int32_t key = start;
        while (key < start + 9)
        {
            ft_size_t index = 0;
            if (stream_find(pool, {key, 0, 0}, index) != FT_ERR_SUCCESS)
                return (FT_FALSE);
            region_data *data = store.live[index];
            if (!data || data->key != key || data->edits != store.expected[key])
                return (FT_FALSE);
            data->edits++;
            store.expected[key]++;
            if (stream_mark_dirty(pool, {key, 0, 0}) != FT_ERR_SUCCESS)
                return (FT_FALSE);
            key++;
        }
        visit++;
    }
    return (advance(pool, nullptr, FT_TRUE));
}

static ft_bool exercise(int32_t visits, uint32_t count)
{
    region_store store{};
    ft_region_slot slots[9]{};
    ft_region_pool pool{slots, 9, {&store, load_region, save_region, release_region, nullptr}};
    std::thread workers[4];
    uint32_t active = 0;
    if (count)
        pool.provider.wake = wake;
    while (active < count)
    {
        workers[active++] = std::thread(drain_jobs, std::ref(pool), std::ref(store));
    }
    ft_bool passed = traverse(pool, store, visits);
    {
        std::lock_guard<std::mutex> guard(store.mutex);
        store.stop = FT_TRUE;
    }
    store.signal.notify_all();
    while (active)
        workers[--active].join();
    uint32_t index = 0;
    while (index < 63U)
    {
        if (store.saved[index] != store.expected[index])
            passed = FT_FALSE;
        if (index < 9U && (store.live[index] || slots[index].phase.load() != FT_REGION_EMPTY))
            passed = FT_FALSE;
        index++;
    }
    std::printf("%u workers, %u allocations, %u retries\n", count, store.loads.load(), store.retries);
    return (passed && store.loads == store.releases - store.releases / 509U
        && store.retries == store.saves / 257U + store.releases / 509U && store.retries > 0U);
}

// Hold the second request in the queue while the owner saves the first.
static ft_bool flush_with_pending_load()
{
    region_store store{};
    ft_region_slot slots[2]{};
    ft_region_pool pool{slots, 2, {&store, load_region, save_region, release_region, wake}};
    ft_region_window window{{0, 0, 0}, {}, {1, 0, 0}};
    ft_bool complete = FT_FALSE;
    ft_size_t index = 0;
    if (stream_step(pool, &window, 2, complete) || complete || !stream_work_one(pool))
        return (FT_FALSE);
    if (stream_step(pool, &window, 0, complete) || complete
        || stream_find(pool, window.center, index) || !store.live[index])
        return (FT_FALSE);
    store.live[index]->edits++;
    store.expected[0]++;
    if (stream_mark_dirty(pool, window.center) || stream_validate_target(pool, nullptr)
        || store.saves || store.releases || store.loads != 1U)
        return (FT_FALSE);
    if (stream_flush(pool, 0, complete) || complete || stream_flush(pool, 1, complete)
        || !complete || store.saved[0] != 1U || store.releases || !stream_work_one(pool))
        return (FT_FALSE);
    if (stream_step(pool, &window, 0, complete) || !complete)
        return (FT_FALSE);
    return (stream_step(pool, nullptr, 2, complete) == FT_ERR_SUCCESS && complete
        && store.loads == 2U && store.saves == 1U && store.releases == 2U);
}

int main()
{
    if (!flush_with_pending_load())
        return (2);
    if (!exercise(112000, 0U) || !exercise(11200, 4U))
        return (1);
    return (0);
}
