#include "networking_tls_aead.hpp"
#include "../../Core/Basic/basic.hpp"
#include "openssl_support.hpp"

#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "../../Core/Template/vector.hpp"
#if NETWORKING_HAS_OPENSSL

#include <openssl/crypto.h>

#ifdef LIBFT_TEST_BUILD
thread_local uint32_t tls_fail_stage_for_test = 0U;
thread_local uint32_t tls_seen_stage_for_test = 0U;

static ft_bool tls_reject_stage(uint32_t stage)
{
    tls_seen_stage_for_test = stage;
    return (tls_fail_stage_for_test == stage);
}
#endif

struct networking_tls_aead_material
{
    unsigned char bytes[2U * (EVP_MAX_KEY_LENGTH + EVP_MAX_IV_LENGTH)];
    const unsigned char *send_key;
    const unsigned char *receive_key;
    ft_size_t key_length;
    ft_size_t iv_length;

    networking_tls_aead_material() noexcept;
    ~networking_tls_aead_material() noexcept;
    networking_tls_aead_material(const networking_tls_aead_material &other) = delete;
    networking_tls_aead_material &operator=(const networking_tls_aead_material &other) = delete;
};

networking_tls_aead_material::networking_tls_aead_material() noexcept
    : send_key(ft_nullptr), receive_key(ft_nullptr), key_length(0U), iv_length(0U)
{
    return ;
}

networking_tls_aead_material::~networking_tls_aead_material() noexcept
{
    OPENSSL_cleanse(this->bytes, sizeof(this->bytes));
    return ;
}

static const EVP_CIPHER *networking_tls_resolve_cipher(const SSL_CIPHER *cipher)
{
    if (cipher == NULL)
        return (NULL);
    int32_t cipher_nid;

    cipher_nid = SSL_CIPHER_get_cipher_nid(cipher);
    if (cipher_nid == NID_aes_128_gcm)
        return (EVP_aes_128_gcm());
    if (cipher_nid == NID_aes_256_gcm)
        return (EVP_aes_256_gcm());
#ifdef NID_aes_192_gcm
    if (cipher_nid == NID_aes_192_gcm)
        return (EVP_aes_192_gcm());
#endif
    return (NULL);
}

// Reserve any growth privately so a later provider or allocation failure
// leaves the caller's data, capacity and allocation ownership unchanged.
static ft_bool networking_tls_prepare_buffer(const ft_vector<unsigned char> &buffer,
        ft_vector<unsigned char> &replacement, ft_size_t length)
{
#ifdef LIBFT_TEST_BUILD
    if (tls_reject_stage(tls_seen_stage_for_test + 1U))
        return (FT_FALSE);
#endif
    if (buffer.is_initialised() == FT_CLASS_STATE_INITIALISED && buffer.capacity() >= length)
        return (FT_TRUE);
    if (replacement.initialize() != FT_ERR_SUCCESS)
        return (FT_FALSE);
    replacement.resize(length, 0);
    return (replacement.get_error() == FT_ERR_SUCCESS);
}

static ft_bool networking_tls_commit_buffer(ft_vector<unsigned char> &buffer,
        ft_vector<unsigned char> &replacement, const unsigned char *data, ft_size_t length)
{
    if (buffer.is_initialised() == FT_CLASS_STATE_INITIALISED && buffer.size())
        OPENSSL_cleanse(buffer.begin(), buffer.size());
    if (replacement.is_initialised() == FT_CLASS_STATE_INITIALISED)
    {
        if (buffer.move(replacement) != FT_ERR_SUCCESS)
            return (FT_FALSE);
    }
    else
    {
        buffer.resize(length, 0);
        if (buffer.get_error() != FT_ERR_SUCCESS)
            return (FT_FALSE);
    }
    ft_memcpy(buffer.begin(), data, length);
    return (FT_TRUE);
}

static ft_bool networking_tls_export_material(SSL *ssl_session, ft_bool outbound,
    networking_tls_aead_material &material) noexcept
{
    constexpr char LABEL[] = "EXPORTER-Libft-AEAD";

    if (ssl_session == ft_nullptr)
        return (FT_FALSE);
    const EVP_CIPHER *cipher = networking_tls_resolve_cipher(
        SSL_get_current_cipher(ssl_session));
    if (cipher == ft_nullptr)
        return (FT_FALSE);
    const int32_t key_length = EVP_CIPHER_key_length(cipher);
    const int32_t iv_length = EVP_CIPHER_iv_length(cipher);
    if (key_length <= 0 || key_length > EVP_MAX_KEY_LENGTH
        || iv_length <= 0 || iv_length > EVP_MAX_IV_LENGTH)
        return (FT_FALSE);
    material.key_length = static_cast<ft_size_t>(key_length);
    material.iv_length = static_cast<ft_size_t>(iv_length);
    const ft_size_t direction_length = material.key_length + material.iv_length;
#ifdef LIBFT_TEST_BUILD
    if (tls_reject_stage(1U))
        return (FT_FALSE);
#endif
    if (SSL_export_keying_material(ssl_session, material.bytes,
            FT_UINT64_TO_NATIVE_SIZE_CAST(2U * direction_length),
            LABEL, sizeof(LABEL) - 1U, ft_nullptr, 0, 0) != 1)
        return (FT_FALSE);
    if (outbound != FT_FALSE)
    {
        material.send_key = material.bytes;
        material.receive_key = material.bytes + direction_length;
    }
    else
    {
        material.send_key = material.bytes + direction_length;
        material.receive_key = material.bytes;
    }
    return (FT_TRUE);
}

ft_bool    networking_tls_export_aead_keys(SSL *ssl_session, ft_bool outbound,
        ft_vector<unsigned char> &send_key,
        ft_vector<unsigned char> &send_iv,
        ft_vector<unsigned char> &receive_key,
        ft_vector<unsigned char> &receive_iv)
{
    ft_vector<unsigned char> new_send_key;
    ft_vector<unsigned char> new_receive_key;
    ft_vector<unsigned char> new_send_iv;
    ft_vector<unsigned char> new_receive_iv;
    networking_tls_aead_material material;
    if (!networking_tls_export_material(ssl_session, outbound, material)
        || !networking_tls_prepare_buffer(send_key, new_send_key, material.key_length)
        || !networking_tls_prepare_buffer(send_iv, new_send_iv, material.iv_length)
        || !networking_tls_prepare_buffer(receive_key, new_receive_key, material.key_length)
        || !networking_tls_prepare_buffer(receive_iv, new_receive_iv, material.iv_length))
        return (FT_FALSE);
    return (networking_tls_commit_buffer(send_key, new_send_key, material.send_key, material.key_length)
        && networking_tls_commit_buffer(receive_key, new_receive_key, material.receive_key, material.key_length)
        && networking_tls_commit_buffer(send_iv, new_send_iv, material.send_key + material.key_length,
            material.iv_length)
        && networking_tls_commit_buffer(receive_iv, new_receive_iv, material.receive_key + material.key_length,
            material.iv_length));
}

ft_bool    networking_tls_initialize_aead_contexts(SSL *ssl_session, ft_bool outbound,
        encryption_aead_context &send_context,
        encryption_aead_context &receive_context,
        ft_vector<unsigned char> &send_iv,
        ft_vector<unsigned char> &receive_iv)
{
    ft_vector<unsigned char> new_send_iv;
    ft_vector<unsigned char> new_receive_iv;
    networking_tls_aead_material material;
    if (!networking_tls_export_material(ssl_session, outbound, material)
        || !networking_tls_prepare_buffer(send_iv, new_send_iv, material.iv_length)
        || !networking_tls_prepare_buffer(receive_iv, new_receive_iv, material.iv_length))
        return (FT_FALSE);
    encryption_aead_context sender;
    encryption_aead_context receiver;
    const unsigned char *send_bytes = material.send_key + material.key_length;
    const unsigned char *receive_bytes = material.receive_key + material.key_length;

    if (sender.initialize() != FT_ERR_SUCCESS || receiver.initialize() != FT_ERR_SUCCESS)
        return (FT_FALSE);
#ifdef LIBFT_TEST_BUILD
    if (tls_reject_stage(6U))
        return (FT_FALSE);
#endif
    if (sender.initialize_encrypt(material.send_key, material.key_length,
            send_bytes, material.iv_length) != FT_ERR_SUCCESS)
        return (FT_FALSE);
#ifdef LIBFT_TEST_BUILD
    if (tls_reject_stage(7U))
        return (FT_FALSE);
#endif
    if (receiver.initialize_decrypt(material.receive_key,
            material.key_length, receive_bytes, material.iv_length) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    return (send_context.move(sender) == FT_ERR_SUCCESS
        && receive_context.move(receiver) == FT_ERR_SUCCESS
        && networking_tls_commit_buffer(send_iv, new_send_iv, send_bytes, material.iv_length)
        && networking_tls_commit_buffer(receive_iv, new_receive_iv, receive_bytes, material.iv_length));
}

#endif
