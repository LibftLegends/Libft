#include "api_request_signing.hpp"
#include "api_signing_test_probe.hpp"
#include "../Compression/compression_base64_internal.hpp"
#include "../Encryption/encryption.hpp"
#include "../Errno/errno.hpp"
#include "../Basic/basic.hpp"
#include "../URI/uri_internal.hpp"
#include <algorithm>
#include <vector>
#include <cstring>
#include <new>

#include "../Basic/limits.hpp"
#include "../PThread/mutex.hpp"
#include "../PThread/recursive_mutex.hpp"
#include "../Template/pair.hpp"
#if NETWORKING_HAS_OPENSSL
namespace
{
    int32_t api_request_signing_ensure_string(ft_string &target) noexcept
    {
        if (target.is_initialised())
            return (FT_ERR_SUCCESS);
        return (target.initialize());
    }

    int32_t api_request_signing_append(ft_string &target,
        const char *value) noexcept
    {
        int32_t string_error;

        if (api_request_signing_ensure_string(target) != FT_ERR_SUCCESS)
            return (-1);

        if (!value)
            return (0);
        target += value;
        string_error = target.get_error();
        if (string_error != FT_ERR_SUCCESS)
            return (-1);
        return (0);
    }

    int32_t api_request_signing_append_character(ft_string &target,
        char value) noexcept
    {
        int32_t string_error;

        if (api_request_signing_ensure_string(target) != FT_ERR_SUCCESS)
            return (-1);

        target.append(value);
        string_error = target.get_error();
        if (string_error != FT_ERR_SUCCESS)
            return (-1);
        return (0);
    }

    ft_size_t api_request_signing_encoded_length(const char *input) noexcept
    {
        if (!input)
            return (0);
        ft_size_t length = 0;
        while (*input != '\0')
        {
            ft_size_t width = 1U;
            if (!uri_is_unreserved(static_cast<uint8_t>(*input)))
                width = 3U;
            if (length >= FT_SYSTEM_SIZE_MAX - width)
                return (ft_string::npos);
            length += width;
            ++input;
        }
        return (length);
    }

    void api_request_signing_write_encoded(char *output, const char *input,
        ft_bool uppercase) noexcept
    {
        if (!input)
            return ;
        while (*input != '\0')
        {
            uint8_t character = static_cast<uint8_t>(*input);
            if (uppercase && character >= 'a' && character <= 'z')
                character -= 'a' - 'A';
            if (uri_is_unreserved(character))
                *output++ = static_cast<char>(character);
            else
            {
                *output++ = '%';
                *output++ = uri_hex_character(static_cast<uint8_t>(character >> 4U));
                *output++ = uri_hex_character(static_cast<uint8_t>(character & 0x0fU));
            }
            ++input;
        }
        return ;
    }

    int32_t api_request_signing_percent_encode(const char *input,
        ft_string &output, ft_bool uppercase = FT_FALSE) noexcept
    {
        if (api_request_signing_ensure_string(output) != FT_ERR_SUCCESS)
            return (-1);
        const ft_size_t encoded_length = api_request_signing_encoded_length(input);
        if (encoded_length == 0)
            return (0);
        const ft_size_t old_length = output.size();
        if (old_length >= FT_SYSTEM_SIZE_MAX - encoded_length
            || output.resize_length(old_length + encoded_length) != FT_ERR_SUCCESS)
            return (-1);
        api_request_signing_write_encoded(output.data() + old_length, input, uppercase);
        return (0);
    }

    constexpr ft_size_t SIGNATURE_LENGTH = 44U;
    typedef char api_encoded_signature[SIGNATURE_LENGTH + 1U];

    int32_t api_request_signing_finalize(hmac_sha256_stream &stream,
        int32_t status, api_encoded_signature &signature) noexcept
    {
        uint8_t digest[32];
        if (status == FT_ERR_SUCCESS)
            status = hmac_sha256_stream_final(stream, digest, sizeof(digest));
        hmac_sha256_stream_cleanup(stream);
        if (status == FT_ERR_SUCCESS
            && !compression_base64_encode_into(digest, sizeof(digest), signature,
                sizeof(signature)))
            status = FT_ERR_INTERNAL;
        (void)encryption_secure_wipe(digest, sizeof(digest));
        return (status);
    }

    int32_t api_request_signing_hmac(const api_hmac_signature_input &input,
        const uint8_t *key, ft_size_t key_length, api_encoded_signature &signature) noexcept
    {
        if (!key || key_length == 0 || !input.method || !input.path)
            return (FT_ERR_INVALID_ARGUMENT);
        hmac_sha256_stream stream;
#ifdef LIBFT_TEST_BUILD
        api_signing_test::mark(api_signing_test::step::mac);
#endif
        int32_t status = hmac_sha256_stream_init(stream, key, key_length);
        if (status != FT_ERR_SUCCESS)
            return (status);

        status = hmac_sha256_stream_update(stream, input.method,
                ft_strlen_size_t(input.method));
        const char *const fields[] = {
            input.path, input.canonical_headers, input.canonical_query, input.body
        };
        ft_size_t index = 0;
        while (index < sizeof(fields) / sizeof(fields[0]) && status == FT_ERR_SUCCESS)
        {
            const char *field = fields[index];
            if (index == 0 || (field != ft_nullptr && field[0] != '\0'))
            {
                status = hmac_sha256_stream_update(stream, "\n", 1U);
                if (status == FT_ERR_SUCCESS)
                    status = hmac_sha256_stream_update(stream, field, ft_strlen_size_t(field));
            }
            ++index;
        }
        return (api_request_signing_finalize(stream, status, signature));
    }

    struct api_oauth_parameter_entry
    {
        ft_string key;
        ft_string value;
    };

    void api_request_signing_delete_parameter_entry(
        api_oauth_parameter_entry *entry) noexcept
    {
        if (entry == ft_nullptr)
            return ;
        (void)entry->key.destroy();
        (void)entry->value.destroy();
        delete entry;
        return ;
    }

    void api_request_signing_clear_parameters(
        std::vector<api_oauth_parameter_entry *> &entries) noexcept
    {
        ft_size_t index;

        index = 0;
        while (index < entries.size())
        {
            api_request_signing_delete_parameter_entry(entries[index]);
            index++;
        }
        entries.clear();
        return ;
    }

    int32_t api_request_signing_finish_oauth(int32_t result,
        std::vector<api_oauth_parameter_entry *> &entries) noexcept
    {
        api_request_signing_clear_parameters(entries);
        return (result);
    }

    int32_t api_request_signing_add_parameter(
        std::vector<api_oauth_parameter_entry *> &entries,
        const char *key, const char *value) noexcept
    {
        api_oauth_parameter_entry *entry;
        const char *local_value;

        if (!key)
            return (-1);
#ifdef LIBFT_TEST_BUILD
        api_signing_test::mark(api_signing_test::step::entry, entries.size());
#endif
        entry = new (std::nothrow) api_oauth_parameter_entry();
        if (entry == ft_nullptr)
            return (-1);
        if (entry->key.initialize() != FT_ERR_SUCCESS ||
            entry->value.initialize() != FT_ERR_SUCCESS)
        {
            api_request_signing_delete_parameter_entry(entry);
            return (-1);
        }
        local_value = value;
        if (!local_value)
            local_value = "";
#ifdef LIBFT_TEST_BUILD
        api_signing_test::mark(api_signing_test::step::key, entries.size());
#endif
        if (api_request_signing_percent_encode(key, entry->key) != 0)
        {
            api_request_signing_delete_parameter_entry(entry);
            return (-1);
        }
#ifdef LIBFT_TEST_BUILD
        api_signing_test::mark(api_signing_test::step::value, entries.size());
#endif
        if (api_request_signing_percent_encode(local_value, entry->value) != 0)
        {
            api_request_signing_delete_parameter_entry(entry);
            return (-1);
        }
        entries.push_back(entry);
        return (0);
    }

    int32_t api_request_signing_append_normalized(
        ft_string &target,
        const std::vector<api_oauth_parameter_entry *> &entries) noexcept
    {
        ft_size_t index;

        index = 0;
        while (index < entries.size())
        {
            const api_oauth_parameter_entry *entry = entries[index];

            if (entry == ft_nullptr)
                return (-1);
            if (index > 0)
            {
                if (api_request_signing_append_character(target, '&') != 0)
                    return (-1);
            }
            if (api_request_signing_append(target, entry->key.c_str()) != 0)
                return (-1);
            if (api_request_signing_append_character(target, '=') != 0)
                return (-1);
            if (api_request_signing_append(target, entry->value.c_str()) != 0)
                return (-1);
            index += 1;
        }
        return (0);
    }

    int32_t api_request_signing_append_header_parameter(ft_string &target,
        const char *key, const char *value, ft_bool &is_first) noexcept
    {
        if (!key)
            return (-1);
        if (!is_first && api_request_signing_append(target, ", ") != 0)
            return (-1);
        is_first = FT_FALSE;
        if (api_request_signing_append(target, key) != 0
            || api_request_signing_append(target, "=\"") != 0
            || api_request_signing_percent_encode(value, target) != 0
            || api_request_signing_append_character(target, '"') != 0)
            return (-1);
        return (0);
    }

    int32_t api_request_signing_initialize_oauth_mac(
        hmac_sha256_stream &stream, const api_oauth1_parameters &parameters) noexcept
    {
        const ft_size_t consumer_length =
            api_request_signing_encoded_length(parameters.consumer_secret);
        const ft_size_t token_length =
            api_request_signing_encoded_length(parameters.token_secret);
        if (token_length == ft_string::npos
            || consumer_length >= FT_SYSTEM_SIZE_MAX - 1U - token_length)
            return (FT_ERR_OUT_OF_RANGE);
        const ft_size_t length = consumer_length + 1U + token_length;
        ft_string signing_key;
#ifdef LIBFT_TEST_BUILD
        api_signing_test::mark(api_signing_test::step::secret);
#endif
        int32_t error_code = signing_key.initialize();
        if (error_code == FT_ERR_SUCCESS)
            error_code = signing_key.resize_length(length);
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);

        char *key_bytes = signing_key.data();
        api_request_signing_write_encoded(key_bytes, parameters.consumer_secret, FT_FALSE);
        key_bytes[consumer_length] = '&';
        api_request_signing_write_encoded(key_bytes + consumer_length + 1U,
            parameters.token_secret, FT_FALSE);
#ifdef LIBFT_TEST_BUILD
        api_signing_test::mark(api_signing_test::step::oauth_mac);
#endif
        error_code = hmac_sha256_stream_init(stream,
                reinterpret_cast<const uint8_t *>(key_bytes), length);
        (void)encryption_secure_wipe(key_bytes, length);
        return (error_code);
    }
}

#if NETWORKING_HAS_OPENSSL
int32_t api_sign_request_hmac_sha256(const api_hmac_signature_input &input,
    const unsigned char *key, ft_size_t key_length,
    ft_string &signature_output) noexcept
{
    api_encoded_signature signature;
    int32_t status = api_request_signing_hmac(input, key, key_length, signature);
    if (status == FT_ERR_SUCCESS)
        status = api_request_signing_ensure_string(signature_output);
    if (status == FT_ERR_SUCCESS)
        {
#ifdef LIBFT_TEST_BUILD
            api_signing_test::mark(api_signing_test::step::signature);
#endif
            status = signature_output.assign(signature, SIGNATURE_LENGTH);
        }
    if (status != FT_ERR_SUCCESS)
        return (-1);
    return (0);
}

int32_t api_apply_hmac_signature_header(const api_hmac_signature_input &input,
    const unsigned char *key, ft_size_t key_length,
    const char *header_name, ft_string &header_output) noexcept
{
    if (!header_name)
        return (-1);
    api_encoded_signature signature;
    const int32_t status = api_request_signing_hmac(input, key, key_length, signature);
    if (status != FT_ERR_SUCCESS)
        return (-1);
    ft_string header;
#ifdef LIBFT_TEST_BUILD
    api_signing_test::mark(api_signing_test::step::scratch);
#endif
    if (api_request_signing_append(header, header_name) != 0
        || api_request_signing_append(header, ": ") != 0
        || api_request_signing_append(header, signature) != 0
#ifdef LIBFT_TEST_BUILD
        || (api_signing_test::mark(api_signing_test::step::commit), api_request_signing_append(header_output, header.c_str()) != 0))
#else
        || api_request_signing_append(header_output, header.c_str()) != 0)
#endif
        return (-1);
    return (0);
}

int32_t api_build_oauth1_authorization_header(
    const api_oauth1_parameters &parameters, ft_string &header_output) noexcept
{
    std::vector<api_oauth_parameter_entry *> entries;
    ft_string normalized_parameters;
    api_encoded_signature signature;
    ft_bool header_first;
    ft_size_t parameter_index;
    int32_t error_code;

    if (!parameters.method || !parameters.url
        || !parameters.consumer_key || !parameters.consumer_secret
        || !parameters.timestamp || !parameters.nonce
        || (parameters.additional_parameter_count != 0
            && parameters.additional_parameters == ft_nullptr))
        return (api_request_signing_finish_oauth(-1, entries));
    constexpr char OAUTH_SIGNATURE_METHOD[] = "HMAC-SHA256";
    if (parameters.signature_method
        && std::strcmp(parameters.signature_method, OAUTH_SIGNATURE_METHOD) != 0)
        return (-1);
    constexpr ft_size_t MAX_STANDARD_PARAMETERS = 6U;
    if (parameters.additional_parameter_count > entries.max_size() - MAX_STANDARD_PARAMETERS)
        return (-1);
    try
    {
#ifdef LIBFT_TEST_BUILD
        api_signing_test::mark(api_signing_test::step::reserve);
#endif
        entries.reserve(parameters.additional_parameter_count + MAX_STANDARD_PARAMETERS);
    }
    catch (const std::bad_alloc &)
    {
        return (-1);
    }
    if (api_request_signing_add_parameter(entries, "oauth_consumer_key",
            parameters.consumer_key) != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    if (api_request_signing_add_parameter(entries, "oauth_nonce",
            parameters.nonce) != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    if (api_request_signing_add_parameter(entries,
            "oauth_signature_method", OAUTH_SIGNATURE_METHOD) != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    if (api_request_signing_add_parameter(entries, "oauth_timestamp",
            parameters.timestamp) != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    if (parameters.token)
    {
        if (api_request_signing_add_parameter(entries, "oauth_token",
                parameters.token) != 0)
            return (api_request_signing_finish_oauth(-1, entries));
    }
    const char *version_value = parameters.version;

    if (!version_value)
        version_value = "1.0";
    if (api_request_signing_add_parameter(entries, "oauth_version",
            version_value) != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    parameter_index = 0;
    while (parameter_index < parameters.additional_parameter_count)
    {
        const api_oauth1_parameter &extra =
            parameters.additional_parameters[parameter_index];

        if (api_request_signing_add_parameter(entries, extra.key,
                extra.value) != 0)
            return (api_request_signing_finish_oauth(-1, entries));
        parameter_index += 1;
    }
    std::sort(entries.begin(), entries.end(),
        [](const api_oauth_parameter_entry *lhs,
            const api_oauth_parameter_entry *rhs)
        {
            int32_t comparison;

            if (lhs == ft_nullptr)
                return (FT_FALSE);
            if (rhs == ft_nullptr)
                return (FT_TRUE);
            comparison = std::strcmp(lhs->key.c_str(), rhs->key.c_str());
            if (comparison < 0)
                return (FT_TRUE);
            if (comparison > 0)
                return (FT_FALSE);
            comparison = std::strcmp(lhs->value.c_str(), rhs->value.c_str());
            if (comparison < 0)
                return (FT_TRUE);
            return (FT_FALSE);
        });
    if (api_request_signing_ensure_string(normalized_parameters) != FT_ERR_SUCCESS)
        return (api_request_signing_finish_oauth(-1, entries));
#ifdef LIBFT_TEST_BUILD
    api_signing_test::mark(api_signing_test::step::normalize, entries.size());
#endif
    if (api_request_signing_append_normalized(normalized_parameters,
            entries) != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    ft_string base_string;
    if (api_request_signing_percent_encode(parameters.method, base_string, FT_TRUE) != 0
        || api_request_signing_append_character(base_string, '&') != 0
        || api_request_signing_percent_encode(parameters.url, base_string) != 0
        || api_request_signing_append_character(base_string, '&') != 0
#ifdef LIBFT_TEST_BUILD
        || (api_signing_test::mark(api_signing_test::step::base), api_request_signing_percent_encode(normalized_parameters.c_str(), base_string) != 0))
#else
        || api_request_signing_percent_encode(normalized_parameters.c_str(), base_string) != 0)
#endif
        return (api_request_signing_finish_oauth(-1, entries));

    hmac_sha256_stream stream;
    error_code = api_request_signing_initialize_oauth_mac(stream, parameters);
    if (error_code == FT_ERR_SUCCESS)
        error_code = hmac_sha256_stream_update(stream, base_string.c_str(),
                base_string.size());
    error_code = api_request_signing_finalize(stream, error_code, signature);
    if (error_code != FT_ERR_SUCCESS)
        return (api_request_signing_finish_oauth(-1, entries));
    ft_string header;
    if (api_request_signing_append(header,
            "Authorization: OAuth ") != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    header_first = FT_TRUE;
    if (api_request_signing_append_header_parameter(header,
            "oauth_consumer_key", parameters.consumer_key,
            header_first) != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    if (api_request_signing_append_header_parameter(header,
            "oauth_nonce", parameters.nonce, header_first) != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    if (api_request_signing_append_header_parameter(header,
            "oauth_signature_method", OAUTH_SIGNATURE_METHOD, header_first) != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    if (api_request_signing_append_header_parameter(header,
            "oauth_timestamp", parameters.timestamp, header_first) != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    if (parameters.token)
    {
        if (api_request_signing_append_header_parameter(header,
                "oauth_token", parameters.token, header_first) != 0)
            return (api_request_signing_finish_oauth(-1, entries));
    }
    if (api_request_signing_append_header_parameter(header,
            "oauth_version", version_value, header_first) != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    parameter_index = 0;
    while (parameter_index < parameters.additional_parameter_count)
    {
        const api_oauth1_parameter &extra =
            parameters.additional_parameters[parameter_index];

        if (api_request_signing_append_header_parameter(header,
                extra.key, extra.value, header_first) != 0)
            return (api_request_signing_finish_oauth(-1, entries));
        parameter_index += 1;
    }
    if (api_request_signing_append(header, ", ") != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    if (api_request_signing_append(header,
            "oauth_signature=\"") != 0)
        return (api_request_signing_finish_oauth(-1, entries));
#ifdef LIBFT_TEST_BUILD
    api_signing_test::mark(api_signing_test::step::encoded);
#endif
    if (api_request_signing_percent_encode(signature, header) != 0)
        return (api_request_signing_finish_oauth(-1, entries));
    if (api_request_signing_append_character(header, '"') != 0)
        return (api_request_signing_finish_oauth(-1, entries));
#ifdef LIBFT_TEST_BUILD
    api_signing_test::mark(api_signing_test::step::output);
#endif
    if (api_request_signing_ensure_string(header_output) != FT_ERR_SUCCESS
        || header_output.append(header.c_str(), header.size()) != FT_ERR_SUCCESS)
        return (api_request_signing_finish_oauth(-1, entries));
    return (api_request_signing_finish_oauth(0, entries));
}
#endif
#endif
