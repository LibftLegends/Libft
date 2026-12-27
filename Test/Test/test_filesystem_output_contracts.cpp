#include "test_filesystem_requests.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"

// FPATH-M01
FT_TEST(test_filesystem_canonical_null)
{
    path_requests trace;
    FT_ASSERT(trace.begin());
    ft_string *result = filesystem_canonical_path(ft_nullptr);
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({}, 0U));
    FT_ASSERT(rejected);
    return (1);
}

// FPATH-M02
FT_TEST(test_filesystem_canonical_empty)
{
    path_requests trace;
    FT_ASSERT(trace.begin());
    ft_string *result = filesystem_canonical_path("");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({}, 0U));
    FT_ASSERT(rejected);
    return (1);
}

// FPATH-M08
FT_TEST(test_filesystem_canonical_deny_owner)
{
    ft_string *resolved = filesystem_canonical_path(".");
    FT_ASSERT(resolved != ft_nullptr);
    const ft_size_t size = resolved->size() + 1U;
    delete resolved;
    path_requests trace;
    FT_ASSERT(trace.begin(2U));
    ft_string *result = filesystem_canonical_path(".");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({size, sizeof(ft_string)}, 1U));
    FT_ASSERT(rejected);
    return (1);
}

// FPATH-M12
FT_TEST(test_filesystem_canonical_deny_copy)
{
    ft_string *resolved = filesystem_canonical_path(".");
    FT_ASSERT(resolved != ft_nullptr);
    const ft_size_t size = resolved->size() + 1U;
    delete resolved;
    path_requests trace;
    FT_ASSERT(trace.begin(1U));
    ft_string *result = filesystem_canonical_path(".");
    const ft_bool rejected = result == ft_nullptr;
    delete result;
    FT_ASSERT(trace.verify({size}, 0U));
    FT_ASSERT(rejected);
    return (1);
}

// FSN-19
FT_TEST(test_filesystem_canonical_independent_file_owners)
{
    filesystem_fixture fixture;
    FT_ASSERT(fixture.create());
    FT_ASSERT(fixture.seed(fixture.leaf));
    char dotted[96];
    std::snprintf(dotted, sizeof(dotted), "%s/./first", fixture.root);
    ft_string *first = filesystem_canonical_path(fixture.leaf);
    ft_string *second = filesystem_canonical_path(dotted);
    std::error_code error;
    const ft_bool distinct = first && second && first != second;
    const ft_bool equal = distinct && first->is_initialised() && second->is_initialised()
        && first->c_str() != second->c_str() && filesystem_is_absolute(first->c_str())
        && filesystem_is_absolute(second->c_str()) && *first == *second
        && std::filesystem::equivalent(first->c_str(), fixture.leaf, error) && !error;
    const ft_bool release_second = first != second;
    delete first;
    const ft_bool retained = equal && std::filesystem::equivalent(second->c_str(),
        fixture.leaf, error) && !error;
    if (release_second)
        delete second;
    FT_ASSERT(retained);
    return (1);
}

// FPH-17
FT_TEST(test_filesystem_split_null_directory)
{
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("kept"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, filesystem_split_path("dir/file",
        ft_nullptr, &value));
    FT_ASSERT_EQ(0, ft_strcmp(value.c_str(), "kept"));
    return (1);
}

// FPH-17a
FT_TEST(test_filesystem_split_null_basename)
{
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("kept"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, filesystem_split_path("dir/file",
        &value, ft_nullptr));
    FT_ASSERT_EQ(0, ft_strcmp(value.c_str(), "kept"));
    return (1);
}

// FPH-18
FT_TEST(test_filesystem_split_aliased_outputs)
{
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("kept"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, filesystem_split_path("dir/file",
        &value, &value));
    FT_ASSERT_EQ(0, ft_strcmp(value.c_str(), "kept"));
    return (1);
}

// FST-13
FT_TEST(test_filesystem_split_deny_normalize)
{
    ft_string directory;
    ft_string leaf;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, directory.initialize("left"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, leaf.initialize("right"));
    path_requests trace;
    FT_ASSERT(trace.begin(1U));
    const int32_t status = filesystem_split_path("abcdefghij/abc", &directory, &leaf);
    FT_ASSERT(trace.verify({sizeof(ft_string)}, 0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0, ft_strcmp(directory.c_str(), "left"));
    FT_ASSERT_EQ(0, ft_strcmp(leaf.c_str(), "right"));
    return (1);
}

// FST-14
FT_TEST(test_filesystem_split_deny_basename)
{
    ft_string directory;
    ft_string leaf;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, directory.initialize("left"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, leaf.initialize("right"));
    path_requests trace;
    FT_ASSERT(trace.begin(3U));
    const int32_t status = filesystem_split_path("abcdefghij/abc", &directory, &leaf);
    FT_ASSERT(trace.verify({sizeof(ft_string), 17U, 7U}, 2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0, ft_strcmp(directory.c_str(), "left"));
    FT_ASSERT_EQ(0, ft_strcmp(leaf.c_str(), "right"));
    return (1);
}

// FST-L02
FT_TEST(test_filesystem_split_fresh)
{
    ft_string directory;
    ft_string leaf;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_split_path("dir/file", &directory, &leaf));
    FT_ASSERT(directory.is_initialised() && leaf.is_initialised());
    FT_ASSERT_EQ(0, ft_strcmp(directory.c_str(), "dir"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, directory.destroy());
    FT_ASSERT_EQ(0, ft_strcmp(leaf.c_str(), "file"));
    return (1);
}

// FST-L03
FT_TEST(test_filesystem_split_destroyed)
{
    ft_string directory;
    ft_string leaf;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, directory.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, leaf.initialize("value"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, directory.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, leaf.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_split_path("dir/file", &directory, &leaf));
    FT_ASSERT(directory.is_initialised() && leaf.is_initialised());
    FT_ASSERT_EQ(0, ft_strcmp(directory.c_str(), "dir"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, directory.destroy());
    FT_ASSERT_EQ(0, ft_strcmp(leaf.c_str(), "file"));
    return (1);
}

// FAR-01
FT_TEST(test_filesystem_atomic_shorter)
{
    filesystem_fixture fixture;
    FT_ASSERT(fixture.create());
    FT_ASSERT(fixture.seed(fixture.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_atomic_write(fixture.leaf, "new", 3U));
    FT_ASSERT(fixture.exact("new"));
    return (1);
}

// FAR-05
FT_TEST(test_filesystem_atomic_null_path)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, filesystem_atomic_write(ft_nullptr, "x", 1U));
    return (1);
}

// FAR-06a
FT_TEST(test_filesystem_atomic_empty_path)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_PATH, filesystem_atomic_write("", "x", 1U));
    return (1);
}

// FAR-18a
FT_TEST(test_filesystem_atomic_no_sync)
{
    filesystem_fixture fixture;
    FT_ASSERT(fixture.create());
    FT_ASSERT(fixture.seed(fixture.leaf));
    cmp_test_set_file_sync_failure(FT_ERR_IO);
    cmp_test_set_directory_sync_failure(FT_ERR_IO);
    const int32_t status = filesystem_atomic_write(fixture.leaf, "abc", 3U);
    cmp_test_clear_sync_failures();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(fixture.exact("abc"));
    return (1);
}
