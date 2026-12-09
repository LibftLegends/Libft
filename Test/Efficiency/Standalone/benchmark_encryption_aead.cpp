#include "../../../Modules/Encryption/encryption.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>

int main()
{
#if NETWORKING_HAS_OPENSSL
    constexpr uint32_t PASSES = 200000U;
    const uint8_t key[16]{};
    const uint8_t plaintext[64]{};
    uint8_t iv[12]{};
    uint8_t ciphertext[sizeof(plaintext)];
    uint8_t tag[16];
    uint32_t index = 0;
    uint32_t checksum = 0;
    const auto start = std::chrono::steady_clock::now();
    while (index < PASSES)
    {
        iv[0] = static_cast<uint8_t>(index);
        iv[1] = static_cast<uint8_t>(index >> 8U);
        iv[2] = static_cast<uint8_t>(index >> 16U);
        iv[3] = static_cast<uint8_t>(index >> 24U);
        if (!encryption_aead_encrypt(key, sizeof(key), iv, sizeof(iv), ft_nullptr, 0,
                plaintext, sizeof(plaintext), ciphertext, tag, sizeof(tag)))
            return (1);
        checksum += tag[index % sizeof(tag)];
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    uint8_t recovered[sizeof(plaintext)];
    if (!encryption_aead_decrypt(key, sizeof(key), iv, sizeof(iv), ft_nullptr, 0,
            ciphertext, sizeof(ciphertext), tag, sizeof(tag), recovered)
        || ft_memcmp(recovered, plaintext, sizeof(plaintext)) != 0)
        return (1);
    std::printf("AES-128-GCM 64 bytes %.3f us/message, checksum %" PRIu32 "\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / PASSES,
        checksum);
    return (0);
#else
    std::fprintf(stderr, "OpenSSL support is required.\n");
    return (1);
#endif
}
