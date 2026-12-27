#include "tls_client.hpp"
#include "../PThread/pthread_internal.hpp"
#include "api_http_common.hpp"
#include "../Errno/errno.hpp"
#include "../Errno/errno_internal.hpp"
#include "../Networking/socket_class.hpp"
#include "../Networking/ssl_wrapper.hpp"
#include "../Networking/networking.hpp"
#include "../Networking/openssl_support.hpp"
#include "../Networking/networking_ssl_compat.hpp"
#include "../Basic/basic.hpp"
#include "../Basic/limits.hpp"
#include "../CMA/CMA.hpp"
#include "../Compatebility/compatebility_internal.hpp"
#include "../Logger/logger.hpp"
#include "../Template/move.hpp"
#include "../System_utils/system_utils.hpp"

#include "../Basic/limits.hpp"
#include "../PThread/mutex.hpp"
#include "../PThread/recursive_mutex.hpp"
#include "../Template/vector.hpp"
#ifdef _WIN32
# include <winsock2.h>
# include <ws2tcpip.h>
#else
# include <netdb.h>
# include <arpa/inet.h>
# include <sys/socket.h>
# include <sys/time.h>
# include <unistd.h>
#endif
#if NETWORKING_HAS_OPENSSL
#include <openssl/err.h>
#include <openssl/x509v3.h>
#include <openssl/x509.h>
#include <openssl/bio.h>
#include <openssl/asn1.h>
#include <openssl/evp.h>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <new>
#include <utility>
#endif

#if NETWORKING_HAS_OPENSSL

static ft_bool ssl_pointer_supports_network_checks(SSL *ssl_session)
{
    uintptr_t ssl_address;
    static const uintptr_t minimum_valid_address = 0x1000;

    if (ssl_session == ft_nullptr)
        return (FT_FALSE);
    ssl_address = reinterpret_cast<uintptr_t>(ssl_session);
    if (ssl_address < minimum_valid_address)
        return (FT_FALSE);
    if ((ssl_address & (sizeof(void *) - 1)) != 0)
        return (FT_FALSE);
    return (FT_TRUE);
}

static ssize_t ssl_send_all(SSL *ssl_session, const void *data, ft_size_t size)
{
    ft_size_t total = 0;
    const char *data_pointer = static_cast<const char*>(data);
    while (total < size)
    {
        ft_size_t write_size = size - total;
        if (write_size > INT32_MAX)
            write_size = INT32_MAX;
        ssize_t sent = nw_ssl_write(ssl_session, data_pointer + total, write_size);
        if (sent > 0)
        {
            total += sent;
            continue ;
        }
        if (sent < 0)
            return (-1);
        int32_t last_error = FT_ERR_CONFIGURATION;
        if (last_error == FT_ERR_SSL_WANT_READ || last_error == FT_ERR_SSL_WANT_WRITE)
        {
            if (ssl_pointer_supports_network_checks(ssl_session))
            {
                if (networking_check_ssl_after_send(ssl_session) != FT_ERR_SUCCESS)
                    return (-1);
            }
            continue ;
        }
        return (-1);
    }
    return (static_cast<ssize_t>(total));
}

static ft_bool tls_collect_certificate_field(BIO *memory, ft_bool printed,
    ft_string &output)
{
    if (!printed)
        return (FT_FALSE);
    char *data = ft_nullptr;
    const auto length = BIO_get_mem_data(memory, &data);
    if (length < 0 || output.initialize() != FT_ERR_SUCCESS)
        return (FT_FALSE);
    if (length != 0 && output.assign(data, static_cast<ft_size_t>(length)) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    return (BIO_reset(memory) == 1);
}

static ft_bool tls_compute_certificate_fingerprint(X509 *certificate,
    ft_string &output)
{
    constexpr ft_size_t SHA256_LENGTH = 32U;
    constexpr char HEX_DIGITS[] = "0123456789ABCDEF";
    uint8_t digest[EVP_MAX_MD_SIZE];
    uint32_t digest_length = 0;
    if (X509_digest(certificate, EVP_sha256(), digest, &digest_length) != 1
        || digest_length != SHA256_LENGTH || output.initialize() != FT_ERR_SUCCESS)
        return (FT_FALSE);

    char fingerprint[SHA256_LENGTH * 3U - 1U];
    ft_size_t index = 0;
    ft_size_t offset = 0;
    while (index < digest_length)
    {
        if (index != 0)
            fingerprint[offset++] = ':';
        const uint8_t value = digest[index++];
        fingerprint[offset++] = HEX_DIGITS[value >> 4U];
        fingerprint[offset++] = HEX_DIGITS[value & 0x0fU];
    }
    return (output.assign(fingerprint, sizeof(fingerprint)) == FT_ERR_SUCCESS);
}

static ft_bool tls_append_certificate_diagnostic(
    api_tls_handshake_diagnostics &diagnostics, X509 *certificate)
{
    const X509_NAME *subject = X509_get_subject_name(certificate);
    const X509_NAME *issuer = X509_get_issuer_name(certificate);
    ASN1_INTEGER *serial = X509_get_serialNumber(certificate);
    const ASN1_TIME *not_before = X509_get0_notBefore(certificate);
    const ASN1_TIME *not_after = X509_get0_notAfter(certificate);
    if (!subject || !issuer || !serial || !not_before || !not_after)
        return (FT_FALSE);

    BIO *memory = BIO_new(BIO_s_mem());
    if (!memory)
        return (FT_FALSE);
    api_tls_certificate_diagnostics entry;
    const ft_bool collected = tls_collect_certificate_field(memory,
            X509_NAME_print_ex(memory, subject, 0, XN_FLAG_RFC2253) >= 0, entry.subject)
        && tls_collect_certificate_field(memory,
            X509_NAME_print_ex(memory, issuer, 0, XN_FLAG_RFC2253) >= 0, entry.issuer)
        && tls_collect_certificate_field(memory,
            i2a_ASN1_INTEGER(memory, serial) > 0, entry.serial_number)
        && tls_collect_certificate_field(memory,
            ASN1_TIME_print(memory, not_before) == 1, entry.not_before)
        && tls_collect_certificate_field(memory,
            ASN1_TIME_print(memory, not_after) == 1, entry.not_after);
    BIO_free(memory);
    if (!collected || !tls_compute_certificate_fingerprint(certificate, entry.fingerprint_sha256))
        return (FT_FALSE);
    return (diagnostics.certificates.push_back(ft_move(entry)) == FT_ERR_SUCCESS);
}

static void tls_log_handshake_diagnostics(
    const api_tls_handshake_diagnostics &diagnostics, const ft_string &host)
{
    ft_size_t certificate_index;
    ft_size_t certificate_count;

    if (!ft_log_get_api_logging())
        return ;
    ft_log_info("api_tls_client::handshake host=%s protocol=%s cipher=%s "
                "certificate_count=%" FT_PRIu64,
        host.c_str(), diagnostics.protocol.c_str(),
        diagnostics.cipher.c_str(),
        diagnostics.certificates.size());
    certificate_index = 0;
    certificate_count = diagnostics.certificates.size();
    while (certificate_index < certificate_count)
    {
        const api_tls_certificate_diagnostics &entry =
            diagnostics.certificates[certificate_index];
        ft_log_info("api_tls_client::certificate[%llu] subject=%s issuer=%s "
                    "serial=%s not_before=%s not_after=%s fingerprint_sha256=%s",
            static_cast<unsigned long long>(certificate_index),
            entry.subject.c_str(), entry.issuer.c_str(),
            entry.serial_number.c_str(), entry.not_before.c_str(),
            entry.not_after.c_str(), entry.fingerprint_sha256.c_str());
        certificate_index++;
    }
    return ;
}

api_tls_client::api_tls_client() noexcept
: _initialised_state(FT_CLASS_STATE_UNINITIALISED), _ctx(ft_nullptr),
  _ssl(ft_nullptr), _socket(), _host(), _port(0), _timeout(60000),
  _mutex(ft_nullptr), _is_shutting_down(FT_FALSE), _async_workers(ft_nullptr),
  _handshake_diagnostics()
{
    return ;
}

api_tls_client::~api_tls_client()
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        (void)this->destroy();
    return ;
}

void api_tls_client::abort_lifecycle_error(const char *method_name,
    const char *reason) const noexcept
{
    errno_abort_lifecycle(this->_initialised_state, method_name, reason);
    return ;
}

void api_tls_client::abort_if_not_initialised(const char *method_name) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, method_name);
    return ;
}

int32_t api_tls_client::enable_thread_safety() noexcept
{
    pt_recursive_mutex *new_mutex;
    int32_t initialize_result;

    this->abort_if_not_initialised("api_tls_client::enable_thread_safety");
    if (this->_mutex != ft_nullptr)
        return (FT_ERR_SUCCESS);
    new_mutex = new (std::nothrow) pt_recursive_mutex();
    if (new_mutex == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    initialize_result = new_mutex->initialize();
    if (initialize_result != FT_ERR_SUCCESS)
    {
        delete new_mutex;
        return (initialize_result);
    }
    this->_mutex = new_mutex;
    return (FT_ERR_SUCCESS);
}

int32_t api_tls_client::disable_thread_safety() noexcept
{
    pt_recursive_mutex *mutex_pointer;
    int32_t destroy_result;

    this->abort_if_not_initialised("api_tls_client::disable_thread_safety");
    mutex_pointer = this->_mutex;
    if (mutex_pointer == ft_nullptr)
        return (FT_ERR_SUCCESS);
    this->_mutex = ft_nullptr;
    destroy_result = mutex_pointer->destroy();
    delete mutex_pointer;
    if (destroy_result != FT_ERR_SUCCESS)
        return (destroy_result);
    return (FT_ERR_SUCCESS);
}

ft_bool api_tls_client::is_thread_safe() const noexcept
{
    return (this->_mutex != ft_nullptr);
}

int32_t api_tls_client::configure_session_verification() noexcept
{
    const char *host = this->_host.c_str();
    X509_VERIFY_PARAM *verification = SSL_get0_param(this->_ssl);
    uint8_t address_bytes[16];
    if (nw_inet_pton(AF_INET, host, address_bytes) == 1)
    {
        if (X509_VERIFY_PARAM_set1_ip(verification, address_bytes, 4U) != 1)
            return (FT_ERR_CONFIGURATION);
    }
    else if (nw_inet_pton(AF_INET6, host, address_bytes) == 1)
    {
        if (X509_VERIFY_PARAM_set1_ip(verification, address_bytes, sizeof(address_bytes)) != 1)
            return (FT_ERR_CONFIGURATION);
    }
    else if (X509_VERIFY_PARAM_set1_host(verification, host, 0) != 1
        || SSL_ctrl(this->_ssl, SSL_CTRL_SET_TLSEXT_HOSTNAME,
            TLSEXT_NAMETYPE_host_name, const_cast<char *>(host)) != 1)
        return (FT_ERR_CONFIGURATION);
    return (FT_ERR_SUCCESS);
}

int32_t api_tls_client::connect_session() noexcept
{
    if (!OPENSSL_init_ssl(0, ft_nullptr))
        return (FT_ERR_TERMINATED);
    this->_ctx = SSL_CTX_new(TLS_client_method());
    if (this->_ctx == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    const char *trust_path = std::getenv("SSL_CERT_FILE");
    int32_t trust_status;
    if (trust_path != ft_nullptr && *trust_path != '\0')
        trust_status = SSL_CTX_load_verify_locations(this->_ctx, trust_path, ft_nullptr);
    else
        trust_status = SSL_CTX_set_default_verify_paths(this->_ctx);
    if (trust_status != 1)
        return (FT_ERR_CONFIGURATION);
    SSL_CTX_set_verify(this->_ctx, SSL_VERIFY_PEER, ft_nullptr);
    this->_ssl = SSL_new(this->_ctx);
    if (this->_ssl == ft_nullptr)
        return (FT_ERR_NO_MEMORY);

    const int32_t verification_status = this->configure_session_verification();
    if (verification_status != FT_ERR_SUCCESS)
        return (verification_status);

    static constexpr uint8_t PROTOCOLS[] = {8, 'h', 't', 't', 'p', '/', '1', '.', '1'};
    if (SSL_set_alpn_protos(this->_ssl, PROTOCOLS, sizeof(PROTOCOLS)) != 0)
        return (FT_ERR_CONFIGURATION);
    ft_vector<networking_resolved_address> addresses;
    int32_t status = addresses.initialize();
    if (status != FT_ERR_SUCCESS)
        return (status);
    char port[6];
    api_http_format_service_port(port, this->_port);
    if (!networking_dns_resolve(this->_host.c_str(), port, AF_UNSPEC, SOCK_STREAM,
            IPPROTO_TCP, 0, addresses))
        return (FT_ERR_SOCKET_RESOLVE_FAILED);

    status = this->_socket.initialize();
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_size_t index = 0;
    while (index < addresses.size())
    {
        const networking_resolved_address &address = addresses[index++];
        const int32_t descriptor = nw_socket(address.address.ss_family, SOCK_STREAM, IPPROTO_TCP);
        if (descriptor < 0)
            continue ;
        if (!this->_socket.reset(descriptor))
        {
            (void)nw_close(descriptor);
            return (FT_ERR_INTERNAL);
        }
        if (nw_connect(descriptor, reinterpret_cast<const sockaddr *>(&address.address),
                address.length) != 0)
        {
            (void)this->_socket.close();
            continue ;
        }
        if ((this->_timeout > 0
                && cmp_socket_set_io_timeout(descriptor, this->_timeout) != FT_ERR_SUCCESS)
            || SSL_set_fd(this->_ssl, descriptor) != 1)
            return (FT_ERR_CONFIGURATION);
        if (SSL_connect(this->_ssl) != 1 || SSL_get_verify_result(this->_ssl) != X509_V_OK)
            return (FT_ERR_IO);
        return (FT_ERR_SUCCESS);
    }
    return (FT_ERR_SOCKET_CONNECT_FAILED);
}

int32_t api_tls_client::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        this->abort_lifecycle_error("api_tls_client::initialize",
            "initialize called on initialised instance");
    if (!this->_host.is_initialised() || this->_host.empty() || this->_port == 0)
        return (FT_ERR_INVALID_ARGUMENT);

    this->_is_shutting_down = FT_FALSE;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    int32_t status = this->_handshake_diagnostics.protocol.initialize();
    if (status == FT_ERR_SUCCESS)
        status = this->_handshake_diagnostics.cipher.initialize();
    if (status == FT_ERR_SUCCESS)
        status = this->_handshake_diagnostics.certificates.initialize();
    if (status == FT_ERR_SUCCESS)
        status = this->connect_session();
    if (status != FT_ERR_SUCCESS)
        (void)this->destroy();
    return (status);
}

int32_t api_tls_client::initialize(const char *host, uint16_t port,
    int32_t timeout) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        this->abort_lifecycle_error("api_tls_client::initialize",
            "initialize called on initialised instance");
    if (!host || !*host || port == 0 || timeout < 0)
        return (FT_ERR_INVALID_ARGUMENT);
    const int32_t status = this->_host.initialize(host);
    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_port = port;
    this->_timeout = timeout;
    return (this->initialize());
}

int32_t api_tls_client::initialize(const api_tls_client &other) noexcept
{
    int32_t destroy_result;

    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        this->abort_lifecycle_error("api_tls_client::initialize(copy)",
            "source is uninitialised");
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        destroy_result = this->destroy();
        if (destroy_result != FT_ERR_SUCCESS)
            return (destroy_result);
    }
    if (other._initialised_state == FT_CLASS_STATE_DESTROYED)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_SUCCESS);
    }
    return (this->initialize(other._host.c_str(), other._port, other._timeout));
}

static thread_local const api_tls_client *g_tls_callback_client = ft_nullptr;

int32_t api_tls_client::stop_async_workers() noexcept
{
    pt_recursive_mutex *mutex_pointer = this->_mutex;
    const int32_t lock_status = pt_recursive_mutex_lock_if_not_null(mutex_pointer);
    if (lock_status != FT_ERR_SUCCESS)
        return (lock_status);
    this->_is_shutting_down = FT_TRUE;
    (void)pt_recursive_mutex_unlock_if_not_null(mutex_pointer);
    return (this->reap_async_workers(FT_TRUE));
}

int32_t api_tls_client::reap_async_workers(ft_bool wait) noexcept
{
    async_worker **link = &this->_async_workers;
    while (*link != ft_nullptr)
    {
        async_worker *worker = *link;
        if (wait || worker->finished.load(std::memory_order_acquire))
        {
            worker->thread.join();
            if (worker->thread.joinable())
                return (FT_ERR_THREAD_BUSY);
            *link = worker->next;
            delete worker;
        }
        else
            link = &worker->next;
    }
    return (FT_ERR_SUCCESS);
}

int32_t api_tls_certificate_diagnostics::initialize(
    api_tls_certificate_diagnostics &&other) noexcept
{
    ft_string *const destinations[] = {
        &this->subject, &this->issuer, &this->serial_number,
        &this->not_before, &this->not_after, &this->fingerprint_sha256
    };
    ft_string *const sources[] = {
        &other.subject, &other.issuer, &other.serial_number,
        &other.not_before, &other.not_after, &other.fingerprint_sha256
    };
    ft_size_t index = 0;
    while (index < sizeof(sources) / sizeof(sources[0]))
    {
        if (sources[index]->is_initialised())
        {
            const int32_t status = destinations[index]->move(*sources[index]);
            if (status != FT_ERR_SUCCESS)
                return (status);
        }
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

static void tls_move_certificate_diagnostics(api_tls_certificate_diagnostics &destination,
    api_tls_certificate_diagnostics &source) noexcept
{
    (void)destination.initialize(ft_move(source));
    return ;
}

int32_t api_tls_client::initialize(api_tls_client &&other) noexcept
{
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        this->abort_lifecycle_error("api_tls_client::initialize(move)",
            "source is uninitialised");
    if (g_tls_callback_client == this || g_tls_callback_client == &other)
        return (FT_ERR_THREAD_BUSY);
    const ft_bool was_shutting_down = other._is_shutting_down.load();
    const int32_t join_status = other.stop_async_workers();
    if (join_status != FT_ERR_SUCCESS)
        return (join_status);
    const int32_t destroy_status = this->destroy();
    if (destroy_status != FT_ERR_SUCCESS)
    {
        other._is_shutting_down = was_shutting_down;
        return (destroy_status);
    }
    if (other._initialised_state == FT_CLASS_STATE_DESTROYED)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_SUCCESS);
    }

    (void)this->_handshake_diagnostics.certificates.initialize();
    const int32_t diagnostics_status = this->_handshake_diagnostics.certificates.replace_from(
            ft_move(other._handshake_diagnostics.certificates), tls_move_certificate_diagnostics);
    if (diagnostics_status != FT_ERR_SUCCESS)
    {
        (void)this->_handshake_diagnostics.certificates.destroy();
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        other._is_shutting_down = was_shutting_down;
        return (diagnostics_status);
    }

    // The remaining handles are owned by the clients and are quiescent.
    (void)this->_socket.move(other._socket);
    (void)this->_host.move(other._host);
    (void)this->_handshake_diagnostics.protocol.move(other._handshake_diagnostics.protocol);
    (void)this->_handshake_diagnostics.cipher.move(other._handshake_diagnostics.cipher);
    this->_ctx = other._ctx;
    this->_ssl = other._ssl;
    this->_port = other._port;
    this->_timeout = other._timeout;
    this->_mutex = other._mutex;
    this->_is_shutting_down = FT_FALSE;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;

    other._ctx = ft_nullptr;
    other._ssl = ft_nullptr;
    other._mutex = ft_nullptr;
    return (other.destroy());
}

int32_t api_tls_client::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    if (g_tls_callback_client == this)
        return (FT_ERR_THREAD_BUSY);
    const int32_t join_status = this->stop_async_workers();
    if (join_status != FT_ERR_SUCCESS)
        return (join_status);
    const int32_t mutex_status = this->disable_thread_safety();
    if (this->_ssl != ft_nullptr)
    {
        if (SSL_is_init_finished(this->_ssl))
            (void)SSL_shutdown(this->_ssl);
        SSL_free(this->_ssl);
        this->_ssl = ft_nullptr;
    }
    (void)this->_socket.destroy();
    if (this->_ctx != ft_nullptr)
    {
        SSL_CTX_free(this->_ctx);
        this->_ctx = ft_nullptr;
    }
    (void)this->_handshake_diagnostics.certificates.destroy();
    (void)this->_handshake_diagnostics.cipher.destroy();
    (void)this->_handshake_diagnostics.protocol.destroy();
    (void)this->_host.destroy();
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (mutex_status);
}

uint32_t api_tls_client::move(api_tls_client &other) noexcept
{
    return (static_cast<uint32_t>(this->initialize(ft_move(other))));
}

ft_bool api_tls_client::is_valid() const
{
    ft_bool is_valid_value;

    this->abort_if_not_initialised("api_tls_client::is_valid");
    if (pt_recursive_mutex_lock_if_not_null(this->_mutex) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    is_valid_value = (this->_ssl != ft_nullptr);
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return (is_valid_value);
}

static ssize_t tls_client_read_response_bytes(SSL *session, ft_string &response,
    char *buffer, ft_size_t capacity)
{
    const ssize_t received = nw_ssl_read(session, buffer, capacity);
    if (received > 0 && response.append(buffer, static_cast<ft_size_t>(received)) != FT_ERR_SUCCESS)
        return (-1);
    return (received);
}

static char *tls_client_copy_body(const char *body, ft_size_t length)
{
    if (length == FT_SYSTEM_SIZE_MAX)
        return (ft_nullptr);
    char *result = static_cast<char *>(cma_malloc(length + 1U));
    if (result == ft_nullptr)
        return (ft_nullptr);
    if (length != 0)
        (void)ft_memcpy(result, body, length);
    result[length] = '\0';
    return (result);
}

static char *tls_client_read_fixed_body(SSL *session, const char *prefix,
    ft_size_t received, ft_size_t required, ft_size_t read_limit)
{
    char *body = static_cast<char *>(cma_malloc(required + 1U));
    if (body == ft_nullptr)
        return (ft_nullptr);
    if (received != 0U)
        ft_memcpy(body, prefix, received);
    while (received < required)
    {
        ft_size_t read_size = required - received;
        if (read_size > read_limit)
            read_size = read_limit;
        const ssize_t count = nw_ssl_read(session, body + received, read_size);
        if (count <= 0)
        {
            cma_free(body);
            return (ft_nullptr);
        }
        received += static_cast<ft_size_t>(count);
    }
    body[required] = '\0';
    return (body);
}

static ft_bool tls_client_equal_token(const char *start, const char *end,
    const char *lowercase) noexcept
{
    while (start < end && *lowercase != '\0')
    {
        if (api_http_to_lower(*start++) != *lowercase++)
            return (FT_FALSE);
    }
    return (start == end && *lowercase == '\0');
}

static ft_bool tls_client_read_framing(const char *response_start,
    const char *header_end, ft_bool &chunked, int64_t &content_length) noexcept
{
    const char *line_end = api_http_find_crlf(response_start, header_end);
    if (line_end == ft_nullptr)
        return (FT_FALSE);
    const char *line = line_end + 2U;
    while (line < header_end)
    {
        line_end = api_http_find_crlf(line, header_end);
        if (line_end == ft_nullptr)
            return (FT_FALSE);
        const char *colon = static_cast<const char *>(ft_memchr(line, ':',
            static_cast<ft_size_t>(line_end - line)));
        if (colon != ft_nullptr)
        {
            const char *name_start = line;
            const char *name_end = colon;
            api_http_trim_header_value(&name_start, &name_end);
            if (tls_client_equal_token(name_start, name_end, "content-length"))
            {
                const char *value_start = colon + 1U;
                const char *value_end = line_end;
                api_http_trim_header_value(&value_start, &value_end);
                int64_t parsed_length;
                if (!api_http_parse_decimal(value_start, value_end, parsed_length)
                    || (content_length >= 0 && content_length != parsed_length))
                    return (FT_FALSE);
                content_length = parsed_length;
            }
            else if (tls_client_equal_token(name_start, name_end, "transfer-encoding"))
            {
                const char *token_start = colon + 1U;
                while (token_start < line_end && !chunked)
                {
                    const char *token_end = static_cast<const char *>(ft_memchr(token_start,
                        ',', static_cast<ft_size_t>(line_end - token_start)));
                    if (token_end == ft_nullptr)
                        token_end = line_end;
                    const char *trimmed_end = token_end;
                    api_http_trim_header_value(&token_start, &trimmed_end);
                    chunked = tls_client_equal_token(token_start, trimmed_end, "chunked");
                    if (token_end == line_end)
                        break ;
                    token_start = token_end + 1U;
                }
            }
        }
        line = line_end + 2U;
    }
    return (FT_TRUE);
}

static char *tls_client_receive_response(SSL *session, const char *method,
    int32_t *status_output)
{
    // OpenSSL returns at most one TLS record per read.
    constexpr ft_size_t TLS_RECORD_SIZE = 16U * 1024U;
    constexpr ft_size_t HEADER_READ_SIZE = 1024U;
    // Bound allocation driven by the peer's Content-Length before reading the body.
    constexpr ft_size_t DIRECT_BODY_LIMIT = 2U * TLS_RECORD_SIZE;
    char buffer[TLS_RECORD_SIZE];
    ft_string response;
    if (response.initialize() != FT_ERR_SUCCESS)
        return (ft_nullptr);
    const char *header_end = ft_nullptr;
    ft_size_t search_start = 0;
    while (header_end == ft_nullptr)
    {
        if (tls_client_read_response_bytes(session, response, buffer, HEADER_READ_SIZE) <= 0)
            return (ft_nullptr);
        header_end = ft_strstr(response.c_str() + search_start, "\r\n\r\n");
        const ft_size_t received_length = response.size();
        // The next read may complete a delimiter split across the boundary.
        if (received_length > 3U)
            search_start = received_length - 3U;
    }

    const char *response_start = response.c_str();
    const char *status_start = ft_strchr(response_start, ' ');
    int32_t status = -1;
    if (status_start != ft_nullptr && status_start < header_end)
        status = ft_atoi(status_start + 1);
    if (status_output != ft_nullptr)
        *status_output = status;
    if (ft_strcmp(method, "HEAD") == 0 || status == 204 || status == 304)
        return (tls_client_copy_body(ft_nullptr, 0));

    ft_bool chunked = FT_FALSE;
    int64_t content_length = -1;
    if (!tls_client_read_framing(response_start, header_end + 2U, chunked, content_length))
        return (ft_nullptr);
    const ft_size_t header_length = static_cast<ft_size_t>(header_end - response_start) + 4U;
    if (chunked)
    {
        api_http_chunk_scan scan;
        ft_size_t decoded_size = 0U;
        while (!api_http_chunked_body_complete(response.c_str() + header_length,
                response.size() - header_length, scan, decoded_size))
        {
            if (scan.invalid
                || tls_client_read_response_bytes(session, response, buffer, sizeof(buffer)) <= 0)
                return (ft_nullptr);
        }
        return (api_http_copy_chunked_body(response.c_str() + header_length,
            scan.position, decoded_size));
    }
    if (content_length >= 0)
    {
        const ft_size_t required = static_cast<ft_size_t>(content_length);
        ft_size_t body_received = response.size() - header_length;
        if (body_received < required && required <= DIRECT_BODY_LIMIT)
            return (tls_client_read_fixed_body(session, response.c_str() + header_length,
                body_received, required, TLS_RECORD_SIZE));
        while (body_received < required)
        {
            ft_size_t read_size = required - body_received;
            if (read_size > sizeof(buffer))
                read_size = sizeof(buffer);
            const ssize_t received = tls_client_read_response_bytes(session, response,
                buffer, read_size);
            if (received <= 0)
                return (ft_nullptr);
            body_received += static_cast<ft_size_t>(received);
        }
        return (tls_client_copy_body(response.c_str() + header_length, required));
    }

    ssize_t received;
    do
    {
        received = tls_client_read_response_bytes(session, response, buffer, sizeof(buffer));
    }
    while (received > 0);
    if (received < 0)
        return (ft_nullptr);
    return (tls_client_copy_body(response.c_str() + header_length,
        response.size() - header_length));
}

char *api_tls_client::request(const char *method, const char *path, json_group *payload,
                              const char *headers, int32_t *status)
{

    this->abort_if_not_initialised("api_tls_client::request");
    if (method == ft_nullptr || path == ft_nullptr)
        return (ft_nullptr);
    pt_recursive_mutex *mutex_pointer = this->_mutex;
    if (pt_recursive_mutex_lock_if_not_null(mutex_pointer) != FT_ERR_SUCCESS)
        return (ft_nullptr);
    char *response = ft_nullptr;
    if ((!this->_is_shutting_down || g_tls_callback_client == this)
        && this->_ssl != ft_nullptr)
        response = this->request_locked(method, path, payload, headers, status);
    (void)pt_recursive_mutex_unlock_if_not_null(mutex_pointer);
    return (response);
}

char *api_tls_client::request_locked(const char *method, const char *path,
    json_group *payload, const char *headers, int32_t *status)
{
    if (ft_log_get_api_logging())
    {
        const char *log_method = "(null)";
        const char *log_path = "(null)";
        if (method)
            log_method = method;
        if (path)
            log_path = path;
        ft_log_debug("api_tls_client::request %s %s",
            log_method, log_path);
    }

    ft_string request;
    if (api_http_build_request_header(request, method, path, this->_host.c_str(),
            payload, headers) != FT_ERR_SUCCESS)
        return (ft_nullptr);
    const auto send = [](const char *bytes, ft_size_t size, void *context,
        int32_t &error_code) -> ft_bool
    {
        if (ssl_send_all(static_cast<SSL *>(context), bytes, size) >= 0)
            return (FT_TRUE);
        error_code = FT_ERR_SOCKET_SEND_FAILED;
        return (FT_FALSE);
    };
    int32_t send_error = FT_ERR_SUCCESS;
    if (!api_http_stream_json_payload(payload, send, this->_ssl, send_error,
            request.c_str(), request.size()))
        return (ft_nullptr);

    return (tls_client_receive_response(this->_ssl, method, status));
}

json_group *api_tls_client::request_json(const char *method, const char *path,
                                         json_group *payload,
                                         const char *headers, int32_t *status)
{
    char *body = this->request(method, path, payload, headers, status);
    if (!body)
        return (ft_nullptr);
    json_group *result = json_read_from_string(body);
    cma_free(body);
    if (!result)
        return (ft_nullptr);
    return (result);
}

#ifdef LIBFT_TEST_BUILD
thread_local ft_bool *api_tls_test_deny_worker = ft_nullptr;
#endif

ft_bool api_tls_client::request_async(const char *method, const char *path,
                                   json_group *payload,
                                   const char *headers,
                                   api_callback callback,
                                   void *user_data)
{

    this->abort_if_not_initialised("api_tls_client::request_async");
    if (!callback)
        return (FT_FALSE);
    pt_recursive_mutex *mutex_pointer = this->_mutex;
    if (pt_recursive_mutex_lock_if_not_null(mutex_pointer) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    if (this->_is_shutting_down)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(mutex_pointer);
        return (FT_FALSE);
    }
    if (this->reap_async_workers(FT_FALSE) != FT_ERR_SUCCESS)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(mutex_pointer);
        return (FT_FALSE);
    }
    async_worker *worker;
#ifdef LIBFT_TEST_BUILD
    if (api_tls_test_deny_worker)
    {
        *api_tls_test_deny_worker = FT_TRUE;
        worker = ft_nullptr;
    }
    else
#endif
        worker = new (std::nothrow) async_worker();
    if (worker == ft_nullptr)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(mutex_pointer);
        return (FT_FALSE);
    }
    worker->next = this->_async_workers;
    try
    {
        worker->thread = ft_thread([this, worker, method, path, payload, headers, callback, user_data]()
        {
            g_tls_callback_client = this;
            int32_t status_local = -1;
            char *result_body = this->request(method, path, payload, headers, &status_local);
            callback(result_body, status_local, user_data);
            g_tls_callback_client = ft_nullptr;
            worker->finished.store(FT_TRUE, std::memory_order_release);
            return ;
        });
    }
    catch (const std::bad_alloc &)
    {
        delete worker;
        (void)pt_recursive_mutex_unlock_if_not_null(mutex_pointer);
        return (FT_FALSE);
    }
    const ft_bool started = worker->thread.get_lifecycle_state() == FT_CLASS_STATE_INITIALISED
        && worker->thread.joinable();
    if (started)
        this->_async_workers = worker;
    else
        delete worker;
    (void)pt_recursive_mutex_unlock_if_not_null(mutex_pointer);
    return (started);
}

static ft_bool tls_collect_handshake_diagnostics(SSL *session,
    api_tls_handshake_diagnostics &diagnostics)
{
    const SSL_CIPHER *cipher = SSL_get_current_cipher(session);
    const char *cipher_name = ft_nullptr;
    if (cipher != ft_nullptr)
        cipher_name = SSL_CIPHER_get_name(cipher);
    if (diagnostics.protocol.initialize(SSL_get_version(session)) != FT_ERR_SUCCESS
        || diagnostics.cipher.initialize(cipher_name) != FT_ERR_SUCCESS
        || diagnostics.certificates.initialize() != FT_ERR_SUCCESS)
        return (FT_FALSE);

    STACK_OF(X509) *chain = SSL_get_peer_cert_chain(session);
    if (chain != ft_nullptr && sk_X509_num(chain) > 0)
    {
        const int32_t count = sk_X509_num(chain);
        int32_t index = 0;
        while (index < count)
        {
            X509 *certificate = sk_X509_value(chain, index++);
            if (certificate != ft_nullptr && !tls_append_certificate_diagnostic(diagnostics, certificate))
                return (FT_FALSE);
        }
        return (FT_TRUE);
    }
    X509 *leaf = SSL_get1_peer_certificate(session);
    if (!leaf)
        return (FT_FALSE);
    const ft_bool collected = tls_append_certificate_diagnostic(diagnostics, leaf);
    X509_free(leaf);
    return (collected);
}

ft_bool api_tls_client::populate_handshake_diagnostics()
{
    this->abort_if_not_initialised("api_tls_client::populate_handshake_diagnostics");
    pt_recursive_mutex *mutex_pointer = this->_mutex;
    if (pt_recursive_mutex_lock_if_not_null(mutex_pointer) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    ft_bool collected = FT_FALSE;
    api_tls_handshake_diagnostics staged;
    if (!this->_is_shutting_down && this->_ssl != ft_nullptr
        && tls_collect_handshake_diagnostics(this->_ssl, staged)
        && this->_handshake_diagnostics.certificates.replace_from(
            ft_move(staged.certificates), tls_move_certificate_diagnostics) == FT_ERR_SUCCESS)
    {
        (void)this->_handshake_diagnostics.protocol.move(staged.protocol);
        (void)this->_handshake_diagnostics.cipher.move(staged.cipher);
        tls_log_handshake_diagnostics(this->_handshake_diagnostics, this->_host);
        collected = FT_TRUE;
    }
    (void)pt_recursive_mutex_unlock_if_not_null(mutex_pointer);
    return (collected);
}

ft_bool api_tls_client::refresh_handshake_diagnostics()
{
    return (this->populate_handshake_diagnostics());
}

const api_tls_handshake_diagnostics &api_tls_client::get_handshake_diagnostics() const noexcept
{
    this->abort_if_not_initialised("api_tls_client::get_handshake_diagnostics");
    return (this->_handshake_diagnostics);
}

#ifdef LIBFT_TEST_BUILD
pt_recursive_mutex *api_tls_client::get_mutex_for_validation() const noexcept
{
    this->abort_if_not_initialised("api_tls_client::get_mutex_for_validation");
    return (this->_mutex);
}
#endif

#endif
