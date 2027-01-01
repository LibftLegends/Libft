#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Streaming/streaming.hpp"

struct stream_probe
{
    ft_region_slot slots[28];
    int32_t values[28]{};
    int32_t stored = 0;
    uint32_t loads = 0;
    uint32_t saves = 0;
    uint32_t evictions = 0;
    uint32_t wakes = 0;
    int32_t failure = 0;
};

static int32_t read_region(void *context, ft_size_t index, const ft_region_key &) noexcept
{
    stream_probe *probe = static_cast<stream_probe *>(context);
    probe->loads++;
    if (probe->failure == 1)
        return (FT_ERR_IO);
    probe->values[index] = probe->stored;
    return (FT_ERR_SUCCESS);
}

static int32_t save_region(void *context, ft_size_t index, const ft_region_key &) noexcept
{
    stream_probe *probe = static_cast<stream_probe *>(context);
    probe->saves++;
    if (probe->failure == 2)
        return (FT_ERR_NO_MEMORY);
    probe->stored = probe->values[index];
    return (FT_ERR_SUCCESS);
}

static int32_t discard_region(void *context, ft_size_t index, const ft_region_key &) noexcept
{
    stream_probe *probe = static_cast<stream_probe *>(context);
    probe->evictions++;
    if (probe->failure == 3)
        return (FT_ERR_INVALID_STATE);
    probe->values[index] = 0;
    return (FT_ERR_SUCCESS);
}

static void wake_stream(void *context) noexcept
{
    static_cast<stream_probe *>(context)->wakes++;
    return ;
}

static ft_region_pool make_pool(stream_probe &probe, ft_size_t capacity)
{
    return (ft_region_pool{probe.slots, capacity, {&probe, read_region, save_region, discard_region, nullptr}});
}

FT_TEST(test_engine_streaming_pool_preflight_and_neighbor_failure)
{
    stream_probe probe{};
    ft_region_pool pool{probe.slots,3,{&probe,read_region,save_region,discard_region,nullptr}};
    ft_region_window target{};
    ft_bool done = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_validate_target({}, &target));
    target.radius.y = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_validate_target(pool, &target));
    target.radius.y = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &target, 1, done));
    probe.failure = 1;
    FT_ASSERT_EQ(FT_ERR_IO, stream_step(pool, &target, 2, done));
    probe.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &target, 2, done));
    FT_ASSERT_EQ(1, done);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_mark_dirty(pool, {}));
    pool.provider.save = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, stream_flush(pool, 1, done));
    pool.provider.save = save_region;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, nullptr, 4, done));
    FT_ASSERT_EQ(1, done);
    ft_region_update update{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_simulation_due({1,2,2,3,4},{},{0,0,4},1,0,3,update));
    FT_ASSERT_EQ(FT_REGION_FAR, update.detail);
    return (1);
}

FT_TEST(test_engine_streaming_pool_empty_drain_and_repeat)
{
    stream_probe probe{};
    ft_region_pool pool = make_pool(probe, 2);
    ft_region_window window{};
    ft_bool complete = FT_FALSE;
    ft_size_t index = 77;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, nullptr, 0, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 0, complete));
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, stream_find(pool, {}, index));
    FT_ASSERT_EQ(77U, index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 1, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 1, complete));
    FT_ASSERT_EQ(1U, probe.loads);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, nullptr, 1, complete));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, nullptr, 1, complete));
    FT_ASSERT_EQ(1U, probe.evictions);
    FT_ASSERT_EQ(0U, probe.saves);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, stream_mark_dirty(pool, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 1, complete));
    FT_ASSERT_EQ(2U, probe.loads);
    return (1);
}

FT_TEST(test_engine_streaming_pool_priority_and_reverse)
{
    stream_probe probe{};
    ft_region_pool pool = make_pool(probe, 5);
    ft_region_window window{{7,-2,0},{1,0,0},{2,0,0}};
    ft_bool complete = FT_FALSE;
    ft_size_t index = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 1, complete));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_find(pool, window.center, index));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 2, complete));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_find(pool, {6,-2,0}, index));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_find(pool, {8,-2,0}, index));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, stream_find(pool, {9,-2,0}, index));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 2, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    window.ahead.x = -2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 3, complete));
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(2U, probe.evictions);
    FT_ASSERT_EQ(6U, probe.loads);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 1, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(7U, probe.loads);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_find(pool, {4,-2,0}, index));
    return (1);
}

FT_TEST(test_engine_streaming_pool_volume_and_overlap)
{
    stream_probe probe{};
    ft_region_pool pool = make_pool(probe, 27);
    ft_region_window window{{0,0,-1},{1,1,1},{}};
    ft_bool complete = FT_FALSE;
    ft_size_t index = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 27, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(27U, probe.loads);
    window.center.z++;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 18, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(9U, probe.evictions);
    FT_ASSERT_EQ(36U, probe.loads);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_find(pool, {-1,1,1}, index));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, stream_find(pool, {-1,1,-2}, index));
    return (1);
}

FT_TEST(test_engine_streaming_pool_rejects_bad_windows_before_eviction)
{
    stream_probe probe{};
    ft_region_pool pool = make_pool(probe, 1);
    ft_region_window window{};
    ft_bool complete = FT_FALSE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 1, complete));
    window.radius.x = 1;
    FT_ASSERT_EQ(FT_ERR_FULL, stream_step(pool, &window, 1, complete));
    window.radius.y = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_step(pool, &window, 1, complete));
    window = {{INT32_MIN,0,0},{},{-1,0,0}};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, stream_step(pool, &window, 2, complete));
    window = {{0,INT32_MAX,0},{0,1,0},{}};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, stream_step(pool, &window, 2, complete));
    window = {{},{INT32_MAX,INT32_MAX,1},{}};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, stream_step(pool, &window, 2, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(0U, probe.evictions);
    FT_ASSERT_EQ(1U, probe.loads);
    return (1);
}

FT_TEST(test_engine_streaming_pool_invalid_provider)
{
    stream_probe probe{};
    ft_region_pool pool{};
    ft_bool complete = FT_TRUE;
    ft_size_t index = 15;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_find(pool, {}, index));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_step(pool, nullptr, 1, complete));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_flush(pool, 1, complete));
    FT_ASSERT_EQ(FT_FALSE, stream_work_one(pool));
    pool = make_pool(probe, 0);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_step(pool, nullptr, 1, complete));
    pool.capacity = 1;
    pool.provider.load = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_step(pool, nullptr, 1, complete));
    pool.provider.load = read_region;
    pool.provider.unload = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_step(pool, nullptr, 1, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    return (1);
}

FT_TEST(test_engine_streaming_pool_persistence_and_retry)
{
    stream_probe probe{};
    ft_region_pool pool = make_pool(probe, 1);
    ft_region_window window{};
    ft_bool complete = FT_TRUE;

    probe.failure = 1;
    FT_ASSERT_EQ(FT_ERR_IO, stream_step(pool, &window, 1, complete));
    FT_ASSERT_EQ(FT_FALSE, complete);
    probe.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 1, complete));
    probe.values[0] = 42;
    pool.provider.save = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, stream_mark_dirty(pool, {}));
    pool.provider.save = save_region;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_mark_dirty(pool, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_mark_dirty(pool, {}));
    probe.failure = 2;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, stream_step(pool, nullptr, 2, complete));
    FT_ASSERT_EQ(FT_TRUE, probe.slots[0].dirty);
    FT_ASSERT_EQ(0U, probe.evictions);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, stream_flush(pool, 1, complete));
    probe.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, nullptr, 1, complete));
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(42, probe.stored);
    FT_ASSERT_EQ(0U, probe.evictions);
    probe.failure = 3;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, stream_step(pool, nullptr, 1, complete));
    FT_ASSERT_EQ(42, probe.values[0]);
    probe.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, nullptr, 1, complete));
    FT_ASSERT_EQ(3U, probe.saves);
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 1, complete));
    FT_ASSERT_EQ(42, probe.values[0]);
    return (1);
}

FT_TEST(test_engine_streaming_pool_flush_dirty_only)
{
    stream_probe probe{};
    ft_region_pool pool = make_pool(probe, 3);
    ft_region_window window{{},{0,1,0},{}};
    ft_bool complete = FT_FALSE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 3, complete));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_mark_dirty(pool, {0,1,0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_mark_dirty(pool, {0,-1,0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_flush(pool, 0, complete));
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_flush(pool, 1, complete));
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_flush(pool, 1, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(2U, probe.saves);
    FT_ASSERT_EQ(0U, probe.evictions);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, nullptr, 3, complete));
    FT_ASSERT_EQ(2U, probe.saves);
    return (1);
}

FT_TEST(test_engine_streaming_pool_async_queued_cancel_and_retry)
{
    stream_probe probe{};
    ft_region_pool pool = make_pool(probe, 1);
    ft_region_window window{};
    ft_bool complete = FT_TRUE;
    ft_size_t index = 55;

    pool.provider.wake = wake_stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 1, complete));
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(1U, probe.wakes);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, stream_find(pool, {}, index));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, nullptr, 0, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(FT_FALSE, stream_work_one(pool));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 1, complete));
    probe.failure = 1;
    FT_ASSERT_EQ(FT_TRUE, stream_work_one(pool));
    FT_ASSERT_EQ(FT_ERR_IO, stream_step(pool, &window, 0, complete));
    probe.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 1, complete));
    FT_ASSERT_EQ(FT_TRUE, stream_work_one(pool));
    FT_ASSERT_EQ(FT_FALSE, stream_work_one(pool));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, stream_find(pool, {}, index));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 0, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_find(pool, {}, index));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, nullptr, 1, complete));
    FT_ASSERT_EQ(1U, probe.evictions);
    return (1);
}

FT_TEST(test_engine_streaming_pool_cross_check_windows)
{
    stream_probe probe{};
    ft_region_pool pool = make_pool(probe, 28);
    ft_bool complete = FT_FALSE;
    int32_t step = 0;

    while (step < 600)
    {
        ft_region_window window{{step % 11 - 5, step % 7 - 3, step % 5 - 2},
            {step % 2, (step / 2) % 2, 0}, {step % 3 - 1, (step / 3) % 3 - 1, 0}};
        if (step % 4 == 0)
            window.ahead.z = 1;
        complete = FT_FALSE;
        uint32_t calls = 0U;
        while (!complete && calls++ < 60U)
        {
            uint32_t before = probe.loads + probe.evictions;
            uint32_t budget = 1U + calls % 4U;
            FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, budget, complete));
            FT_ASSERT_EQ(1, probe.loads + probe.evictions - before <= budget);
        }
        FT_ASSERT_EQ(FT_TRUE, complete);
        int32_t offset_x = -2;
        while (offset_x <= 2)
        {
            int32_t offset_y = -2;
            while (offset_y <= 2)
            {
                int32_t offset_z = -1;
                while (offset_z <= 2)
                {
                    ft_region_key key{window.center.x + offset_x, window.center.y + offset_y,
                        window.center.z + offset_z};
                    int32_t expected = FT_ERR_NOT_FOUND;
                    if (offset_z >= 0 && offset_z <= window.ahead.z
                        && std::abs(offset_x) <= window.radius.x + (offset_x * window.ahead.x > 0)
                        && std::abs(offset_y) <= window.radius.y + (offset_y * window.ahead.y > 0))
                        expected = FT_ERR_SUCCESS;
                    ft_size_t index = 0U;
                    FT_ASSERT_EQ(expected, stream_find(pool, key, index));
                    offset_z++;
                }
                offset_y++;
            }
            offset_x++;
        }
        step++;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, nullptr, 28, complete));
    FT_ASSERT_EQ(probe.loads, probe.evictions);
    return (1);
}

FT_TEST(test_engine_streaming_pool_extreme_coordinates)
{
    stream_probe probe{};
    ft_region_pool pool = make_pool(probe, 8);
    ft_region_window window{{INT32_MAX,INT32_MIN,INT32_MAX},{},{-1,1,-1}};
    ft_bool complete = FT_FALSE;
    ft_size_t index = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &window, 8, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(8U, probe.loads);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_find(pool, {INT32_MAX-1,INT32_MIN+1,INT32_MAX-1}, index));
    return (1);
}
