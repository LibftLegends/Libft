#include "../test_internal.hpp"
#include "../../Modules/File/file_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/basic.hpp"
#include <cstring>
#include <fcntl.h>
#include <string>

namespace
{
struct transfer_fixture : filesystem_fixture
{
    std::filesystem::path conflict;
    std::filesystem::path payload;
    int32_t calls = 0;

    static ft_bool include_child(const char *path, ft_bool directory, void *context)
    {
        transfer_fixture *fixture = static_cast<transfer_fixture *>(context);
        ++fixture->calls;
        if (!directory || path == ft_nullptr)
            return (FT_FALSE);
        if (fixture->calls == 1)
            return (std::filesystem::path(path) == fixture->leaf);
        return (fixture->calls == 2 && std::filesystem::path(path) == fixture->nested);
    }

    ~transfer_fixture()
    {
        std::error_code error;
        std::filesystem::remove(payload, error);
        std::filesystem::remove(conflict, error);
    }
};
}

// FDIR-M01
FT_TEST(test_file_dir_contract_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, file_dir_exists(ft_nullptr));
    return (1);
}

// FDIR-M02
FT_TEST(test_file_dir_contract_regular)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, file_dir_exists(f.leaf));
    return (1);
}

// FDIR-M03
FT_TEST(test_file_dir_contract_existing)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, file_create_directory(f.root, 0700));
    return (1);
}

// FDIR-M04
FT_TEST(test_file_dir_contract_parents_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, file_create_directories(ft_nullptr, 0700));
    return (1);
}

// FDIR-M05
FT_TEST(test_file_dir_contract_delete_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, file_delete_recursive(ft_nullptr));
    return (1);
}

#if !defined(_WIN32) && !defined(_WIN64)

// FDIR-M06
FT_TEST(test_file_dir_contract_delete_link)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(std::filesystem::create_directory(f.leaf));
    FT_ASSERT(f.seed(f.nested));
    FT_ASSERT_EQ(0, symlink("first", f.peer));
    FT_ASSERT(std::filesystem::is_symlink(f.peer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete_recursive(f.peer));
    FT_ASSERT(!std::filesystem::is_symlink(f.peer));
    FT_ASSERT(std::filesystem::is_directory(f.leaf));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(f.nested, output));
    FT_ASSERT_EQ(0, std::strcmp("old data with a longer tail", output.c_str()));
    return (1);
}

// FAPI-M03
FT_TEST(test_file_api_symlink_type)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(std::filesystem::create_directory(f.leaf));
    FT_ASSERT(f.seed(f.nested));
    FT_ASSERT_EQ(0, symlink("first", f.peer));
    FT_ASSERT(std::filesystem::is_symlink(f.peer));
    FT_ASSERT_EQ(FILE_TYPE_SYMLINK, file_get_type(f.peer));
    return (1);
}

#endif

// FDIR-M07
FT_TEST(test_file_dir_contract_move_conflict)
{
    transfer_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(std::filesystem::create_directories(f.nested));
    FT_ASSERT(std::filesystem::create_directory(f.peer));
    f.conflict = std::filesystem::path(f.peer) / "inside";
    f.payload = std::filesystem::path(f.nested) / "payload";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(f.payload.string().c_str(), "src", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(f.conflict.string().c_str(), "dst", 3U));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, file_move_directory_filtered(f.leaf,
        f.peer, transfer_fixture::include_child, &f));
    FT_ASSERT_EQ(2, f.calls);
    ft_string result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(f.payload.string().c_str(), result));
    FT_ASSERT_EQ(0, std::strcmp("src", result.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(f.conflict.string().c_str(), result));
    FT_ASSERT_EQ(0, std::strcmp("dst", result.c_str()));
    return (1);
}

// FDIR-M08
FT_TEST(test_file_dir_contract_copy_conflict)
{
    transfer_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(std::filesystem::create_directories(f.nested));
    FT_ASSERT(std::filesystem::create_directory(f.peer));
    f.conflict = std::filesystem::path(f.peer) / "inside";
    f.payload = std::filesystem::path(f.nested) / "payload";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(f.payload.string().c_str(), "src", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(f.conflict.string().c_str(), "dst", 3U));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, file_copy_directory_filtered(f.leaf,
        f.peer, transfer_fixture::include_child, &f));
    FT_ASSERT_EQ(2, f.calls);
    ft_string result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(f.payload.string().c_str(), result));
    FT_ASSERT_EQ(0, std::strcmp("src", result.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(f.conflict.string().c_str(), result));
    FT_ASSERT_EQ(0, std::strcmp("dst", result.c_str()));
    return (1);
}

// FPF-02
FT_TEST(test_file_api_relative_empty_pair)
{
    ft_string *relative = file_path_relative("", "");
    FT_ASSERT(relative != ft_nullptr);
    const ft_bool valid = relative->is_initialised() && relative->size() == 1U
        && std::strcmp(relative->c_str(), ".") == 0;
    delete relative;
    FT_ASSERT(valid);
    return (1);
}

// FAPI-M01
FT_TEST(test_file_api_copy_binary)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    const char bytes[] = {'a', 0, 'b', '\r', '\n'};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(f.leaf, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_copy(f.leaf, f.peer));
    FT_ASSERT_EQ(1, file_exists(f.leaf));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(f.peer, output));
    FT_ASSERT_EQ(sizeof(bytes), output.size());
    FT_ASSERT_EQ(0, std::memcmp(bytes, output.c_str(), sizeof(bytes)));
    return (1);
}

// FAPI-M02
FT_TEST(test_file_api_move_binary)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    const char bytes[] = {'a', 0, 'b', '\r', '\n'};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(f.leaf, bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_move(f.leaf, f.peer));
    FT_ASSERT_EQ(0, file_exists(f.leaf));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(f.peer, output));
    FT_ASSERT_EQ(sizeof(bytes), output.size());
    FT_ASSERT_EQ(0, std::memcmp(bytes, output.c_str(), sizeof(bytes)));
    return (1);
}

// FAPI-M04
FT_TEST(test_file_api_close_negative)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, file_close_descriptor(-1));
    return (1);
}

// FAPI-M05
FT_TEST(test_file_api_write_negative)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, file_write_all_to_descriptor(-1, "x", 1U));
    return (1);
}

// FAPI-M06
FT_TEST(test_file_api_write_null_size_1)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    const int32_t fd = cmp_open(f.leaf, O_RDWR);
    FT_ASSERT(fd >= 0);
    const int32_t result = file_write_all_to_descriptor(fd, ft_nullptr, 1U);
    const int32_t closed = file_close_descriptor(fd);
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, closed);
    FT_ASSERT(f.exact("old data with a longer tail"));
    return (1);
}

// FAPI-M25
FT_TEST(test_file_api_write_null_size_0)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    const int32_t fd = cmp_open(f.leaf, O_RDWR);
    FT_ASSERT(fd >= 0);
    const int32_t result = file_write_all_to_descriptor(fd, ft_nullptr, 0U);
    const int32_t closed = file_close_descriptor(fd);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, closed);
    FT_ASSERT(f.exact("old data with a longer tail"));
    return (1);
}

// FAPI-M07
FT_TEST(test_file_api_list_directory_null)
{
    ft_vector<ft_string> entries;
    ft_string item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.push_back(item));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, file_list_directory(ft_nullptr,
        entries, FILE_LIST_INCLUDE_FILES));
    FT_ASSERT_EQ(1U, entries.size());
    FT_ASSERT_EQ(0, std::strcmp("sentinel", entries[0].c_str()));
    return (1);
}

// FAPI-M08
FT_TEST(test_file_api_list_directory_recursive_null)
{
    ft_vector<ft_string> entries;
    ft_string item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.push_back(item));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, file_list_directory_recursive(ft_nullptr,
        entries, FILE_LIST_INCLUDE_FILES));
    FT_ASSERT_EQ(1U, entries.size());
    FT_ASSERT_EQ(0, std::strcmp("sentinel", entries[0].c_str()));
    return (1);
}

// FAPI-M09
FT_TEST(test_file_api_read_null_stream)
{
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, file_readdir_string(ft_nullptr, &name));
    FT_ASSERT_EQ(0, std::strcmp("sentinel", name.c_str()));
    return (1);
}

// FAPI-M10
FT_TEST(test_file_api_read_null_output)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    ft_string first;
    ft_string next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.initialize());
    file_dir *stream = file_opendir(f.root);
    FT_ASSERT(stream != ft_nullptr);
    const int32_t initial = file_readdir_string(stream, &first);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_closedir(stream));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initial);
    stream = file_opendir(f.root);
    FT_ASSERT(stream != ft_nullptr);
    const int32_t invalid = file_readdir_string(stream, ft_nullptr);
    const int32_t read = file_readdir_string(stream, &next);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_closedir(stream));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, invalid);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read);
    FT_ASSERT_EQ(0, std::strcmp(first.c_str(), next.c_str()));
    return (1);
}

// FAPI-M11
FT_TEST(test_file_api_diff_null_left)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    uint32_t flags = 0xabcdefU;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, file_metadata_diff(ft_nullptr, f.leaf, &flags));
    FT_ASSERT_EQ(0xabcdefU, flags);
    return (1);
}

// FAPI-M12
FT_TEST(test_file_api_diff_null_right)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    uint32_t flags = 0xabcdefU;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, file_metadata_diff(f.leaf, ft_nullptr, &flags));
    FT_ASSERT_EQ(0xabcdefU, flags);
    return (1);
}

// FAPI-M13
FT_TEST(test_file_api_diff_null_output)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, file_metadata_diff(f.leaf, f.leaf, ft_nullptr));
    return (1);
}

// FAPI-M14
FT_TEST(test_file_api_temp_default_null)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    int32_t fd = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_secure_temp_file(f.root, ft_nullptr, &path, &fd));
    const std::filesystem::path created(path.c_str());
    const int32_t written = file_write_all_to_descriptor(fd, "ok", 2U);
    const int32_t closed = file_close_descriptor(fd);
    const ft_bool content = std::filesystem::file_size(created) == 2U;
    const int32_t removed = file_delete(path.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, written);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, closed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, removed);
    FT_ASSERT(content);
    FT_ASSERT(created.parent_path() == f.root);
    FT_ASSERT(created.filename().string().find("libft_secure") == 0U);
    return (1);
}

// FAPI-M15
FT_TEST(test_file_api_temp_default_empty)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    int32_t fd = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_secure_temp_file(f.root, "", &path, &fd));
    const std::filesystem::path created(path.c_str());
    const int32_t written = file_write_all_to_descriptor(fd, "ok", 2U);
    const int32_t closed = file_close_descriptor(fd);
    const ft_bool content = std::filesystem::file_size(created) == 2U;
    const int32_t removed = file_delete(path.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, written);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, closed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, removed);
    FT_ASSERT(content);
    FT_ASSERT(created.parent_path() == f.root);
    FT_ASSERT(created.filename().string().find("libft_secure") == 0U);
    return (1);
}

// FAPI-M16
FT_TEST(test_file_api_exists_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, file_exists(ft_nullptr));
    return (1);
}

// FAPI-M17
FT_TEST(test_file_api_type_null)
{
    FT_ASSERT_EQ(FILE_TYPE_UNKNOWN, file_get_type(ft_nullptr));
    return (1);
}

// FAPI-M18
FT_TEST(test_file_api_exists_regular)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    FT_ASSERT_EQ(1, file_exists(f.leaf));
    return (1);
}

// FAPI-M19
FT_TEST(test_file_api_exists_missing)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT_EQ(0, file_exists(f.leaf));
    return (1);
}

// FAPI-M20
FT_TEST(test_file_api_sha1_null_path)
{
    uint8_t digest[20];
    std::memset(digest, 0x5a, sizeof(digest));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, file_hash_sha1(ft_nullptr, digest));
    ft_size_t index = 0;
    while (index < sizeof(digest))
    {
        FT_ASSERT_EQ(0x5a, digest[index]);
        ++index;
    }
    return (1);
}

// FAPI-M21
FT_TEST(test_file_api_sha1_null_output)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, file_hash_sha1(f.leaf, ft_nullptr));
    return (1);
}

// FAPI-M24a
FT_TEST(test_file_api_sha1_missing)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    uint8_t digest[20];
    std::memset(digest, 0x5a, sizeof(digest));
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, file_hash_sha1(f.leaf, digest));
    ft_size_t index = 0;
    while (index < sizeof(digest))
    {
        FT_ASSERT_EQ(0x5a, digest[index]);
        ++index;
    }
    return (1);
}

// FAPI-M22
FT_TEST(test_file_api_sha256_null_path)
{
    uint8_t digest[32];
    std::memset(digest, 0x5a, sizeof(digest));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, file_hash_sha256(ft_nullptr, digest));
    ft_size_t index = 0;
    while (index < sizeof(digest))
    {
        FT_ASSERT_EQ(0x5a, digest[index]);
        ++index;
    }
    return (1);
}

// FAPI-M23
FT_TEST(test_file_api_sha256_null_output)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, file_hash_sha256(f.leaf, ft_nullptr));
    return (1);
}

// FAPI-M24b
FT_TEST(test_file_api_sha256_missing)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    uint8_t digest[32];
    std::memset(digest, 0x5a, sizeof(digest));
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, file_hash_sha256(f.leaf, digest));
    ft_size_t index = 0;
    while (index < sizeof(digest))
    {
        FT_ASSERT_EQ(0x5a, digest[index]);
        ++index;
    }
    return (1);
}

// FAPI-M26
FT_TEST(test_file_api_mode_null_path)
{
    mode_t mode = 0712;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, file_get_permissions(ft_nullptr, &mode));
    FT_ASSERT_EQ(0712, mode);
    return (1);
}

// FAPI-M27
FT_TEST(test_file_api_mode_null_out)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, file_get_permissions(f.leaf, ft_nullptr));
    return (1);
}

// FAPI-M28
FT_TEST(test_file_api_size_missing)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    ft_size_t size = 123U;
    FT_ASSERT_EQ(FT_ERR_IO, file_get_size(f.leaf, &size));
    FT_ASSERT_EQ(0U, size);
    return (1);
}

// FAPI-M29
FT_TEST(test_file_api_mode_missing)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    mode_t mode = 0712;
    FT_ASSERT_EQ(FT_ERR_IO, file_get_permissions(f.leaf, &mode));
    FT_ASSERT_EQ(0712, mode);
    return (1);
}

// FAPI-M30
FT_TEST(test_file_api_delete_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, file_delete(ft_nullptr));
    return (1);
}
