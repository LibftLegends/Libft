Errno_TARGET := errno.a
Errno_DEBUG_TARGET := errno_debug.a

Errno_SOURCES :=        core_errno_strerror.cpp \
        core_errno_perror.cpp \
        core_errno_exit.cpp \
        core_errno_internal.cpp

Errno_HEADERS := errno.hpp errno_lifecycle.hpp errno_internal.hpp


GENERATED_FILES += strMTL29
