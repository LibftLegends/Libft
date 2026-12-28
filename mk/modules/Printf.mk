Printf_TARGET := Printf.a
Printf_DEBUG_TARGET := Printf_debug.a

Printf_SOURCES := io_printf_printf.cpp \
                io_printf_format.cpp \
                io_printf_print_args.cpp \
                io_printf_ft_fprintf.cpp \
                io_printf_custom_specifier.cpp \
                io_printf_snprintf.cpp \
                io_printf_vsnprintf.cpp \
                io_printf_engine.cpp

Printf_HEADERS := printf.hpp \
           printf_internal.hpp
