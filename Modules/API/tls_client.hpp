#ifndef API_TLS_CLIENT_HPP
#define API_TLS_CLIENT_HPP

#include "../JSon/json.hpp"
#include "../Basic/limits.hpp"
#include "../CPP_class/class_string.hpp"
#include "../Basic/class_nullptr.hpp"
#include "../PThread/mutex.hpp"
#include "../Threading/thread.hpp"
#include "../PThread/recursive_mutex.hpp"
#include "../Template/vector.hpp"
#include "../Networking/openssl_support.hpp"
#include <atomic>
#include <cstdint>

typedef void (*api_callback)(char *body, int32_t status, void *user_data);

struct api_tls_certificate_diagnostics
{
    ft_string subject;
    ft_string issuer;
    ft_string serial_number;
    ft_string not_before;
    ft_string not_after;
    ft_string fingerprint_sha256;

#if NETWORKING_HAS_OPENSSL
    int32_t initialize(api_tls_certificate_diagnostics &&other) noexcept;
#endif
};

struct api_tls_handshake_diagnostics
{
    ft_string protocol;
    ft_string cipher;
    ft_vector<api_tls_certificate_diagnostics> certificates;
};

#if NETWORKING_HAS_OPENSSL
#include "../Networking/socket_handle.hpp"
#include <openssl/ssl.h>

class api_tls_client
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        struct async_worker
        {
            ft_thread thread;
            std::atomic<ft_bool> finished{FT_FALSE};
            async_worker *next;
        };

        uint8_t _initialised_state;
        SSL_CTX *_ctx;
        SSL *_ssl;
        ft_socket_handle _socket;
        ft_string _host;
        uint16_t _port;
        int32_t _timeout;
        mutable pt_recursive_mutex *_mutex;
        std::atomic<ft_bool> _is_shutting_down;
        async_worker *_async_workers;
        api_tls_handshake_diagnostics _handshake_diagnostics;

        void abort_lifecycle_error(const char *method_name,
            const char *reason) const noexcept;
        void abort_if_not_initialised(const char *method_name) const noexcept;
        int32_t connect_session() noexcept;
        int32_t configure_session_verification() noexcept;
        int32_t stop_async_workers() noexcept;
        int32_t reap_async_workers(ft_bool wait) noexcept;
        char *request_locked(const char *method, const char *path,
            json_group *payload, const char *headers, int32_t *status);
        ft_bool populate_handshake_diagnostics();

    public:
        api_tls_client() noexcept;
        api_tls_client(const api_tls_client &other) noexcept = delete;
        api_tls_client &operator=(const api_tls_client &other) = delete;
        api_tls_client(api_tls_client &&other) noexcept = delete;
        api_tls_client &operator=(api_tls_client &&other) = delete;
        ~api_tls_client();
        int32_t initialize() noexcept;
        int32_t initialize(const api_tls_client &other) noexcept;
        int32_t initialize(api_tls_client &&other) noexcept;
        int32_t initialize(const char *host, uint16_t port, int32_t timeout = 60000) noexcept;
        int32_t destroy() noexcept;
        uint32_t move(api_tls_client &other) noexcept;
        int32_t enable_thread_safety() noexcept;
        int32_t disable_thread_safety() noexcept;
        ft_bool is_thread_safe() const noexcept;
        ft_bool is_valid() const;

        char *request(const char *method, const char *path,
                json_group *payload = ft_nullptr,
                      const char *headers = ft_nullptr, int32_t *status = ft_nullptr);

        json_group *request_json(const char *method, const char *path,
                                 json_group *payload = ft_nullptr,
                                 const char *headers = ft_nullptr,
                                 int32_t *status = ft_nullptr);

        ft_bool request_async(const char *method, const char *path,
                           json_group *payload = ft_nullptr,
                           const char *headers = ft_nullptr,
                           api_callback callback = ft_nullptr,
                           void *user_data = ft_nullptr);
        ft_bool refresh_handshake_diagnostics();
        const api_tls_handshake_diagnostics &get_handshake_diagnostics() const noexcept;
#ifdef LIBFT_TEST_BUILD
        pt_recursive_mutex *get_mutex_for_validation() const noexcept;
#endif
};
#endif

#endif
