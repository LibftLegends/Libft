#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Encryption/encryption.hpp"
#include <cstring>

#include "test_parser_dom_fixture.hpp"
#include "test_isolated_case.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"

namespace
{
constexpr uint8_t key[16] = {0x00U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U,
    0x08U, 0x09U, 0x0aU, 0x0bU, 0x0cU, 0x0dU, 0x0eU, 0x0fU};
constexpr uint8_t plain[16] = {0x00U, 0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U,
    0x88U, 0x99U, 0xaaU, 0xbbU, 0xccU, 0xddU, 0xeeU, 0xffU};
constexpr uint8_t cipher[16] = {0x69U, 0xc4U, 0xe0U, 0xd8U, 0x6aU, 0x7bU, 0x04U, 0x30U,
    0xd8U, 0xcdU, 0xb7U, 0x80U, 0x70U, 0xb4U, 0xc5U, 0x5aU};
thread_local int32_t calls;
void mark(uint8_t *block, const uint8_t *)
{
    ++calls;
    block[0] = 0x7bU;
}
struct registry_scope
{
    registry_scope() { calls = 0; encryption_clear_block_hooks(); }
    ~registry_scope()
    {
        pt_mutex_fail_lock_for_test = ft_nullptr;
        encryption_clear_block_hooks();
    }
};
}

int32_t dispatch_child(int32_t id)
{
    s_encryption_block_hooks hooks{};
    hooks.encrypt = mark;
    pt_mutex_fail_native_allocation_for_test = true;
    const auto status = encryption_register_block_hooks(hooks, "cold");
    const auto consumed = !pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = false;
    if (id != 1 || status != FT_ERR_NO_MEMORY || !consumed)
        return (3);
    if (encryption_register_block_hooks(hooks, "retry") != FT_ERR_SUCCESS)
        return (4);
    s_encryption_block_hooks result{};
    encryption_get_block_hooks(result);
    encryption_clear_block_hooks();
    if (result.encrypt != mark || result.decrypt)
        return (5);
    return (0);
}

// ENC-D01
FT_TEST(test_encryption_enc_d01)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, plain, sizeof(block));
    aes_encrypt_software(block, key);
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0, std::memcmp(block, cipher, 16U));
    return (1);
}

// ENC-D02
FT_TEST(test_encryption_enc_d02)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, cipher, sizeof(block));
    aes_decrypt_software(block, key);
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0, std::memcmp(block, plain, 16U));
    return (1);
}

// ENC-D03
FT_TEST(test_encryption_enc_d03)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, plain, sizeof(block));
    s_encryption_block_hooks hooks{};
    hooks.encrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "custom"));
    aes_encrypt(block, key);
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(0x7bU, block[0]);
    FT_ASSERT_EQ(0, std::memcmp(block + 1U, plain + 1U, 15U));
    return (1);
}

// ENC-D04
FT_TEST(test_encryption_enc_d04)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, cipher, sizeof(block));
    s_encryption_block_hooks hooks{};
    hooks.encrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "custom"));
    aes_decrypt(block, key);
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0, std::memcmp(block, plain, 16U));
    return (1);
}

// ENC-D05
FT_TEST(test_encryption_enc_d05)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, cipher, sizeof(block));
    s_encryption_block_hooks hooks{};
    hooks.decrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "custom"));
    aes_decrypt(block, key);
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(0x7bU, block[0]);
    FT_ASSERT_EQ(0, std::memcmp(block + 1U, cipher + 1U, 15U));
    return (1);
}

// ENC-D06
FT_TEST(test_encryption_enc_d06)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, plain, sizeof(block));
    s_encryption_block_hooks hooks{};
    hooks.decrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "custom"));
    aes_encrypt(block, key);
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0, std::memcmp(block, cipher, 16U));
    return (1);
}

// ENC-D07
FT_TEST(test_encryption_enc_d07)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, plain, sizeof(block));
    FT_ASSERT_EQ(FT_FALSE, encryption_try_block_encrypt(block, key));
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0, std::memcmp(block, plain, 16U));
    return (1);
}

// ENC-D08
FT_TEST(test_encryption_enc_d08)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, plain, sizeof(block));
    s_encryption_block_hooks hooks{};
    hooks.encrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "custom"));
    FT_ASSERT_EQ(FT_TRUE, encryption_try_block_encrypt(block, key));
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(0x7bU, block[0]);
    FT_ASSERT_EQ(0, std::memcmp(block + 1U, plain + 1U, 15U));
    return (1);
}

// ENC-D09
FT_TEST(test_encryption_enc_d09)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, cipher, sizeof(block));
    FT_ASSERT_EQ(FT_FALSE, encryption_try_block_decrypt(block, key));
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0, std::memcmp(block, cipher, 16U));
    return (1);
}

// ENC-D10
FT_TEST(test_encryption_enc_d10)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, cipher, sizeof(block));
    s_encryption_block_hooks hooks{};
    hooks.decrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "custom"));
    FT_ASSERT_EQ(FT_TRUE, encryption_try_block_decrypt(block, key));
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(0x7bU, block[0]);
    FT_ASSERT_EQ(0, std::memcmp(block + 1U, cipher + 1U, 15U));
    return (1);
}

// ENC-D11
FT_TEST(test_encryption_enc_d11)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, plain, sizeof(block));
    FT_ASSERT_EQ(FT_FALSE, encryption_try_hardware_aes_encrypt(block, key));
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0, std::memcmp(block, plain, 16U));
    return (1);
}

// ENC-D12
FT_TEST(test_encryption_enc_d12)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, plain, sizeof(block));
    s_encryption_block_hooks hooks{};
    hooks.encrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "custom"));
    FT_ASSERT_EQ(FT_TRUE, encryption_try_hardware_aes_encrypt(block, key));
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(0x7bU, block[0]);
    FT_ASSERT_EQ(0, std::memcmp(block + 1U, plain + 1U, 15U));
    return (1);
}

// ENC-D13
FT_TEST(test_encryption_enc_d13)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, cipher, sizeof(block));
    FT_ASSERT_EQ(FT_FALSE, encryption_try_hardware_aes_decrypt(block, key));
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0, std::memcmp(block, cipher, 16U));
    return (1);
}

// ENC-D14
FT_TEST(test_encryption_enc_d14)
{
    registry_scope cleanup;
    uint8_t block[16];
    std::memcpy(block, cipher, sizeof(block));
    s_encryption_block_hooks hooks{};
    hooks.decrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "custom"));
    FT_ASSERT_EQ(FT_TRUE, encryption_try_hardware_aes_decrypt(block, key));
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(0x7bU, block[0]);
    FT_ASSERT_EQ(0, std::memcmp(block + 1U, cipher + 1U, 15U));
    return (1);
}

// ENC-D15
FT_TEST(test_encryption_enc_d15)
{
    registry_scope cleanup;
    s_encryption_block_hooks hooks{};
    hooks.encrypt = mark;
    hooks.decrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "pair"));
    ft_string out;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string::assign",
        "ft_string::assign", [&]() { (void)encryption_get_block_cipher_name(out); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-D16
FT_TEST(test_encryption_enc_d16)
{
    registry_scope cleanup;
    s_encryption_block_hooks hooks{};
    hooks.encrypt = mark;
    hooks.decrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "pair"));
    ft_string out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_string::assign",
        "ft_string::assign", [&]() { (void)encryption_get_block_cipher_name(out); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-D18
FT_TEST(test_encryption_enc_d18)
{
    FT_ASSERT_EQ(0, run_isolated_case(1, isolated_dispatch));
    return (1);
}

// ENC-D17
FT_TEST(test_encryption_enc_d17)
{
    registry_scope cleanup;
    s_encryption_block_hooks hooks{};
    hooks.encrypt = mark;
    hooks.decrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "pair"));
    s_encryption_block_hooks replacement{};
    char text[4096];
    std::memset(text, 'x', sizeof(text));
    text[4095] = 0;
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, encryption_register_block_hooks(replacement, text));
        FT_ASSERT(heap.control.denied_size >= sizeof(text));
    }
    s_encryption_block_hooks actual{};
    encryption_get_block_hooks(actual);
    FT_ASSERT(actual.encrypt == mark && actual.decrypt == mark);
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_get_block_cipher_name(name));
    FT_ASSERT_EQ(0, std::strcmp("pair", name.c_str()));
    return (1);
}

// ENC-D19
FT_TEST(test_encryption_enc_d19)
{
    registry_scope cleanup;
    s_encryption_block_hooks hooks{};
    hooks.encrypt = mark;
    hooks.decrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "pair"));
    s_encryption_block_hooks replacement{};
    pt_mutex_fail_lock_for_test = encryption_registry_mutex_for_test();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, encryption_register_block_hooks(replacement, "new"));
    FT_ASSERT(!pt_mutex_fail_lock_for_test);
    s_encryption_block_hooks actual{};
    encryption_get_block_hooks(actual);
    FT_ASSERT(actual.encrypt == mark && actual.decrypt == mark);
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_get_block_cipher_name(name));
    FT_ASSERT_EQ(0, std::strcmp("pair", name.c_str()));
    return (1);
}

// ENC-D20
FT_TEST(test_encryption_enc_d20)
{
    registry_scope cleanup;
    s_encryption_block_hooks hooks{};
    hooks.encrypt = mark;
    hooks.decrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "pair"));
    ft_string out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize("prior"));
    pt_mutex_fail_lock_for_test = encryption_registry_mutex_for_test();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, encryption_get_block_cipher_name(out));
    FT_ASSERT(!pt_mutex_fail_lock_for_test);
    FT_ASSERT_EQ(0, std::strcmp(out.c_str(), "prior"));
    s_encryption_block_hooks actual{};
    encryption_get_block_hooks(actual);
    FT_ASSERT(actual.encrypt == mark && actual.decrypt == mark);
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_get_block_cipher_name(name));
    FT_ASSERT_EQ(0, std::strcmp("pair", name.c_str()));
    return (1);
}

// ENC-D21
FT_TEST(test_encryption_enc_d21)
{
    registry_scope cleanup;
    s_encryption_block_hooks hooks{};
    hooks.encrypt = mark;
    hooks.decrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "pair"));
    pt_mutex_fail_lock_for_test = encryption_registry_mutex_for_test();
    encryption_get_block_hooks(hooks);
    FT_ASSERT(!pt_mutex_fail_lock_for_test);
    FT_ASSERT(!hooks.encrypt && !hooks.decrypt);
    s_encryption_block_hooks actual{};
    encryption_get_block_hooks(actual);
    FT_ASSERT(actual.encrypt == mark && actual.decrypt == mark);
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_get_block_cipher_name(name));
    FT_ASSERT_EQ(0, std::strcmp("pair", name.c_str()));
    return (1);
}

// ENC-D22
FT_TEST(test_encryption_enc_d22)
{
    registry_scope cleanup;
    s_encryption_block_hooks hooks{};
    hooks.encrypt = mark;
    hooks.decrypt = mark;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_register_block_hooks(hooks, "pair"));
    pt_mutex_fail_lock_for_test = encryption_registry_mutex_for_test();
    encryption_clear_block_hooks();
    FT_ASSERT(!pt_mutex_fail_lock_for_test);
    s_encryption_block_hooks actual{};
    encryption_get_block_hooks(actual);
    FT_ASSERT(actual.encrypt == mark && actual.decrypt == mark);
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encryption_get_block_cipher_name(name));
    FT_ASSERT_EQ(0, std::strcmp("pair", name.c_str()));
    return (1);
}
