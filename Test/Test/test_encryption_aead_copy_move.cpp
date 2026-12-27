#include "../test_internal.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif
#define private public
#define protected public
#include "../../Modules/Encryption/encryption.hpp"
#undef private
#undef protected
#include "../../Modules/Networking/openssl_support.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <atomic>
#include <chrono>
#include <thread>

#if NETWORKING_HAS_OPENSSL

static void fill_sequence(unsigned char *buffer, size_t length)
{
    size_t index;
    unsigned char value;

    index = 0;
    value = 1;
    while (index < length)
    {
        buffer[index] = value;
        value = static_cast<unsigned char>(value + 1);
        index++;
    }
    return ;
}

static void wait_for_lock(std::atomic<bool> &flag)
{
    while (!flag.load())
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    return ;
}

static int64_t encrypt_small_message(encryption_aead_context &context,
        unsigned char *ciphertext, unsigned char *authentication_tag,
        size_t &output_length)
{
    unsigned char plaintext[6];
    std::chrono::steady_clock::time_point start_time;
    std::chrono::steady_clock::time_point end_time;

    plaintext[0] = 's';
    plaintext[1] = 'e';
    plaintext[2] = 'c';
    plaintext[3] = 'r';
    plaintext[4] = 'e';
    plaintext[5] = 't';
    start_time = std::chrono::steady_clock::now();
    output_length = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.update(plaintext, 6, ciphertext, output_length));
    FT_ASSERT_EQ(static_cast<size_t>(6), output_length);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.finalize(authentication_tag, 16));
    end_time = std::chrono::steady_clock::now();
    return (std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count());
}

FT_TEST(test_encryption_aead_thread_safe_contexts_have_independent_mutexes)
{
    encryption_aead_context first;
    encryption_aead_context second;
    unsigned char key[16];
    unsigned char iv[12];
    std::atomic<bool> lock_acquired(false);
    std::atomic<bool> release_lock(false);
    std::atomic<int> lock_result(FT_ERR_SUCCESS);
    std::thread locker_thread;
    unsigned char ciphertext[8];
    unsigned char authentication_tag[16];
    size_t output_length;
    int64_t duration_ms;

    fill_sequence(key, 16);
    fill_sequence(iv, 12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize_encrypt(key, 16, iv, 12));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize_encrypt(key, 16, iv, 12));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.enable_thread_safety());
    locker_thread = std::thread([&first, &lock_acquired, &release_lock, &lock_result]() -> void {
        pt_recursive_mutex *mutex = first._mutex;
        if (mutex == ft_nullptr)
            return ;
        lock_result.store(mutex->lock());
        lock_acquired.store(true);
        if (lock_result.load() != FT_ERR_SUCCESS)
            return ;
        while (!release_lock.load())
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        mutex->unlock();
    });
    wait_for_lock(lock_acquired);
    duration_ms = encrypt_small_message(second, ciphertext, authentication_tag, output_length);
    release_lock.store(true);
    locker_thread.join();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lock_result.load());
    FT_ASSERT(duration_ms < 200);
    FT_ASSERT_EQ(static_cast<size_t>(6), output_length);
    return (1);
}

FT_TEST(test_encryption_aead_thread_safety_toggle_round_trip)
{
    encryption_aead_context context;
    unsigned char key[16];
    unsigned char iv[12];
    unsigned char ciphertext[8];
    unsigned char authentication_tag[16];
    size_t output_length;
    int64_t duration_ms;

    fill_sequence(key, 16);
    fill_sequence(iv, 12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.initialize_encrypt(key, 16, iv, 12));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.enable_thread_safety());
    FT_ASSERT(context.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.disable_thread_safety());
    FT_ASSERT(!context.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.enable_thread_safety());
    duration_ms = encrypt_small_message(context, ciphertext, authentication_tag, output_length);
    FT_ASSERT(duration_ms < 200);
    FT_ASSERT_EQ(static_cast<size_t>(6), output_length);
    return (1);
}

FT_TEST(test_encryption_aead_default_iv_known_answer_and_bad_tag_cleanup)
{
    const uint8_t key[16]{};
    const uint8_t iv[12]{};
    const uint8_t plaintext[16]{};
    const uint8_t expected_ciphertext[16] = {
        0x03, 0x88, 0xda, 0xce, 0x60, 0xb6, 0xa3, 0x92,
        0xf3, 0x28, 0xc2, 0xb9, 0x71, 0xb2, 0xfe, 0x78
    };
    const uint8_t expected_tag[16] = {
        0xab, 0x6e, 0x47, 0xd4, 0x2c, 0xec, 0x13, 0xbd,
        0xf5, 0x3a, 0x67, 0xb2, 0x12, 0x57, 0xbd, 0xdf
    };
    uint8_t ciphertext[16];
    uint8_t tag[16];
    uint8_t recovered[18];
    FT_ASSERT_EQ(FT_TRUE, encryption_aead_encrypt(key, sizeof(key), iv, sizeof(iv),
        ft_nullptr, 0, plaintext, sizeof(plaintext), ciphertext, tag, sizeof(tag)));
    FT_ASSERT_EQ(0, ft_memcmp(ciphertext, expected_ciphertext, sizeof(ciphertext)));
    FT_ASSERT_EQ(0, ft_memcmp(tag, expected_tag, sizeof(tag)));
    FT_ASSERT_EQ(FT_TRUE, encryption_aead_decrypt(key, sizeof(key), iv, sizeof(iv),
        ft_nullptr, 0, ciphertext, sizeof(ciphertext), tag, sizeof(tag), recovered + 1U));
    FT_ASSERT_EQ(0, ft_memcmp(recovered + 1U, plaintext, sizeof(plaintext)));

    const uint8_t nonzero_plaintext[16] = {1, 2, 3};
    const uint8_t second_iv[12] = {1};
    FT_ASSERT_EQ(FT_TRUE, encryption_aead_encrypt(key, sizeof(key), second_iv, sizeof(second_iv),
        ft_nullptr, 0, nonzero_plaintext, sizeof(nonzero_plaintext), ciphertext, tag, sizeof(tag)));
    tag[0] ^= 1U;
    ft_memset(recovered, 0xa5, sizeof(recovered));
    FT_ASSERT_EQ(FT_FALSE, encryption_aead_decrypt(key, sizeof(key), second_iv, sizeof(second_iv),
        ft_nullptr, 0, ciphertext, sizeof(ciphertext), tag, sizeof(tag), recovered + 1U));
    FT_ASSERT_EQ(0, ft_memcmp(recovered + 1U, plaintext, sizeof(plaintext)));
    FT_ASSERT_EQ(0xa5U, recovered[0]);
    FT_ASSERT_EQ(0xa5U, recovered[17]);
    return (1);
}

FT_TEST(test_encryption_aead_validates_lengths_and_recovers_from_invalid_arguments)
{
    const uint8_t key[16]{};
    const uint8_t iv[16]{};
    const uint8_t plaintext[1] = {0x62};
    const ft_size_t unrepresentable_length = UINT64_C(1) << 32U;
    uint8_t ciphertext[1];
    uint8_t recovered[1];
    uint8_t tag[16];
    ft_size_t written = 0;
    encryption_aead_context context;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, context._initialised_state);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, context.initialize_encrypt(key, sizeof(key),
        iv, unrepresentable_length + 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.initialize_encrypt(key, sizeof(key),
        iv, sizeof(iv)));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, context.update_aad(plaintext, unrepresentable_length));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, context.update(plaintext, unrepresentable_length,
        ciphertext, written));
    FT_ASSERT_EQ(0U, written);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, context.update(plaintext, sizeof(plaintext),
        ft_nullptr, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.update(plaintext, sizeof(plaintext),
        ciphertext, written));
    FT_ASSERT_EQ(sizeof(plaintext), written);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, context.finalize(ft_nullptr, sizeof(tag)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.finalize(tag, sizeof(tag)));
    FT_ASSERT_EQ(FT_TRUE, encryption_aead_decrypt(key, sizeof(key), iv, sizeof(iv),
        ft_nullptr, 0, ciphertext, written, tag, sizeof(tag), recovered));
    FT_ASSERT_EQ(plaintext[0], recovered[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.initialize_encrypt(key, sizeof(key), iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, context.finalize(tag, sizeof(tag)));
    return (1);
}

#endif
