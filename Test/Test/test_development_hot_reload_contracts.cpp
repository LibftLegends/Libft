#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/HotReload/hot_reload.hpp"

FT_TEST(test_development_hot_reload_rollback)
{
    uint32_t values[3]{0,1,2};
    ft_live_asset asset{1,1,&values[1],{}};
    asset.provider.context = values;
    asset.provider.load = [](void *input, uint64_t, const void *, void *&output) noexcept -> int32_t
    {
        output = static_cast<uint32_t *>(input) + 2;
        return (0);
    };
    asset.provider.release = [](void *input, void *) noexcept
    {
        (*static_cast<uint32_t *>(input))++;
        return ;
    };
    auto reject = [](const void *,const void *) noexcept -> int32_t
    {
        return (FT_ERR_IO);
    };
    auto accept = [](const void *,const void *) noexcept -> int32_t
    {
        return (0);
    };
    FT_ASSERT_EQ(FT_ERR_IO, reload_asset(asset,2,reject));
    FT_ASSERT_EQ(1U, asset.revision);
    FT_ASSERT_EQ(1U, values[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reload_asset(asset,2,accept));
    FT_ASSERT_EQ(2U, values[0]);
    FT_ASSERT_EQ(2U, asset.revision);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, reload_asset(asset,2,accept));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, reload_asset(asset, 3, accept));
    FT_ASSERT_EQ(2U, values[0]);
    FT_ASSERT_EQ(2U, asset.revision);
    reload_clear(asset);
    reload_clear(asset);
    FT_ASSERT_EQ(3U, values[0]);
    FT_ASSERT_EQ(0U, asset.revision);
    return (1);
}

FT_TEST(test_development_hot_reload_empty)
{
    ft_live_asset asset{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, reload_asset(asset,1,nullptr));
    reload_clear(asset);
    FT_ASSERT_EQ(1, (asset.payload == nullptr));
    return (1);
}
