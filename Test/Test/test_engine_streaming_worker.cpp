#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Streaming/streaming.hpp"
#include <thread>

struct stream_barrier
{
    std::atomic<uint32_t> stage{0U};
    int32_t payload = 0;
    int32_t releases = 0;
};

static void signal_region(void *) noexcept
{
    return ;
}

static int32_t blocking_load(void *context, ft_size_t, const ft_region_key &key) noexcept
{
    stream_barrier *barrier = static_cast<stream_barrier *>(context);

    if (key.x == 4)
    {
        barrier->stage.store(1U);
        while (barrier->stage.load() == 1U)
            std::this_thread::yield();
    }
    barrier->payload = key.x;
    return (FT_ERR_SUCCESS);
}

static int32_t release_region(void *context, ft_size_t, const ft_region_key &key) noexcept
{
    stream_barrier *barrier = static_cast<stream_barrier *>(context);

    if (barrier->payload != key.x)
        return (FT_ERR_INVALID_STATE);
    barrier->releases++;
    barrier->payload = 0;
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_engine_streaming_worker_retarget_during_load)
{
    stream_barrier barrier;
    ft_region_slot slot{};
    ft_region_pool pool{&slot, 1, {&barrier, blocking_load, nullptr, release_region, signal_region}};
    ft_region_window first{{4,0,0},{},{}};
    ft_region_window next{{-7,1,1},{},{}};
    ft_bool done = FT_FALSE;
    ft_size_t index = 5;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &first, 1, done));
    FT_ASSERT_EQ(FT_REGION_QUEUED, slot.phase.load());
    std::thread worker([&pool, &barrier]() {
        stream_work_one(pool);
        barrier.stage.store(3U);
        return ;
    });
    while (barrier.stage.load() == 0U)
        std::this_thread::yield();
    int32_t status = stream_step(pool, &next, 2, done);
    ft_bool claimed = stream_work_one(pool);
    int32_t lookup = stream_find(pool, first.center, index);
    uint32_t phase = slot.phase.load();
    barrier.stage.store(2U);
    worker.join();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_FALSE, done);
    FT_ASSERT_EQ(FT_FALSE, claimed);
    FT_ASSERT_EQ(FT_REGION_LOADING, phase);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, lookup);
    FT_ASSERT_EQ(4, barrier.payload);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &next, 2, done));
    FT_ASSERT_EQ(1, barrier.releases);
    FT_ASSERT_EQ(FT_FALSE, done);
    FT_ASSERT_EQ(FT_TRUE, stream_work_one(pool));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, &next, 0, done));
    FT_ASSERT_EQ(FT_TRUE, done);
    FT_ASSERT_EQ(-7, barrier.payload);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_step(pool, nullptr, 1, done));
    FT_ASSERT_EQ(2, barrier.releases);
    FT_ASSERT_EQ(FT_TRUE, done);
    return (1);
}
