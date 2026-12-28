Networking_TARGET := networking.a
Networking_DEBUG_TARGET := networking_debug.a

Networking_SOURCES := network_networking_socket_class.cpp \
        network_networking_send_utils.cpp \
        network_networking.cpp \
        network_networking_dns_resolver.cpp \
        network_networking_setup_server.cpp \
        network_networking_setup_client.cpp \
        network_networking_setup_udp.cpp \
        network_networking_udp_event_loop.cpp \
        network_networking_socket_wrapper_functions.cpp \
        network_networking_socket_handle.cpp \
        network_networking_ssl_wrapper.cpp \
        network_networking_tls_aead.cpp \
        network_networking_quic_experimental.cpp \
        network_networking_message_transport.cpp \
        network_networking_secure_channel.cpp \
        network_networking_handshake.cpp \
        network_networking_simulator.cpp \
        network_networking_nat_traversal.cpp \
        network_networking_replication_protocol.cpp \
        network_networking_replication_revision_tracker.cpp \
        network_networking_replication_apply_budget.cpp \
        network_networking_replication_client.cpp \
        network_networking_replication_retention_window.cpp \
        network_networking_nonblocking.cpp \
        network_networking_event_loop.cpp \
        network_networking_http_client.cpp \
        network_networking_http2_client.cpp \
        network_networking_http_server.cpp \
        network_networking_websocket_client.cpp \
        network_networking_websocket_server.cpp \
        network_networking_socket_config_thread_safety.cpp

ifeq ($(OS),Windows_NT)
    Networking_SOURCES += network_networking_select.cpp
else
    UNAME_S := $(shell uname -s)
    ifeq ($(UNAME_S),Linux)
        Networking_SOURCES += network_networking_epoll.cpp
    else ifeq ($(UNAME_S),Darwin)
        Networking_SOURCES += network_networking_kqueue.cpp
    else ifeq ($(UNAME_S),FreeBSD)
        Networking_SOURCES += network_networking_kqueue.cpp
    else ifeq ($(UNAME_S),NetBSD)
        Networking_SOURCES += network_networking_kqueue.cpp
    else ifeq ($(UNAME_S),OpenBSD)
        Networking_SOURCES += network_networking_kqueue.cpp
    else
        Networking_SOURCES += network_networking_select.cpp
    endif
endif

Networking_HEADERS := socket_class.hpp \
           networking.hpp \
           networking_ssl_compat.hpp \
           udp_socket.hpp \
           ssl_wrapper.hpp \
           networking_tls_aead.hpp \
           networking_quic_experimental.hpp \
           message_transport.hpp \
           networking_secure_channel.hpp \
           networking_handshake.hpp \
           networking_simulator.hpp \
           networking_nat_traversal.hpp \
           networking_replication_protocol.hpp \
           networking_replication_revision_tracker.hpp \
           networking_replication_apply_budget.hpp \
           networking_replication_client.hpp \
           networking_replication_retention_window.hpp \
           networking_test_hooks.hpp \
           http_client.hpp \
           http2_client.hpp \
           http_server.hpp \
           websocket_client.hpp \
           websocket_server.hpp \
           socket_handle.hpp \
