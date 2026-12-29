#include "../../Network/Networking/openssl_support.hpp"

#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#if NETWORKING_HAS_OPENSSL
#include <openssl/evp.h>
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "encryption.hpp"
#ifdef LIBFT_TEST_BUILD
#include "encryption_digest_test.hpp"
#define DIGEST_CALL(stage, call) digest_probe::invoke(digest_probe::stage, [&]() { return (call); })
#define DIGEST_END(call, count) digest_probe::terminal((call), (count))
#define DIGEST_FREE(stage, call) do { call; (void)digest_probe::visit(digest_probe::stage); } while (0)
#else
#define DIGEST_CALL(stage, call) (call)
#define DIGEST_END(call, count) (call)
#define DIGEST_FREE(stage, call) call
#endif

static int32_t blake2_hash_internal(const EVP_MD *algorithm, const void *data,
    ft_size_t length, uint8_t *digest, ft_size_t digest_length,
    ft_size_t max_length)
{
    EVP_MD_CTX  *context;
    uint32_t output_length;

    if (digest == ft_nullptr)
    {
        return (FT_ERR_INVALID_POINTER);
    }
    if (length > 0 && data == ft_nullptr)
    {
        return (FT_ERR_INVALID_POINTER);
    }
    if (digest_length != max_length)
    {
        return (FT_ERR_INVALID_ARGUMENT);
    }
    if (algorithm == ft_nullptr)
    {
        return (FT_ERR_INVALID_OPERATION);
    }
    context = DIGEST_CALL(allocate, EVP_MD_CTX_new());
    if (context == ft_nullptr)
    {
        return (FT_ERR_NO_MEMORY);
    }
    if (DIGEST_CALL(setup, EVP_DigestInit_ex(context, algorithm, ft_nullptr)) != 1)
    {
        DIGEST_FREE(free_context, EVP_MD_CTX_free(context));
        return (FT_ERR_INITIALIZATION_FAILED);
    }
    if (length > 0)
    {
        if (DIGEST_CALL(update, EVP_DigestUpdate(context, data, length)) != 1)
        {
            DIGEST_FREE(free_context, EVP_MD_CTX_free(context));
            return (FT_ERR_INTERNAL);
        }
    }
    uint8_t staged[EVP_MAX_MD_SIZE] = {};

    output_length = 0;
    const ft_bool complete = DIGEST_END(EVP_DigestFinal_ex(context, staged, &output_length),
        &output_length) == 1 && static_cast<ft_size_t>(output_length) == digest_length;

    DIGEST_FREE(free_context, EVP_MD_CTX_free(context));
    if (complete)
        (void)ft_memcpy(digest, staged, digest_length);
    (void)encryption_secure_wipe(staged, sizeof(staged));
    if (!complete)
        return (FT_ERR_INTERNAL);
    return (FT_ERR_SUCCESS);
}

int32_t blake2b_hash(const void *data, ft_size_t length, uint8_t *digest,
    ft_size_t digest_length)
{
    return (blake2_hash_internal(DIGEST_CALL(fetch, EVP_blake2b512()), data, length, digest,
            digest_length, 64));
}

int32_t blake2s_hash(const void *data, ft_size_t length, uint8_t *digest,
    ft_size_t digest_length)
{
    return (blake2_hash_internal(EVP_blake2s256(), data, length, digest,
            digest_length, 32));
}

#endif
