#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/AssetValidation/asset_validation.hpp"

FT_TEST(test_development_asset_validation_additional_boundaries)
{
    ft_asset_record invalid{1,"../remote",1,0};
    ft_asset_metadata expected{};
    ft_size_t failed = 7;
    auto probe = [](void *, const ft_asset_record &, ft_asset_metadata &) noexcept -> int32_t
    {
        return (FT_ERR_IO);
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, validate_asset_content(&invalid,&expected,1,probe,nullptr,failed));
    FT_ASSERT_EQ(0U, failed);
    return (1);
}

FT_TEST(test_development_asset_validation_missing)
{
    ft_asset_record records[2] = {{1,"a.bin",1,0},{2,"b.bin",1,1}};
    ft_asset_metadata expected[2] = {{1,1,2},{1,1,3}};
    ft_size_t failed = 0;
    int32_t status = FT_ERR_NOT_FOUND;
    auto probe = [](void *context,const ft_asset_record &record,ft_asset_metadata &actual) noexcept -> int32_t
    {
        actual = {1,1,2};
        if (record.id == 2)
            return (*static_cast<int32_t *>(context));
        return (0);
    };
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, validate_asset_content(records,expected,2,probe,&status,failed));
    FT_ASSERT_EQ(1U, failed);
    status = 0;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, validate_asset_content(records,expected,2,probe,&status,failed));
    expected[1].bytes = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, validate_asset_content(records,expected,2,probe,&status,failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    return (1);
}

FT_TEST(test_development_asset_validation_invalid)
{
    ft_size_t failed = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, validate_asset_content(nullptr,nullptr,1,nullptr,nullptr,failed));
    return (1);
}
