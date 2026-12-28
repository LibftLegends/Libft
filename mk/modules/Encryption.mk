Encryption_TARGET := encryption.a
Encryption_DEBUG_TARGET := encryption_debug.a

Encryption_SOURCES := security_Encryption_basic_encryption.cpp \
        security_Encryption_aead.cpp \
        security_Encryption_key.cpp \
        security_Encryption_aes.cpp \
        security_Encryption_rsa.cpp \
        security_Encryption_secure_wipe.cpp \
        security_Encryption_hardware_acceleration.cpp \
        security_Encryption_sha256.cpp \
        security_Encryption_sha3.cpp \
        security_Encryption_blake2.cpp \
        security_Encryption_sha1.cpp \
        security_Encryption_hmac_sha256.cpp \
        security_Encryption_key_management.cpp

Encryption_HEADERS := encryption.hpp \
        encryption_internal.hpp \
        encryption_aead_context.hpp
