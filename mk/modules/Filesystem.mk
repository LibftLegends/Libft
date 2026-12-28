Filesystem_TARGET         := filesystem.a
Filesystem_DEBUG_TARGET   := filesystem_debug.a

Filesystem_SOURCES := io_filesystem_path.cpp \
        io_filesystem_temp.cpp \
        io_filesystem_atomic_write.cpp \
        io_filesystem_walk.cpp \
        io_filesystem_canonical_path.cpp \
        io_filesystem_is_inside_root.cpp \
        io_filesystem_is_safe_relative_path.cpp \
        io_filesystem_safe_join_path.cpp \
        io_filesystem_glob.cpp \
        io_filesystem_validate_inside_root.cpp

Filesystem_HEADERS := filesystem.hpp
