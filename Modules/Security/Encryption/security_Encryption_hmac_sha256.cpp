#include "../../Network/Networking/openssl_support.hpp"

#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#if NETWORKING_HAS_OPENSSL
#include <openssl/evp.h>
#include <openssl/core_names.h>
#include <openssl/params.h>
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Errno/errno_lifecycle.hpp"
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

static void hmac_sha256_stream_release(hmac_sha256_stream &stream)
{
    if (stream.context_handle != ft_nullptr)
        DIGEST_FREE(free_context, EVP_MAC_CTX_free(stream.context_handle));
    stream.context_handle = ft_nullptr;
    if (stream.mac_handle != ft_nullptr)
        DIGEST_FREE(free_mac, EVP_MAC_free(stream.mac_handle));
    stream.mac_handle = ft_nullptr;
    return ;
}

hmac_sha256_stream::~hmac_sha256_stream() noexcept
{
    hmac_sha256_stream_release(*this);
    return ;
}

static void hmac_sha256_stream_require_active(const hmac_sha256_stream &stream,
    const char *method)
{
    if (stream.finished)
        errno_abort_if_uninitialised_or_destroyed(FT_CLASS_STATE_DESTROYED, method);
    if (!stream.initialised)
        errno_abort_if_uninitialised_or_destroyed(FT_CLASS_STATE_UNINITIALISED, method);
    return ;
}

int32_t hmac_sha256_stream_init(hmac_sha256_stream &stream,
    const uint8_t *key_buffer, ft_size_t key_length)
{
    if (key_length > 0 && key_buffer == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    const uint8_t empty_key = 0;
    if (key_buffer == ft_nullptr)
        key_buffer = &empty_key;

    if (!stream.initialised)
        stream.finished = FT_TRUE;
    hmac_sha256_stream staged;
    staged.mac_handle = DIGEST_CALL(fetch, EVP_MAC_fetch(ft_nullptr, "HMAC", ft_nullptr));
    if (staged.mac_handle == ft_nullptr)
        return (FT_ERR_INTERNAL);
    staged.context_handle = DIGEST_CALL(allocate, EVP_MAC_CTX_new(staged.mac_handle));
    if (staged.context_handle == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    char digest[] = "SHA256";
    OSSL_PARAM parameters[] = {OSSL_PARAM_utf8_string(OSSL_MAC_PARAM_DIGEST, digest, 0),
        OSSL_PARAM_END};
    if (DIGEST_CALL(setup, EVP_MAC_init(staged.context_handle, key_buffer, key_length, parameters)) != 1)
        return (FT_ERR_INITIALIZATION_FAILED);
    hmac_sha256_stream_release(stream);
    stream.context_handle = staged.context_handle;
    stream.mac_handle = staged.mac_handle;
    staged.context_handle = ft_nullptr;
    staged.mac_handle = ft_nullptr;
    stream.initialised = FT_TRUE;
    stream.finished = FT_FALSE;
    return (FT_ERR_SUCCESS);
}

int32_t hmac_sha256_stream_update(hmac_sha256_stream &stream, const void *data,
    ft_size_t length)
{
    hmac_sha256_stream_require_active(stream, "hmac_sha256_stream_update");
    if (stream.context_handle == ft_nullptr)
        return (FT_ERR_INVALID_STATE);
    if (length == 0)
        return (FT_ERR_SUCCESS);
    if (data == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (DIGEST_CALL(update, EVP_MAC_update(stream.context_handle,
            static_cast<const uint8_t *>(data), length)) != 1)
        return (FT_ERR_INTERNAL);
    return (FT_ERR_SUCCESS);
}

int32_t hmac_sha256_stream_final(hmac_sha256_stream &stream, uint8_t *digest,
    ft_size_t digest_length)
{
    ft_size_t output_length;

    hmac_sha256_stream_require_active(stream, "hmac_sha256_stream_final");
    if (stream.context_handle == ft_nullptr)
        return (FT_ERR_INVALID_STATE);
    if (digest == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (digest_length < 32)
        return (FT_ERR_INVALID_ARGUMENT);
    uint8_t staged[32] = {};

    output_length = sizeof(staged);
    const ft_bool complete = DIGEST_END(EVP_MAC_final(stream.context_handle, staged,
        &output_length, sizeof(staged)), &output_length) == 1 && output_length == sizeof(staged);

    if (complete)
        (void)ft_memcpy_fixed<sizeof(staged)>(digest, staged);
    (void)encryption_secure_wipe(staged, sizeof(staged));
    hmac_sha256_stream_cleanup(stream);
    if (!complete)
        return (FT_ERR_INTERNAL);
    return (FT_ERR_SUCCESS);
}

void hmac_sha256_stream_cleanup(hmac_sha256_stream &stream)
{
    if (!stream.initialised)
        return ;
    hmac_sha256_stream_release(stream);
    stream.initialised = FT_FALSE;
    stream.finished = FT_TRUE;
    return ;
}

void hmac_sha256(const uint8_t *key_buffer, ft_size_t key_length,
    const void *data_buffer, ft_size_t data_length, uint8_t *digest_buffer)
{
    if (digest_buffer == ft_nullptr || (key_buffer == ft_nullptr && key_length != 0)
        || (data_buffer == ft_nullptr && data_length != 0))
        return ;
    const uint8_t empty_key = 0;
    if (key_buffer == ft_nullptr)
        key_buffer = &empty_key;
    uint8_t digest[32];
    size_t output_length = 0;
    if (DIGEST_END(EVP_Q_mac(ft_nullptr, "HMAC", ft_nullptr, "SHA256", ft_nullptr,
            key_buffer, key_length, static_cast<const uint8_t *>(data_buffer),
            data_length, digest, sizeof(digest), &output_length), &output_length) != ft_nullptr
        && output_length == sizeof(digest))
        (void)ft_memcpy_fixed<sizeof(digest)>(digest_buffer, digest);
    (void)encryption_secure_wipe(digest, sizeof(digest));
#ifdef LIBFT_TEST_BUILD
    digest_probe::observe(digest);
#endif
    return ;
}

#endif
