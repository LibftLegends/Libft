Crypto_TARGET := crypto.a
Crypto_DEBUG_TARGET := crypto_debug.a

Crypto_SOURCES := security_crypto_primitives.cpp \
        security_crypto_chacha20.cpp \
        security_crypto_poly1305.cpp \
        security_crypto_aead.cpp \
        security_crypto_x25519.cpp \
        security_crypto_random.cpp \
        security_crypto_session.cpp \
        security_crypto_network_backend.cpp

Crypto_HEADERS := crypto_primitives.hpp \
        crypto_test_hooks.hpp \
        crypto_chacha20.hpp \
        crypto_poly1305.hpp \
        crypto_aead.hpp \
        crypto_x25519.hpp \
        crypto_random.hpp \
        crypto_session.hpp \
        crypto_network_backend.hpp
