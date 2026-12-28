File_TARGET         := file.a
File_DEBUG_TARGET   := file_debug.a

File_SOURCES := io_file_opendir.cpp \
        io_file_check_directory.cpp \
        io_file_mkdir.cpp \
        io_file_copy.cpp \
        io_file_move.cpp \
        io_file_exists.cpp \
        io_file_delete.cpp \
        io_file_path_join.cpp \
        io_file_path_relative.cpp \
        io_file_path_normalize.cpp \
        io_file_path_parts.cpp \
        io_file_watch.cpp \
        io_file_fopen.cpp \
        io_file_fclose.cpp \
        io_file_fgets.cpp \
        io_file_list_directory.cpp \
        io_file_read_write.cpp \
        io_file_recursive.cpp \
        io_file_hash.cpp \
        io_file_metadata.cpp \
        io_file_security.cpp \
        io_file_status.cpp

File_HEADERS := open_dir.hpp \
           file_utils.hpp \
           file_watch.hpp
