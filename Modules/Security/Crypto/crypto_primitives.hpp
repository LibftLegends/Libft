#ifndef CRYPTO_PRIMITIVES_HPP
#define CRYPTO_PRIMITIVES_HPP

#include "../../Core/Basic/basic.hpp"
#include <cstdint>

int32_t crypto_secure_wipe(void *buffer, ft_size_t buffer_size) noexcept;

struct crypto_hkdf_sha256_label;

class crypto_sha256
{
    private:
        uint8_t _initialised_state;
        uint32_t _hash[8];
        uint8_t _buffer[64];
        ft_size_t _buffer_size;
        uint64_t _message_length_bytes;

        void process_block(const uint8_t block[64]) noexcept;
        void copy_hmac_prefix(const crypto_sha256 &prefix) noexcept;
        friend int32_t crypto_hkdf_sha256_expand(const uint8_t pseudorandom_key[32],
            const uint8_t *info, ft_size_t info_length, uint8_t *output,
            ft_size_t output_length) noexcept;
        friend int32_t crypto_hkdf_sha256_expand_labels(const uint8_t pseudorandom_key[32],
            const crypto_hkdf_sha256_label *labels, ft_size_t label_count) noexcept;

    public:
        crypto_sha256() noexcept;
        crypto_sha256(const crypto_sha256 &other) noexcept = delete;
        crypto_sha256(crypto_sha256 &&other) noexcept = delete;
        ~crypto_sha256() noexcept;

        crypto_sha256 &operator=(const crypto_sha256 &other) noexcept = delete;
        crypto_sha256 &operator=(crypto_sha256 &&other) noexcept = delete;

        int32_t initialize() noexcept;
        int32_t destroy() noexcept;
        int32_t move(crypto_sha256 &other) noexcept;
        int32_t update(const void *data, ft_size_t length) noexcept;
        int32_t final(uint8_t digest[32]) noexcept;
#ifdef LIBFT_TEST_BUILD
        ft_bool test_state_is_wiped() const noexcept;
        uint8_t test_state() const noexcept { return (this->_initialised_state); }
        ft_bool test_has_prefix() const noexcept
        {
            return (this->_message_length_bytes == 1U && this->_buffer_size == 1U
                && this->_buffer[0] == 'a');
        }
        static inline thread_local void (*test_on_destroy)(const crypto_sha256 &){};
#endif
};

int32_t crypto_sha256_hash(const void *data, ft_size_t length,
    uint8_t digest[32]) noexcept;

int32_t crypto_hmac_sha256(const uint8_t *key, ft_size_t key_length,
    const void *data, ft_size_t data_length, uint8_t digest[32]) noexcept;

int32_t crypto_hkdf_sha256_extract(const uint8_t *salt, ft_size_t salt_length,
    const uint8_t *input_key_material, ft_size_t input_key_material_length,
    uint8_t pseudorandom_key[32]) noexcept;

int32_t crypto_hkdf_sha256_expand(const uint8_t pseudorandom_key[32],
    const uint8_t *info, ft_size_t info_length, uint8_t *output,
    ft_size_t output_length) noexcept;

#endif
