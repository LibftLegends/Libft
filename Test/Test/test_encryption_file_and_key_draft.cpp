#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Encryption/encryption.hpp"
#include <cstring>

#include "../../Modules/Encryption/encryption_file_test.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "test_isolated_case.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cstdio>

namespace
{
struct save_file
{
    char path[512]{};
    int32_t create()
    {
        const auto fd = test_create_temp_file_from_template(path, sizeof(path), "save_XXXXXX");
        if (fd < 0)
            return (0);
        return (file_close_descriptor(fd) == FT_ERR_SUCCESS);
    }
    ft_size_t read(void *bytes, ft_size_t size)
    {
        FILE *file = std::fopen(path, "rb");
        if (!file)
            return (FT_SYSTEM_SIZE_MAX);
        const auto count = std::fread(bytes, 1, size, file);
        std::fclose(file);
        return (count);
    }
    ~save_file()
    {
        su_reset_write_syscall_hook();
        be_set_save_game_hooks(ft_nullptr, ft_nullptr);
        if (path[0])
            std::remove(path);
    }
};
thread_local int32_t calls;
thread_local const uint8_t *first;
thread_local ft_bool advanced;
int64_t sliced_write(int32_t fd, const void *input, ft_size_t count)
{
    const auto *bytes = static_cast<const uint8_t *>(input);
    ++calls;
    if (calls == 1 && count == 4U)
    {
        first = bytes;
        count = 2U;
    }
    else if (calls == 2 && count == 2U && first && bytes == first + 2U)
        advanced = FT_TRUE;
    int64_t result = 0;
    if (cmp_write(fd, bytes, count, &result) != FT_ERR_SUCCESS)
        return (-1);
    return (result);
}
}

int32_t save_arguments_child(int32_t id)
{
    if (id == 26)
    {
        char bytes[] = "text";
        char *data = bytes;
        if (be_decrypt_data(&data, ft_nullptr) || data != bytes || std::memcmp(data, "text", 5U))
            return (3);
        return (0);
    }
    save_file file;
    if (!file.create())
        return (4);
    parser_heap heap;
    if (!heap.begin())
        return (5);
    calls = 0;
    be_set_save_game_hooks([](const char *, int32_t, mode_t) -> int32_t {
        ++calls;
        return (-1);
    }, ft_nullptr);
    const char *path = file.path;
    const char *text = "data";
    const char *secret = "key";
    if (id == 23)
        path = ft_nullptr;
    if (id == 24)
        text = ft_nullptr;
    if (id == 25)
        secret = ft_nullptr;
    const auto status = be_save_game(path, text, secret);
    if (calls || heap.control.allocation_attempts || status != FT_ERR_INVALID_ARGUMENT)
        return (6);
    return (0);
}

// EFK-08
FT_TEST(test_encryption_efk_08)
{
    save_file file;
    FT_ASSERT(file.create());
    encryption_file_probe::trace log(0);
    calls = 0;
    be_set_save_game_hooks(ft_nullptr, [](int32_t, const void *, ft_size_t count) -> int64_t {
        ++calls;
        if (count != 4U)
            return (0);
        return (2);
    });
    FT_ASSERT_EQ(FT_ERR_IO, be_save_game(file.path, "data", "key"));
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(1, log.closes);
    return (1);
}

// EFK-13
FT_TEST(test_encryption_efk_13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    encryption_file_probe::trace log(1);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT(!encryption_generate_symmetric_key(32U));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, log.calls);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(32U, heap.control.denied_size);
    return (1);
}

// EFK-14
FT_TEST(test_encryption_efk_14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    encryption_file_probe::trace log(1);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT(!encryption_generate_symmetric_key(0U));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, log.calls);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    return (1);
}

// EFK-15
FT_TEST(test_encryption_efk_15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    encryption_file_probe::trace log(1);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT(!encryption_generate_initialization_vector(0U));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, log.calls);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    return (1);
}

// EFK-16
FT_TEST(test_encryption_efk_16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    encryption_file_probe::trace log(1);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT(!encryption_generate_initialization_vector(12U));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, log.calls);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(12U, heap.control.denied_size);
    return (1);
}

// EFK-30
FT_TEST(test_encryption_efk_30)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    encryption_file_probe::trace log(1);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT(!encryption_generate_symmetric_key(32U));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1, log.calls);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(32U, log.wiped[0]);
    return (1);
}

// EFK-31
FT_TEST(test_encryption_efk_31)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    encryption_file_probe::trace log(1);
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT(!encryption_generate_initialization_vector(12U));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1, log.calls);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(12U, log.wiped[0]);
    return (1);
}

// EFK-19
FT_TEST(test_encryption_efk_19)
{
    save_file file;
    FT_ASSERT(file.create());
    const uint8_t expected[] = {0xeaU, 0xa6U, 0x97U, 0x90U};
    uint8_t result[5]{};
    calls = 0;
    first = ft_nullptr;
    advanced = FT_FALSE;
    su_set_write_syscall_hook(sliced_write);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, be_save_game(file.path, "data", "key"));
    FT_ASSERT_EQ(2, calls);
    FT_ASSERT(advanced);
    FT_ASSERT_EQ(4U, file.read(result, sizeof(result)));
    FT_ASSERT_EQ(0, std::memcmp(result, expected, 4U));
    return (1);
}

// EFK-20
FT_TEST(test_encryption_efk_20)
{
    save_file file;
    FT_ASSERT(file.create());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    encryption_file_probe::trace log(0);
    log.fail_close = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, be_save_game(file.path, "data", "key"));
    FT_ASSERT_EQ(1, log.closes);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// EFK-22
FT_TEST(test_encryption_efk_22)
{
    save_file file;
    FT_ASSERT(file.create());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, be_save_game(file.path, "", "key"));
    uint8_t single = 0;
    FT_ASSERT_EQ(0U, file.read(&single, 1U));
    return (1);
}

// EFK-23
FT_TEST(test_encryption_efk_23)
{
    FT_ASSERT_EQ(0, run_isolated_case(23, isolated_save_arguments));
    return (1);
}

// EFK-24
FT_TEST(test_encryption_efk_24)
{
    FT_ASSERT_EQ(0, run_isolated_case(24, isolated_save_arguments));
    return (1);
}

// EFK-25
FT_TEST(test_encryption_efk_25)
{
    FT_ASSERT_EQ(0, run_isolated_case(25, isolated_save_arguments));
    return (1);
}

// EFK-26
FT_TEST(test_encryption_efk_26)
{
    FT_ASSERT_EQ(0, run_isolated_case(26, isolated_save_arguments));
    return (1);
}

// EFK-27
FT_TEST(test_encryption_efk_27)
{
    save_file file;
    FT_ASSERT(file.create());
    const char text[] = {'a', static_cast<char>(199U), 'z', 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, be_save_game(file.path, text, "key"));
    char bytes[4]{};
    FT_ASSERT_EQ(3U, file.read(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(0, bytes[1]);
    char *data = bytes;
    FT_ASSERT(be_decrypt_data(&data, "key", 3U) == &data);
    FT_ASSERT_EQ(0, std::memcmp(text, data, 3U));
    return (1);
}

// EFK-28
FT_TEST(test_encryption_efk_28)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    encryption_file_probe::trace log(0);
    const auto *key = be_get_encryption_key();
    FT_ASSERT(key);
    FT_ASSERT_EQ(2, log.calls);
    FT_ASSERT_EQ(0, std::memcmp(key, "BBBBBCCCCCCCCCCCCCCCCCCCCCCCCCCC", 33U));
    cma_free(const_cast<char *>(key));
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// EFK-29
FT_TEST(test_encryption_efk_29)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    encryption_file_probe::trace log(2);
    FT_ASSERT(!be_get_encryption_key());
    FT_ASSERT_EQ(2, log.calls);
    FT_ASSERT_EQ(48U, log.wiped[0]);
    FT_ASSERT_EQ(33U, log.wiped[1]);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// EFK-32
FT_TEST(test_encryption_efk_32)
{
    encryption_file_probe::trace log(1);
    uint8_t bytes[12]{};
    FT_ASSERT_EQ(FT_ERR_INTERNAL, encryption_fill_secure_buffer(bytes, 12U));
    FT_ASSERT_EQ(1, log.calls);
    return (1);
}
