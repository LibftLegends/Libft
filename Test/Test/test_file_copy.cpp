#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include <filesystem>

FT_TEST(test_file_copy_rejects_directory_source_as_file)
{
    int32_t error_code;

    (void)file_delete_recursive("test_file_copy_directory_as_file");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_create_directories(
            "test_file_copy_directory_as_file/source", 0700));
    error_code = file_copy("test_file_copy_directory_as_file/source",
            "test_file_copy_directory_as_file/copied_directory_as_file");
    FT_ASSERT(error_code != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete_recursive("test_file_copy_directory_as_file"));
    return (1);
}

FT_TEST(test_file_copy_preserves_source_when_destination_is_an_alias)
{
    constexpr char SOURCE[] = "test_file_copy_same_source.bin";
    constexpr char ALIAS[] = "test_file_copy_same_alias.bin";
    (void)file_delete(ALIAS);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(SOURCE, "original", 8U));
    const int32_t direct_copy = file_copy(SOURCE, SOURCE);
    std::error_code link_error;
    std::filesystem::create_hard_link(SOURCE, ALIAS, link_error);
    int32_t alias_copy = FT_ERR_SUCCESS;
    if (!link_error)
        alias_copy = file_copy(SOURCE, ALIAS);
    ft_string saved;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, saved.initialize());
    const int32_t loaded = file_read_all(SOURCE, saved);
    (void)file_delete(ALIAS);
    (void)file_delete(SOURCE);

    FT_ASSERT_EQ(FT_ERR_IO, direct_copy);
    FT_ASSERT(!link_error);
    FT_ASSERT_EQ(FT_ERR_IO, alias_copy);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, loaded);
    FT_ASSERT(saved == "original");
    return (1);
}

FT_TEST(test_file_copy_shorter_payload_truncates_distinct_destination)
{
    constexpr char SOURCE[] = "test_file_copy_shorter_source.bin";
    constexpr char TARGET[] = "test_file_copy_shorter_target.bin";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(SOURCE, "new", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(TARGET, "old content", 11U));
    const int32_t copied = file_copy_with_buffer(SOURCE, TARGET, 2U);
    ft_string result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize());
    const int32_t loaded = file_read_all(TARGET, result);
    (void)file_delete(TARGET);
    (void)file_delete(SOURCE);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, copied);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, loaded);
    FT_ASSERT(result == "new");
    return (1);
}
