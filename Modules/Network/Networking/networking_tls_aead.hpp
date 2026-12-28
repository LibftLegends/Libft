#ifndef NETWORKING_TLS_AEAD_HPP
#define NETWORKING_TLS_AEAD_HPP

#include "ssl_wrapper.hpp"
#include "../../Core/Template/vector.hpp"
#include "../../Security/Encryption/encryption.hpp"
#include "openssl_support.hpp"

#if NETWORKING_HAS_OPENSSL
ft_bool    networking_tls_export_aead_keys(SSL *ssl_session, ft_bool outbound,
            ft_vector<unsigned char> &send_key,
            ft_vector<unsigned char> &send_iv,
            ft_vector<unsigned char> &receive_key,
            ft_vector<unsigned char> &receive_iv);

ft_bool    networking_tls_initialize_aead_contexts(SSL *ssl_session, ft_bool outbound,
            encryption_aead_context &send_context,
            encryption_aead_context &receive_context,
            ft_vector<unsigned char> &send_iv,
            ft_vector<unsigned char> &receive_iv);
#endif

#endif
