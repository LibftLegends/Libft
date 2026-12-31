#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/Validation/validation.hpp"

struct asset_probe
{
    uint64_t calls = 0U;
    uint64_t fail = 0U;
};

static int32_t check_asset(void *context, const ft_asset_record &asset) noexcept
{
    asset_probe &probe = *static_cast<asset_probe *>(context);

    if (asset.id != ++probe.calls)
        return (FT_ERR_INVALID_STATE);
    if (asset.id == probe.fail)
        return (FT_ERR_NO_MEMORY);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_development_validation_path_empty)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = "";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[2].path = "assets/.hidden/.../a.b";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_path_absolute)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = "/sprites";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[2].path = "assets/.hidden/.../a.b";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_path_trailing)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = "a/";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[2].path = "assets/.hidden/.../a.b";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_path_double)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = "a//b";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[2].path = "assets/.hidden/.../a.b";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_path_current)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = ".";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[2].path = "assets/.hidden/.../a.b";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_path_parent)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = "..";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[2].path = "assets/.hidden/.../a.b";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_path_inside)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = "a/../b";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[2].path = "assets/.hidden/.../a.b";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_path_middle)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = "x/./y";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[2].path = "assets/.hidden/.../a.b";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_path_drive)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = "C:/a";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[2].path = "assets/.hidden/.../a.b";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_path_backslash)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = "a\\b";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[2].path = "assets/.hidden/.../a.b";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_path_end)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = "x/..";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[2].path = "assets/.hidden/.../a.b";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_path_leading)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = "./x";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[2].path = "assets/.hidden/.../a.b";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_path_null)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[2].path = "assets/.hidden/.../a.b";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_zero)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[1].id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(1U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[0].dependency = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 1U, nullptr, nullptr, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    return (1);
}

FT_TEST(test_development_validation_version)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].version = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[0].dependency = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 1U, nullptr, nullptr, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    return (1);
}

FT_TEST(test_development_validation_duplicate)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].id = 1U;
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[0].dependency = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 1U, nullptr, nullptr, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    return (1);
}

FT_TEST(test_development_validation_duplicate_path)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[1].path = records[0].path;
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(1U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[0].dependency = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 1U, nullptr, nullptr, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    return (1);
}

FT_TEST(test_development_validation_missing)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].dependency = 4U;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(0U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[0].dependency = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 1U, nullptr, nullptr, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    return (1);
}

FT_TEST(test_development_validation_self)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[0].dependency = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(0U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[0].dependency = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 1U, nullptr, nullptr, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    return (1);
}

FT_TEST(test_development_validation_loop)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].dependency = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(0U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[0].dependency = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 1U, nullptr, nullptr, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    return (1);
}

FT_TEST(test_development_validation_isolated)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[0].dependency = 0U;
    records[1].dependency = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(1U, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    records[0].dependency = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 1U, nullptr, nullptr, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    return (1);
}

FT_TEST(test_development_validation_callback_0)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    probe.fail = 1U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(0U, failed);
    FT_ASSERT_EQ(1U, probe.calls);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(SIZE_MAX, failed);
    return (1);
}

FT_TEST(test_development_validation_callback_1)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    probe.fail = 2U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(1U, failed);
    FT_ASSERT_EQ(2U, probe.calls);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(SIZE_MAX, failed);
    return (1);
}

FT_TEST(test_development_validation_callback_2)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    probe.fail = 3U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(2U, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(SIZE_MAX, failed);
    return (1);
}

FT_TEST(test_development_validation_array)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_validate_assets(nullptr, 1U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, development_validate_assets(records, SIZE_MAX, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(nullptr, 0U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_case_sensitive)
{
    ft_asset_record records[] = {{1U, "sprites/a.bmp", 1U, 2U},
        {2U, "sprites/b.bmp", 1U, 3U}, {3U, "maps/main", 1U, 0U}};
    ft_size_t failed = 0U;
    asset_probe probe;

    records[2].path = "sprites/A.bmp";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(records, 3U, check_asset, &probe, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_development_validation_two_character_components)
{
    const ft_asset_record record = {UINT64_MAX, "ab/.x/..x", 1U, 0U};
    ft_size_t failed = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_validate_assets(&record, 1U, nullptr, nullptr, failed));
    FT_ASSERT_EQ(SIZE_MAX, failed);
    return (1);
}
