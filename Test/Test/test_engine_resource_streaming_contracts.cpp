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
