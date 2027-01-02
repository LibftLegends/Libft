#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/ResourceStreaming/resource_streaming.hpp"

#include <thread>

static int32_t load_probe_asset(void *context, uint64_t id, const void *, void *&payload) noexcept
{
    if (id == 3)
        return (FT_ERR_SUCCESS);
    payload = context;
    if (id == 2)
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
}

static void release_probe_asset(void *context, void *) noexcept
{
    (*static_cast<uint32_t *>(context))++;
    return ;
}

FT_TEST(test_engine_resource_streaming_ownership)
{
    uint32_t count = 0;
    ft_resource_provider provider{load_probe_asset,release_probe_asset,&count};
    ft_asset_request request{};
    void *payload = nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_request(request, provider, 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, asset_request(request, provider, 2));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, asset_collect(request, payload));
    std::thread worker([&request]()
    {
        asset_work(request);
        return ;
    });
    worker.join();
    FT_ASSERT_EQ(0, asset_work(request));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_collect(request, payload));
    FT_ASSERT_EQ(1, (payload == &count));
    provider.release(provider.context, payload);
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_discard(request));
    FT_ASSERT_EQ(1U, count);
    return (1);
}

FT_TEST(test_engine_resource_streaming_cancel)
{
    uint32_t count = 0;
    ft_resource_provider provider{load_probe_asset,release_probe_asset,&count};
    ft_asset_request request{};
    void *payload = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, asset_request(request, {}, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_request(request, provider, 3));
    request.stage.store(FT_ASSET_LOADING);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, asset_discard(request));
    request.stage.store(FT_ASSET_PENDING);
    FT_ASSERT_EQ(1, asset_work(request));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, asset_collect(request, payload));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_request(request, provider, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_discard(request));
    FT_ASSERT_EQ(0, asset_work(request));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_request(request, provider, 2));
    FT_ASSERT_EQ(1, asset_work(request));
    FT_ASSERT_EQ(FT_ERR_IO, asset_collect(request, payload));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_request(request, provider, 1));
    FT_ASSERT_EQ(1, asset_work(request));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_discard(request));
    FT_ASSERT_EQ(2U, count);
    return (1);
}

FT_TEST(test_engine_resource_streaming_residency)
{
    uint32_t releases = 0;
    ft_asset_slot slots[3]{};
    ft_asset_stream stream{slots, 3, {load_probe_asset, release_probe_asset, &releases}, 12};
    ft_asset_need needs[3] = {{1, 4}, {4, 4}, {5, 4}};
    ft_bool complete = 0;
    const void *payload = nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, needs, 3, 2, complete));
    FT_ASSERT_EQ(8U, stream.used);
    FT_ASSERT_EQ(0, complete);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, asset_stream_borrow(stream, 1, payload));
    FT_ASSERT_EQ(1, asset_stream_work_one(stream));
    FT_ASSERT_EQ(1, asset_stream_work_one(stream));
    FT_ASSERT_EQ(0, asset_stream_work_one(stream));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, needs, 3, 1, complete));
    FT_ASSERT_EQ(12U, stream.used);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_borrow(stream, 1, payload));
    FT_ASSERT_EQ(1, payload == &releases);
    FT_ASSERT_EQ(1, asset_stream_work_one(stream));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, needs, 2, 0, complete));
    FT_ASSERT_EQ(1, complete);
    FT_ASSERT_EQ(1U, releases);
    needs[2] = {6, 4};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, needs, 3, 1, complete));
    FT_ASSERT_EQ(1, asset_stream_work_one(stream));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, needs, 3, 0, complete));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, needs + 1, 2, 0, complete));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_borrow(stream, 1, payload));
    needs[0] = {7, 4};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, needs, 1, 1, complete));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, asset_stream_borrow(stream, 1, payload));
    FT_ASSERT_EQ(2U, releases);
    needs[1] = {7, 4};
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, asset_stream_step(stream, needs, 2, 1, complete));
    needs[1] = {8, UINT64_MAX};
    FT_ASSERT_EQ(FT_ERR_FULL, asset_stream_step(stream, needs, 2, 1, complete));
    FT_ASSERT_EQ(12U, stream.used);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, nullptr, 0, 0, complete));
    FT_ASSERT_EQ(1, complete);
    FT_ASSERT_EQ(4U, releases);
    FT_ASSERT_EQ(0U, stream.used);
    return (1);
}

static int32_t delayed_load_asset(void *context, uint64_t, const void *, void *&payload) noexcept
{
    std::atomic<uint32_t> &phase = *static_cast<std::atomic<uint32_t> *>(context);
    phase.store(1);
    while (phase.load() == 1)
        std::this_thread::yield();
    payload = context;
    return (FT_ERR_SUCCESS);
}

static void delayed_release_asset(void *context, void *) noexcept
{
    static_cast<std::atomic<uint32_t> *>(context)->fetch_add(1);
    return ;
}

FT_TEST(test_engine_resource_streaming_retarget)
{
    std::atomic<uint32_t> phase{0};
    ft_asset_slot slot{};
    ft_asset_stream stream{&slot, 1, {delayed_load_asset, delayed_release_asset, &phase}, 8};
    ft_asset_need need{1, 8};
    ft_bool complete = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, &need, 1, 1, complete));
    std::thread worker([&stream]()
    {
        asset_stream_work_one(stream);
        return ;
    });
    while (!phase.load())
        std::this_thread::yield();
    need.id = 2;
    int32_t status = asset_stream_step(stream, &need, 1, 1, complete);
    phase.store(2);
    worker.join();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, complete);
    FT_ASSERT_EQ(8U, stream.used);
    FT_ASSERT_EQ(1U, slot.reserved.id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, &need, 1, 1, complete));
    FT_ASSERT_EQ(3U, phase.load());
    FT_ASSERT_EQ(2U, slot.reserved.id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, nullptr, 0, 0, complete));
    FT_ASSERT_EQ(0U, stream.used);
    return (1);
}

FT_TEST(test_engine_resource_streaming_cache_retry)
{
    uint32_t releases = 0;
    ft_asset_slot slot{};
    ft_asset_stream stream{&slot, 1, {load_probe_asset, release_probe_asset, &releases}, 8};
    ft_asset_need need{2, 8};
    ft_bool complete = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, &need, 1, 1, complete));
    FT_ASSERT_EQ(1, asset_stream_work_one(stream));
    FT_ASSERT_EQ(FT_ERR_IO, asset_stream_step(stream, &need, 1, 1, complete));
    FT_ASSERT_EQ(0U, stream.used);
    FT_ASSERT_EQ(1U, releases);
    need.id = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, &need, 1, 1, complete));
    FT_ASSERT_EQ(1, asset_stream_work_one(stream));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, &need, 1, 1, complete));
    FT_ASSERT_EQ(1, complete);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, asset_stream_step(stream, nullptr, 0, 0, complete));
    FT_ASSERT_EQ(2U, releases);
    return (1);
}

FT_TEST(test_engine_resource_streaming_oversize)
{
    uint32_t releases = 0;
    ft_asset_slot slot{};
    ft_asset_stream stream{&slot, UINT64_MAX, {load_probe_asset, release_probe_asset, &releases}, 8};
    ft_bool complete = FT_TRUE;
    const void *payload = &slot;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, asset_stream_step(stream, nullptr, 0, 0, complete));
    FT_ASSERT_EQ(0, complete);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, asset_stream_borrow(stream, 1, payload));
    FT_ASSERT_EQ(1, payload == &slot);
    FT_ASSERT_EQ(0, asset_stream_work_one(stream));
    FT_ASSERT_EQ(0U, releases);
    return (1);
}
