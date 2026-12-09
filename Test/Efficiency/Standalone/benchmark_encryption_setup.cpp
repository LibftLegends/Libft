#include "../../../Modules/Encryption/encryption.hpp"
#include "../../../Modules/Errno/errno.hpp"
#include <chrono>
#include <cstdio>
#include <vector>

int main()
{
    using clock = std::chrono::steady_clock;
    constexpr ft_size_t PAYLOAD_SIZE = 1024U * 1024U;
    constexpr ft_size_t TRANSFORM_PASSES = 128U;
    std::vector<char> payload(PAYLOAD_SIZE + 1U, 'z');
    payload[PAYLOAD_SIZE] = '\0';
    char *buffer = payload.data();
    ft_size_t index = 0;
    const auto transform_start = clock::now();
    while (index < TRANSFORM_PASSES)
    {
        if (be_decrypt_data(&buffer, "key") != &buffer)
            return (1);
        if (index == 0 && static_cast<uint8_t>(payload[0]) != ('z' ^ 0x8eU))
            return (1);
        ++index;
    }
    const auto transform_elapsed = clock::now() - transform_start;
    index = 0;
    while (index < PAYLOAD_SIZE)
    {
        if (payload[index++] != 'z')
            return (1);
    }
    std::printf("legacy=%.3f us\n",
        std::chrono::duration<double, std::micro>(transform_elapsed).count() / TRANSFORM_PASSES);

#if NETWORKING_HAS_OPENSSL
    constexpr ft_size_t PROVIDER_PASSES = 4000U;
    const uint8_t key[] = {7, 8, 9};
    uint8_t digest[64]{};
    hmac_sha256(key, sizeof(key), "abc", 3, digest);
    index = 0;
    const auto hmac_start = clock::now();
    while (index < PROVIDER_PASSES)
    {
        hmac_sha256(key, sizeof(key), "abc", 3, digest);
        ++index;
    }
    const auto hmac_elapsed = clock::now() - hmac_start;
    index = 0;
    const auto blake_start = clock::now();
    while (index < PROVIDER_PASSES)
    {
        if (blake2b_hash("abc", 3, digest, 63) != FT_ERR_INVALID_ARGUMENT)
            return (1);
        ++index;
    }
    const auto blake_elapsed = clock::now() - blake_start;
    std::printf("hmac=%.3f us blake2-reject=%.3f us\n",
        std::chrono::duration<double, std::micro>(hmac_elapsed).count() / PROVIDER_PASSES,
        std::chrono::duration<double, std::micro>(blake_elapsed).count() / PROVIDER_PASSES);
#endif
    return (0);
}
