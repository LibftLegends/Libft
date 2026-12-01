#include "../../../Modules/Encryption/encryption.hpp"
#include "../../../Modules/Errno/errno.hpp"
#include "../../../Modules/RNG/rng_internal.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>

int main()
{
    constexpr uint32_t KEY_PAIRS = 256U;
    ft_seed_random_engine(1234U);
    uint64_t checksum = 0;
    uint32_t index = 0;
    const auto start = std::chrono::steady_clock::now();
    while (index < KEY_PAIRS)
    {
        uint64_t public_key;
        uint64_t private_key;
        uint64_t modulus;
        if (rsa_generate_key_pair(&public_key, &private_key, &modulus, 64) != FT_ERR_SUCCESS)
            return (1);
        checksum ^= modulus ^ public_key ^ private_key;
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    std::printf("Legacy RSA key generation %.3f us/pair, checksum %" PRIu64 "\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / KEY_PAIRS, checksum);
    return (0);
}
