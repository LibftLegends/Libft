#include "../test_internal.hpp"
#include "../../Modules/Encryption/encryption.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#if NETWORKING_HAS_OPENSSL
FT_TEST(test_encryption_provider_hmac_empty_key_and_stream_reinitialization)
{
    const uint8_t expected[] = {0xb6, 0x13, 0x67, 0x9a, 0x08, 0x14, 0xd9, 0xec,
        0x77, 0x2f, 0x95, 0xd7, 0x78, 0xc3, 0x5f, 0xc5, 0xff, 0x16, 0x97, 0xc4,
        0x93, 0x71, 0x56, 0x53, 0xc6, 0xc7, 0x12, 0x14, 0x42, 0x92, 0xc5, 0xad};
    uint8_t digest[sizeof(expected)]{};
    hmac_sha256(ft_nullptr, 0, ft_nullptr, 0, digest);
    FT_ASSERT_EQ(0, ft_memcmp(expected, digest, sizeof(digest)));

    hmac_sha256_stream stream;
    const uint8_t key[] = {7, 8, 9};
    int32_t status = hmac_sha256_stream_init(stream, key, sizeof(key));
    if (status == FT_ERR_SUCCESS)
        status = hmac_sha256_stream_update(stream, "discarded", 9);
    if (status == FT_ERR_SUCCESS)
        status = hmac_sha256_stream_init(stream, ft_nullptr, 0);
    if (status == FT_ERR_SUCCESS)
        status = hmac_sha256_stream_final(stream, digest, sizeof(digest));
    hmac_sha256_stream_cleanup(stream);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, ft_memcmp(expected, digest, sizeof(digest)));
    hmac_sha256(key, sizeof(key), ft_nullptr, 1, digest);
    FT_ASSERT_EQ(0, ft_memcmp(expected, digest, sizeof(digest)));
    return (1);
}

FT_TEST(test_encryption_provider_blake2_rejects_truncated_digest)
{
    uint8_t digest[64];
    (void)ft_memset(digest, 0x7e, sizeof(digest));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, blake2b_hash("abc", 3, digest, 63));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, blake2s_hash("abc", 3, digest, 31));
    ft_size_t index = 0;
    while (index < sizeof(digest))
    {
        FT_ASSERT_EQ(0x7eU, digest[index]);
        ++index;
    }
    return (1);
}
#endif
