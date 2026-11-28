#include "../test_internal.hpp"
#include "../../Modules/Encryption/encryption.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include <atomic>
#include <thread>

static ft_bool g_first_encrypt_invoked = FT_FALSE;
static ft_bool g_first_decrypt_invoked = FT_FALSE;
static ft_bool g_second_encrypt_invoked = FT_FALSE;
static ft_bool g_second_decrypt_invoked = FT_FALSE;

static void encryption_test_first_encrypt_hook(uint8_t *block_buffer, const uint8_t *key_buffer)
{
    ft_size_t index;

    g_first_encrypt_invoked = FT_TRUE;
    index = 0;
    while (index < 16U)
    {
        block_buffer[index] ^= static_cast<uint8_t>(0x11U);
        block_buffer[index] ^= key_buffer[index];
        index++;
    }
    return ;
}

static void encryption_test_first_decrypt_hook(uint8_t *block_buffer, const uint8_t *key_buffer)
{
    ft_size_t index;

    g_first_decrypt_invoked = FT_TRUE;
    index = 0;
    while (index < 16U)
    {
        block_buffer[index] ^= key_buffer[index];
        block_buffer[index] ^= static_cast<uint8_t>(0x11U);
        index++;
    }
    return ;
}

static void encryption_test_second_encrypt_hook(uint8_t *block_buffer, const uint8_t *key_buffer)
{
    ft_size_t index;

    g_second_encrypt_invoked = FT_TRUE;
    index = 0;
    while (index < 16U)
    {
        block_buffer[index] ^= static_cast<uint8_t>(0x55U);
        block_buffer[index] ^= key_buffer[index];
        index++;
    }
    return ;
}

static void encryption_test_second_decrypt_hook(uint8_t *block_buffer, const uint8_t *key_buffer)
{
    ft_size_t index;

    g_second_decrypt_invoked = FT_TRUE;
    index = 0;
    while (index < 16U)
    {
        block_buffer[index] ^= key_buffer[index];
        block_buffer[index] ^= static_cast<uint8_t>(0x55U);
        index++;
    }
    return ;
}

FT_TEST(test_encryption_block_hooks_can_be_swapped_at_runtime)
{
    uint8_t key_buffer[16];
    uint8_t plaintext_buffer[16];
    uint8_t cipher_buffer[16];
    uint8_t expected_first_cipher[16];
    uint8_t expected_second_cipher[16];
    uint8_t expected_software_cipher[16];
    s_encryption_block_hooks block_hooks;
    s_encryption_block_hooks queried_hooks;
    ft_string algorithm_name;
    ft_size_t index;

    encryption_clear_block_hooks();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, algorithm_name.initialize());
    index = 0;
    while (index < 16U)
    {
        key_buffer[index] = static_cast<uint8_t>(index);
        plaintext_buffer[index] = static_cast<uint8_t>(index * 3U + 1U);
        expected_first_cipher[index] = plaintext_buffer[index];
        expected_second_cipher[index] = plaintext_buffer[index];
        expected_software_cipher[index] = plaintext_buffer[index];
        cipher_buffer[index] = plaintext_buffer[index];
        index++;
    }

    block_hooks.encrypt = encryption_test_first_encrypt_hook;
    block_hooks.decrypt = encryption_test_first_decrypt_hook;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(block_hooks, "first-block-cipher"));
    encryption_get_block_hooks(queried_hooks);
    FT_ASSERT_EQ(true, queried_hooks.encrypt == encryption_test_first_encrypt_hook);
    FT_ASSERT_EQ(true, queried_hooks.decrypt == encryption_test_first_decrypt_hook);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_get_block_cipher_name(algorithm_name));
    FT_ASSERT_EQ(0, ft_strcmp(algorithm_name.c_str(), "first-block-cipher"));

    aes_encrypt(expected_first_cipher, key_buffer);
    FT_ASSERT_EQ(FT_TRUE, g_first_encrypt_invoked);
    FT_ASSERT_EQ(FT_FALSE, g_second_encrypt_invoked);
    aes_decrypt(expected_first_cipher, key_buffer);
    FT_ASSERT_EQ(FT_TRUE, g_first_decrypt_invoked);
    index = 0;
    while (index < 16U)
    {
        FT_ASSERT_EQ(static_cast<int>(plaintext_buffer[index]), static_cast<int>(expected_first_cipher[index]));
        index++;
    }

    g_first_encrypt_invoked = FT_FALSE;
    g_first_decrypt_invoked = FT_FALSE;
    g_second_encrypt_invoked = FT_FALSE;
    g_second_decrypt_invoked = FT_FALSE;

    index = 0;
    while (index < 16U)
    {
        cipher_buffer[index] = plaintext_buffer[index];
        index++;
    }

    block_hooks.encrypt = encryption_test_second_encrypt_hook;
    block_hooks.decrypt = encryption_test_second_decrypt_hook;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(block_hooks, "second-block-cipher"));
    encryption_get_block_hooks(queried_hooks);
    FT_ASSERT_EQ(true, queried_hooks.encrypt == encryption_test_second_encrypt_hook);
    FT_ASSERT_EQ(true, queried_hooks.decrypt == encryption_test_second_decrypt_hook);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_get_block_cipher_name(algorithm_name));
    FT_ASSERT_EQ(0, ft_strcmp(algorithm_name.c_str(), "second-block-cipher"));

    aes_encrypt(cipher_buffer, key_buffer);
    FT_ASSERT_EQ(FT_FALSE, g_first_encrypt_invoked);
    FT_ASSERT_EQ(FT_TRUE, g_second_encrypt_invoked);
    index = 0;
    while (index < 16U)
    {
        expected_second_cipher[index] ^= static_cast<uint8_t>(0x55U);
        expected_second_cipher[index] ^= key_buffer[index];
        FT_ASSERT_EQ(static_cast<int>(expected_second_cipher[index]), static_cast<int>(cipher_buffer[index]));
        index++;
    }
    aes_decrypt(cipher_buffer, key_buffer);
    FT_ASSERT_EQ(FT_TRUE, g_second_decrypt_invoked);
    index = 0;
    while (index < 16U)
    {
        FT_ASSERT_EQ(static_cast<int>(plaintext_buffer[index]), static_cast<int>(cipher_buffer[index]));
        index++;
    }

    encryption_clear_block_hooks();
    g_second_encrypt_invoked = FT_FALSE;
    g_second_decrypt_invoked = FT_FALSE;
    index = 0;
    while (index < 16U)
    {
        cipher_buffer[index] = plaintext_buffer[index];
        expected_second_cipher[index] = plaintext_buffer[index];
        expected_software_cipher[index] = plaintext_buffer[index];
        index++;
    }
    aes_encrypt(cipher_buffer, key_buffer);
    aes_encrypt_software(expected_software_cipher, key_buffer);
    index = 0;
    while (index < 16U)
    {
        FT_ASSERT_EQ(static_cast<int>(expected_software_cipher[index]), static_cast<int>(cipher_buffer[index]));
        index++;
    }
    FT_ASSERT_EQ(FT_FALSE, g_second_encrypt_invoked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_get_block_cipher_name(algorithm_name));
    FT_ASSERT_EQ(0, ft_strcmp(algorithm_name.c_str(), "aes-128-ecb-base64"));
    return (1);
}

FT_TEST(test_encryption_block_hooks_name_reports_allocation_failure)
{
    const char long_name[] =
        "block-cipher-with-a-name-long-enough-to-grow-the-destination-buffer";
    const s_encryption_block_hooks hooks{};
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, long_name));

    cma_set_alloc_limit(1);
    const int32_t failure = encryption_get_block_cipher_name(name);
    cma_set_alloc_limit(0);
    const ft_bool retained_value = ft_strcmp(name.c_str(), "old") == 0;
    const int32_t retry = encryption_get_block_cipher_name(name);
    encryption_clear_block_hooks();

    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure);
    FT_ASSERT_EQ(FT_TRUE, retained_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(0, ft_strcmp(name.c_str(), long_name));
    return (1);
}

FT_TEST(test_encryption_block_hooks_concurrent_queries_return_complete_pairs)
{
    const s_encryption_block_hooks first = {
        {encryption_test_first_encrypt_hook}, {encryption_test_first_decrypt_hook}
    };
    const s_encryption_block_hooks second = {
        {encryption_test_second_encrypt_hook}, {encryption_test_second_decrypt_hook}
    };
    const char long_name[] =
        "second-block-cipher-with-a-longer-name-than-the-default-name";
    constexpr uint32_t ITERATIONS = 2000U;
    std::atomic<ft_bool> start{FT_FALSE};
    int32_t writer_status = FT_ERR_SUCCESS;
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
    encryption_clear_block_hooks();
    std::thread writer([&]() {
        while (!start.load(std::memory_order_acquire))
            std::this_thread::yield();
        uint32_t index = 0;
        while (index < ITERATIONS && writer_status == FT_ERR_SUCCESS)
        {
            writer_status = encryption_register_block_hooks(first);
            if (writer_status != FT_ERR_SUCCESS)
                break ;
            writer_status = encryption_register_block_hooks(second, long_name);
            encryption_clear_block_hooks();
            ++index;
        }
        return ;
    });

    start.store(FT_TRUE, std::memory_order_release);
    uint32_t index = 0;
    while (index < ITERATIONS)
    {
        s_encryption_block_hooks queried;
        encryption_get_block_hooks(queried);
        const ft_bool valid_pair =
            (queried.encrypt == first.encrypt && queried.decrypt == first.decrypt)
            || (queried.encrypt == second.encrypt && queried.decrypt == second.decrypt)
            || (queried.encrypt == ft_nullptr && queried.decrypt == ft_nullptr);
        if (!valid_pair || encryption_get_block_cipher_name(name) != FT_ERR_SUCCESS)
            break ;
        if (ft_strcmp(name.c_str(), "aes-128-ecb-base64") != 0
            && ft_strcmp(name.c_str(), long_name) != 0)
            break ;
        ++index;
    }
    writer.join();
    encryption_clear_block_hooks();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, writer_status);
    FT_ASSERT_EQ(ITERATIONS, index);
    return (1);
}
