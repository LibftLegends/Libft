#include "../test_internal.hpp"
#include "../../Modules/Encryption/encryption.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstdio>
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Encryption/encryption_file_test.hpp"
#include "../../Modules/File/file_utils.hpp"

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static int mock_open_failure(const char *path_name, int flags, mode_t mode)
{
    (void)path_name;
    (void)flags;
    (void)mode;
    return (-1);
}

static int64_t mock_write_failure(int file_descriptor, const void *buffer,
    ft_size_t count)
{
    (void)file_descriptor;
    (void)buffer;
    (void)count;
    return (-1);
}

FT_TEST(test_be_get_encryption_key_allocation_failure_sets_errno)
{
    const char *key;

    cma_set_alloc_limit(1);
    key = be_get_encryption_key();
    FT_ASSERT_EQ(ft_nullptr, key);
    cma_set_alloc_limit(0);
    return (1);
}

FT_TEST(test_be_save_game_allocation_failure_sets_errno)
{
    int save_result;

    cma_set_alloc_limit(1);
    save_result = be_save_game("be_save_game_alloc.txt", "data", "key");
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, save_result);
    cma_set_alloc_limit(0);
    return (1);
}

FT_TEST(test_be_save_game_open_failure_sets_errno)
{
    int save_result;

    be_set_save_game_hooks(mock_open_failure, ft_nullptr);
    save_result = be_save_game("be_save_game_open.txt", "data", "key");
    be_set_save_game_hooks(ft_nullptr, ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, save_result);
    return (1);
}

FT_TEST(test_be_save_game_write_failure_sets_errno)
{
    char path[512]{};
    const auto fd = test_create_temp_file_from_template(path, sizeof(path), "save_failure_XXXXXX");
    FT_ASSERT(fd >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(fd));
    parser_heap heap;
    FT_ASSERT(heap.begin());
    encryption_file_probe::trace log;
    int32_t save_result;

    be_set_save_game_hooks(ft_nullptr, mock_write_failure);
    save_result = be_save_game(path, "data", "key");
    be_set_save_game_hooks(ft_nullptr, ft_nullptr);
    std::remove(path);
    FT_ASSERT_EQ(1, log.closes);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_IO, save_result);
    return (1);
}

FT_TEST(test_be_decrypt_data_null_input_sets_errno)
{
    char *missing_buffer = ft_nullptr;
    char **wrapper = &missing_buffer;

    FT_ASSERT_EQ(ft_nullptr, be_decrypt_data(ft_nullptr, "key"));
    FT_ASSERT_EQ(ft_nullptr, be_decrypt_data(wrapper, "key"));
    return (1);
}

FT_TEST(test_be_save_game_preserves_the_legacy_bytes_across_word_boundaries)
{
    const char *filename = "be_legacy_bytes.bin";
    const char key[] = "key";
    char original[] = "0123456789abcdefg";
    unsigned char expected[sizeof(original) - 1U];
    uint32_t hash = 5381U;
    ft_size_t index = 0;
    while (index < sizeof(key) - 1U)
        hash = hash * 33U + static_cast<uint8_t>(key[index++]);
    index = 0;
    while (index < sizeof(expected))
    {
        expected[index] = static_cast<uint8_t>(original[index]) ^ static_cast<uint8_t>(hash >> (index % 8U));
        ++index;
    }
    const int32_t save_status = be_save_game(filename, original, key);
    FILE *file = std::fopen(filename, "rb");
    unsigned char actual[sizeof(expected)];
    ft_size_t actual_size = 0;
    if (file != ft_nullptr)
    {
        actual_size = std::fread(actual, 1, sizeof(actual), file);
        std::fclose(file);
    }
    std::remove(filename);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, save_status);
    FT_ASSERT_EQ(sizeof(expected), actual_size);
    FT_ASSERT_EQ(0, ft_memcmp(actual, expected, sizeof(expected)));

    char *in_place = original;
    FT_ASSERT(be_decrypt_data(&in_place, key) == &in_place);
    FT_ASSERT_EQ(0, ft_memcmp(original, expected, sizeof(expected)));
    FT_ASSERT_EQ('\0', original[sizeof(original) - 1U]);
    return (1);
}
