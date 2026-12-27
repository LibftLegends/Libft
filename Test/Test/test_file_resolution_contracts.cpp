#include "../test_internal.hpp"
#include "../../Modules/File/file_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/basic.hpp"
#include <cstring>

#if defined(_WIN32) || defined(_WIN64)
static constexpr int32_t missing_resolution = FT_ERR_IO;
#else
static constexpr int32_t missing_resolution = FT_ERR_NOT_FOUND;
#endif

// FPATH-M04
FT_TEST(test_file_resolution_regular)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    FT_ASSERT(std::filesystem::is_regular_file(f.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_validate_path_resolution_inside_root(
        f.root, f.leaf));
    return (1);
}

// FPATH-M05
FT_TEST(test_file_resolution_absent_root)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(!std::filesystem::exists(f.leaf));
    FT_ASSERT(file_path_is_inside_root(f.leaf, f.nested));
    FT_ASSERT_EQ(missing_resolution, file_validate_path_resolution_inside_root(
        f.leaf, f.nested));
    FT_ASSERT(!std::filesystem::exists(f.leaf));
    return (1);
}

// FPATH-M06
FT_TEST(test_file_resolution_absent_parent)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(std::filesystem::is_directory(f.root));
    FT_ASSERT(!std::filesystem::exists(f.leaf));
    FT_ASSERT(file_path_is_inside_root(f.root, f.nested));
    FT_ASSERT_EQ(missing_resolution, file_validate_path_resolution_inside_root(
        f.root, f.nested));
    FT_ASSERT(!std::filesystem::exists(f.leaf));
    return (1);
}

// FPATH-M09
FT_TEST(test_file_resolution_null_root)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, file_validate_path_resolution_inside_root(
        ft_nullptr, f.leaf));
    return (1);
}

// FPATH-M10
FT_TEST(test_file_resolution_null_path)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(std::filesystem::is_directory(f.root));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, file_validate_path_resolution_inside_root(
        f.root, ft_nullptr));
    return (1);
}

// FPATH-M11
FT_TEST(test_file_resolution_outside)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(!std::filesystem::exists(f.leaf));
    FT_ASSERT(f.seed(f.peer));
    FT_ASSERT_EQ(FT_ERR_INVALID_PATH, file_validate_path_resolution_inside_root(
        f.leaf, f.peer));
    return (1);
}
