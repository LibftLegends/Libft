#include "../../../Modules/Encryption/encryption.hpp"
#include "../../../Modules/Basic/basic.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>

int main()
{
    using clock = std::chrono::steady_clock;
    // AES-128 example from FIPS 197.
    const uint8_t key[16] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
    };
    const uint8_t plaintext[16] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff
    };
    const uint8_t ciphertext[16] = {
        0x69, 0xc4, 0xe0, 0xd8, 0x6a, 0x7b, 0x04, 0x30,
        0xd8, 0xcd, 0xb7, 0x80, 0x70, 0xb4, 0xc5, 0x5a
    };
    constexpr ft_size_t PASSES = 200000;
    uint8_t block[16];
    ft_memcpy(block, ciphertext, sizeof(block));
    aes_decrypt_software(block, key);
    if (ft_memcmp(block, plaintext, sizeof(block)) != 0)
        return (1);

    ft_size_t pass_index = 0;
    const auto start = clock::now();
    while (pass_index < PASSES)
    {
        aes_decrypt_software(block, key);
        ++pass_index;
    }
    const auto elapsed = clock::now() - start;
    uint32_t checksum = 0;
    ft_size_t block_index = 0;
    while (block_index < sizeof(block))
    {
        checksum = checksum * 31U + block[block_index];
        ++block_index;
    }
    std::printf("AES-128 inverse %.3f ns/block, checksum %" PRIu32 "\n",
        std::chrono::duration<double, std::nano>(elapsed).count() / PASSES,
        checksum);
    return (0);
}
