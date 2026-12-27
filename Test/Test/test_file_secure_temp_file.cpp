#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Filesystem/filesystem.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/File/file_internal.hpp"

static thread_local ft_size_t file_temp_entropy_request_count = 0U;

static int32_t file_temp_entropy_collision_then_retry(unsigned char *output,
    ft_size_t output_size)
{
    if (output == ft_nullptr || output_size != 3U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (file_temp_entropy_request_count == 0U)
    {
        output[0] = 0x11U;
        output[1] = 0x22U;
        output[2] = 0x33U;
    }
    else
    {
        output[0] = 0x44U;
        output[1] = 0x55U;
        output[2] = 0x66U;
    }
    file_temp_entropy_request_count += 1U;
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_file_secure_temp_file_creates_unique_existing_file)
{
    ft_string first_path;
    ft_string second_path;
    int32_t first_descriptor;
    int32_t second_descriptor;

    first_descriptor = -1;
    second_descriptor = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second_path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_secure_temp_file(ft_nullptr, "secure_test",
            &first_path, &first_descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_secure_temp_file(ft_nullptr, "secure_test",
            &second_path, &second_descriptor));
    FT_ASSERT_EQ(FILE_TYPE_REGULAR, file_get_type(first_path.c_str()));
    FT_ASSERT_EQ(FILE_TYPE_REGULAR, file_get_type(second_path.c_str()));
    FT_ASSERT_EQ(FT_FALSE, file_path_equal(first_path.c_str(), second_path.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(first_descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(second_descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(first_path.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(second_path.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_path.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second_path.destroy());
    return (1);
}

FT_TEST(test_file_secure_temp_file_rejects_invalid_outputs)
{
    ft_string path;
    int32_t descriptor;

    descriptor = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, file_secure_temp_file(ft_nullptr,
            "secure_test", ft_nullptr, &descriptor));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, file_secure_temp_file(ft_nullptr,
            "secure_test", &path, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.destroy());
    return (1);
}

FT_TEST(test_file_secure_temp_file_requires_a_filename_prefix)
{
    const char *prefixes[] = {"folder/name", "folder\\name", "name:part"};
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("unchanged"));
    ft_size_t index = 0U;
    while (index < sizeof(prefixes) / sizeof(prefixes[0]))
    {
        int32_t descriptor = -1;
        const int32_t status = file_secure_temp_file(ft_nullptr, prefixes[index],
            &path, &descriptor);
        if (status == FT_ERR_SUCCESS)
        {
            (void)file_close_descriptor(descriptor);
            (void)file_delete(path.c_str());
        }
        FT_ASSERT_EQ(FT_ERR_INVALID_PATH, status);
        FT_ASSERT_EQ(-1, descriptor);
        FT_ASSERT(path == "unchanged");
        ++index;
    }
    return (1);
}

FT_TEST(test_file_secure_temp_file_preserves_missing_directory_error)
{
    ft_string missing_directory;
    ft_string path;
    int32_t descriptor;
    int32_t error_code;

    descriptor = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing_directory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path(
            "libft_missing_secure_directory", "dir", &missing_directory));
    (void)file_delete(missing_directory.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.assign("preserved", 9U));
    error_code = file_secure_temp_file(missing_directory.c_str(), "secure_test",
            &path, &descriptor);
    FT_ASSERT_NE(FT_ERR_SUCCESS, error_code);
    FT_ASSERT_NE(FT_ERR_ALREADY_EXISTS, error_code);
    FT_ASSERT_EQ(-1, descriptor);
    FT_ASSERT_EQ(0, ft_strcmp("preserved", path.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing_directory.destroy());
    return (1);
}

FT_TEST(test_file_secure_temp_file_retries_after_exclusive_create_collision)
{
    const char PREFIX[] = "secure_collision";
    const char FIRST_SUFFIXED_NAME[] = "secure_collision112233";
    const char SECOND_SUFFIXED_NAME[] = "secure_collision445566";
    const char EXISTING_CONTENT[] = "preexisting sentinel";
    const char DESCRIPTOR_CONTENT[] = "opened descriptor";
    ft_string directory_path;
    ft_string output_path;
    ft_string existing_contents;
    ft_string created_contents;
    ft_string *first_candidate_path;
    ft_string *expected_second_path;
    int32_t file_descriptor;
    int32_t directory_path_status;
    int32_t directory_create_status;
    int32_t output_path_initialize_status;
    int32_t existing_contents_initialize_status;
    int32_t created_contents_initialize_status;
    int32_t existing_write_status;
    int32_t secure_temp_status;
    int32_t descriptor_write_status;
    int32_t descriptor_close_status;
    int32_t existing_read_status;
    int32_t created_read_status;
    int32_t directory_cleanup_status;
    int32_t output_path_destroy_status;
    int32_t existing_contents_destroy_status;
    int32_t created_contents_destroy_status;
    int32_t directory_path_destroy_status;
    ft_size_t requests_observed;
    ft_bool directory_created;
    ft_bool descriptor_was_opened;
    ft_bool existing_contents_unchanged;
    ft_bool output_path_matches_retry;
    ft_bool descriptor_contents_match;

    file_descriptor = -1;
    first_candidate_path = ft_nullptr;
    expected_second_path = ft_nullptr;
    directory_path_status = filesystem_temp_path(
        "libft_secure_collision", "dir", &directory_path);
    directory_create_status = FT_ERR_INVALID_STATE;
    output_path_initialize_status = output_path.initialize("unchanged");
    existing_contents_initialize_status = existing_contents.initialize();
    created_contents_initialize_status = created_contents.initialize();
    existing_write_status = FT_ERR_INVALID_STATE;
    secure_temp_status = FT_ERR_INVALID_STATE;
    descriptor_write_status = FT_ERR_INVALID_STATE;
    descriptor_close_status = FT_ERR_INVALID_STATE;
    existing_read_status = FT_ERR_INVALID_STATE;
    created_read_status = FT_ERR_INVALID_STATE;
    directory_cleanup_status = FT_ERR_INVALID_STATE;
    output_path_destroy_status = FT_ERR_INVALID_STATE;
    existing_contents_destroy_status = FT_ERR_INVALID_STATE;
    created_contents_destroy_status = FT_ERR_INVALID_STATE;
    directory_path_destroy_status = FT_ERR_INVALID_STATE;
    requests_observed = 0U;
    directory_created = FT_FALSE;
    descriptor_was_opened = FT_FALSE;
    existing_contents_unchanged = FT_FALSE;
    output_path_matches_retry = FT_FALSE;
    descriptor_contents_match = FT_FALSE;
    if (directory_path_status == FT_ERR_SUCCESS
        && output_path_initialize_status == FT_ERR_SUCCESS
        && existing_contents_initialize_status == FT_ERR_SUCCESS
        && created_contents_initialize_status == FT_ERR_SUCCESS)
    {
        directory_create_status = cmp_file_create_directory(
            directory_path.c_str(), 0700, ft_nullptr);
        if (directory_create_status == FT_ERR_SUCCESS)
        {
            directory_created = FT_TRUE;
            first_candidate_path = file_path_join(directory_path.c_str(),
                FIRST_SUFFIXED_NAME);
            expected_second_path = file_path_join(directory_path.c_str(),
                SECOND_SUFFIXED_NAME);
        }
    }
    if (directory_created == FT_TRUE && first_candidate_path != ft_nullptr
        && expected_second_path != ft_nullptr)
    {
        existing_write_status = file_write_all(first_candidate_path->c_str(),
            EXISTING_CONTENT, sizeof(EXISTING_CONTENT) - 1U);
        if (existing_write_status == FT_ERR_SUCCESS)
        {
            file_temp_entropy_request_count = 0U;
            file_temp_entropy_for_test =
                &file_temp_entropy_collision_then_retry;
            secure_temp_status = file_secure_temp_file(directory_path.c_str(),
                PREFIX, &output_path, &file_descriptor);
            file_temp_entropy_for_test = ft_nullptr;
            requests_observed = file_temp_entropy_request_count;
            if (file_descriptor >= 0)
            {
                descriptor_was_opened = FT_TRUE;
                descriptor_write_status = file_write_all_to_descriptor(
                    file_descriptor, DESCRIPTOR_CONTENT,
                    sizeof(DESCRIPTOR_CONTENT) - 1U);
                descriptor_close_status = file_close_descriptor(file_descriptor);
                file_descriptor = -1;
            }
            existing_read_status = file_read_all(first_candidate_path->c_str(),
                existing_contents);
            created_read_status = file_read_all(expected_second_path->c_str(),
                created_contents);
            existing_contents_unchanged = (existing_contents == EXISTING_CONTENT);
            descriptor_contents_match = (created_contents == DESCRIPTOR_CONTENT);
            output_path_matches_retry = file_path_equal(output_path.c_str(),
                expected_second_path->c_str());
        }
    }
    file_temp_entropy_for_test = ft_nullptr;
    if (file_descriptor >= 0)
        descriptor_close_status = file_close_descriptor(file_descriptor);
    if (directory_created == FT_TRUE)
        directory_cleanup_status = file_delete_recursive(directory_path.c_str());
    delete first_candidate_path;
    delete expected_second_path;
    output_path_destroy_status = output_path.destroy();
    existing_contents_destroy_status = existing_contents.destroy();
    created_contents_destroy_status = created_contents.destroy();
    directory_path_destroy_status = directory_path.destroy();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, directory_path_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, directory_create_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_path_initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, existing_contents_initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, created_contents_initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, existing_write_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, secure_temp_status);
    FT_ASSERT_EQ(2U, requests_observed);
    FT_ASSERT_EQ(FT_TRUE, existing_contents_unchanged);
    FT_ASSERT_EQ(FT_TRUE, output_path_matches_retry);
    FT_ASSERT_EQ(FT_TRUE, descriptor_was_opened);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, descriptor_write_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, descriptor_close_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, existing_read_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, created_read_status);
    FT_ASSERT_EQ(FT_TRUE, descriptor_contents_match);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, directory_cleanup_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output_path_destroy_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, existing_contents_destroy_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, created_contents_destroy_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, directory_path_destroy_status);
    return (1);
}
